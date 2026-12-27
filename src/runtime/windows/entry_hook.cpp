#include "runtime/windows/entry_hook.hpp"

#include "platform/services.hpp"
#include "runtime/windows/log.hpp"

#include <Windows.h>

#include <TlHelp32.h>

#include <algorithm>
#include <array>
#include <cstring>
#include <limits>
#include <span>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace infinifusion::runtime::windows {
namespace {
constexpr std::size_t longest_prologue = 32, near_jump = 5, far_jump = 14;

void emit_far_jump(std::uint8_t* out, const void* target) noexcept {
    constexpr std::array<std::uint8_t, 6> jump{0xFF, 0x25, 0, 0, 0, 0};
    std::memcpy(out, jump.data(), jump.size());
    std::memcpy(out + jump.size(), &target, sizeof(target));
}

void* executable_copy(std::span<const std::uint8_t> code, void* where = nullptr) noexcept {
    auto* memory = VirtualAlloc(where, code.size(), MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!memory)
        return nullptr;
    std::memcpy(memory, code.data(), code.size());
    DWORD protection{};
    if (!VirtualProtect(memory, code.size(), PAGE_EXECUTE_READ, &protection)) {
        VirtualFree(memory, 0, MEM_RELEASE);
        return nullptr;
    }
    FlushInstructionCache(GetCurrentProcess(), memory, code.size());
    return memory;
}

constexpr DWORD ending_ms = 100;
bool ended(HANDLE thread) noexcept {
    return WaitForSingleObject(thread, ending_ms) == WAIT_OBJECT_0;
}

template <class Each> bool list_threads(Each each) {
    const auto snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snapshot == INVALID_HANDLE_VALUE)
        return false;
    THREADENTRY32 entry{.dwSize = sizeof(entry)};
    auto more = Thread32First(snapshot, &entry);
    for (; more; more = Thread32Next(snapshot, &entry))
        if (entry.th32OwnerProcessID == GetCurrentProcessId())
            each(entry.th32ThreadID);
    const auto error = GetLastError();
    CloseHandle(snapshot);
    SetLastError(error);
    return error == ERROR_NO_MORE_FILES;
}
bool ours(DWORD id) {
    bool found{};
    return !list_threads([&](DWORD listed) { found |= listed == id; }) || found;
}

HANDLE open_thread(DWORD id) {
    for (DWORD waited = 0;; ++waited) {
        if (const auto handle = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT |
                                               THREAD_QUERY_INFORMATION | SYNCHRONIZE,
                                           FALSE, id)) {
            if (GetProcessIdOfThread(handle) == GetCurrentProcessId())
                return handle;
            CloseHandle(handle);
            SetLastError(ERROR_INVALID_PARAMETER);
            return nullptr;
        }
        if (GetLastError() != ERROR_ACCESS_DENIED)
            return nullptr;
        const bool gone = !ours(id);
        SetLastError(gone ? ERROR_INVALID_PARAMETER : ERROR_ACCESS_DENIED);
        if (gone || waited == ending_ms)
            return nullptr;
        Sleep(1);
    }
}
}

void* near_code(const std::uint8_t* place,
                const std::function<std::vector<std::uint8_t>(std::uint64_t at)>& code) {
    SYSTEM_INFO system{};
    GetSystemInfo(&system);
    const auto step = static_cast<std::int64_t>(system.dwAllocationGranularity);
    const auto next = reinterpret_cast<std::int64_t>(place + near_jump);
    const auto start = next - next % step;

    for (std::int64_t distance = step; distance <= std::numeric_limits<std::int32_t>::max(); distance += step)
        for (const auto at : {start - distance, start + distance}) {
            const auto displacement = at - next;
            MEMORY_BASIC_INFORMATION region{};
            if (at > 0 && displacement >= std::numeric_limits<std::int32_t>::min() &&
                displacement <= std::numeric_limits<std::int32_t>::max() &&
                VirtualQuery(reinterpret_cast<void*>(at), &region, sizeof(region)) &&
                region.State == MEM_FREE)
                if (auto* memory =
                        executable_copy(code(static_cast<std::uint64_t>(at)), reinterpret_cast<void*>(at)))
                    return memory;
        }
    return nullptr;
}

class EntryHooks::Stopped {
    std::vector<Thread>& threads_;
    Failure failure_;

    Failure stop(std::span<const std::uint8_t> code) noexcept {
        for (auto& thread : threads_) {
            thread.stopped = SuspendThread(thread.handle) != static_cast<DWORD>(-1);
            if (!thread.stopped && !ended(thread.handle))
                return {"thread stop", GetLastError(), thread.id};
        }
        for (const auto& thread : threads_) {
            CONTEXT context{};
            context.ContextFlags = CONTEXT_CONTROL;
            if (!thread.stopped)
                continue;
            if (!GetThreadContext(thread.handle, &context)) {
                if (ended(thread.handle))
                    continue;
                return {"thread state", GetLastError(), thread.id};
            }
            if (context.Rip - reinterpret_cast<DWORD64>(code.data()) < code.size())
                return {"a thread runs the code", 0, thread.id};
        }
        return {};
    }

public:
    Stopped(std::vector<Thread>& threads, std::span<const std::uint8_t> code) noexcept
        : threads_(threads), failure_(stop(code)) {}
    ~Stopped() {
        for (auto& thread : threads_)
            if (std::exchange(thread.stopped, false))
                ResumeThread(thread.handle);
    }
    Stopped(const Stopped&) = delete;
    Stopped& operator=(const Stopped&) = delete;
    const Failure& failure() const noexcept { return failure_; }
};

EntryHooks::EntryHooks(std::uint8_t* image) : image_(image) {
    const bool listed = list_threads([&](DWORD id) {
        if (id == GetCurrentThreadId())
            return;
        if (const auto handle = open_thread(id))
            threads_.push_back({handle, id});
        else if (GetLastError() != ERROR_INVALID_PARAMETER)
            unlisted_ = {"thread open", GetLastError(), id};
    });
    if (!listed)
        unlisted_ = {"thread list", GetLastError()};
}

EntryHooks::~EntryHooks() {
    for (const auto& thread : threads_)
        CloseHandle(thread.handle);
}

void EntryHooks::free_original(void* memory) noexcept {
    if (memory)
        VirtualFree(memory, 0, MEM_RELEASE);
}

void* EntryHooks::make_original(const build::EntryCode& code) const noexcept {
    std::array<std::uint8_t, longest_prologue + far_jump> bytes{};
    if (code.prologue.size() > longest_prologue)
        return nullptr;
    std::copy(code.prologue.begin(), code.prologue.end(), bytes.begin());
    emit_far_jump(bytes.data() + code.prologue.size(), image_ + code.rva + code.prologue.size());
    return executable_copy(std::span(bytes).first(code.prologue.size() + far_jump));
}

bool EntryHooks::redirect(const char* label, const build::EntryCode& code, void* wrapper, void* original) {
    auto* const entry = image_ + code.rva;
    const auto size = code.prologue.size();
    const auto refuse = [&](const Failure& failure) {
        log_line("WARN", std::string(label) + " is not hooked: " + failure.stage +
                             " (error=" + std::to_string(failure.error) +
                             " thread=" + std::to_string(failure.thread) + ")");
        return false;
    };
    if (unlisted_.stage)
        return refuse(unlisted_);
    const auto address = reinterpret_cast<std::uintptr_t>(entry);
    if (size < near_jump || size > longest_prologue || !platform::code_matches(address, code.prologue) ||
        !platform::code_matches(address + size, code.following))
        return refuse({"the game's code there is not the one it was made for"});
    HMODULE pinned{};
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                            static_cast<LPCWSTR>(wrapper), &pinned))
        return refuse({"module pin", GetLastError()});

    auto* const relay = original ? near_code(entry,
                                             [&](std::uint64_t) {
                                                 std::vector<std::uint8_t> jump(far_jump);
                                                 emit_far_jump(jump.data(), wrapper);
                                                 return jump;
                                             })
                                 : nullptr;
    if (!relay)
        return refuse({"no memory for the jump", GetLastError()});
    std::array<std::uint8_t, longest_prologue> patch{};
    patch.fill(0x90);
    patch[0] = 0xE9;
    const auto displacement = static_cast<std::int32_t>(static_cast<std::uint8_t*>(relay) - entry -
                                                        static_cast<std::ptrdiff_t>(near_jump));
    std::memcpy(patch.data() + 1, &displacement, sizeof(displacement));

    Failure failure;
    {
        const Stopped others(threads_, {entry, size});
        DWORD protection{};
        failure = others.failure();
        if (!failure.stage && std::memcmp(entry, code.prologue.data(), size))
            failure = {"the game's code changed meanwhile"};
        if (!failure.stage && !VirtualProtect(entry, size, PAGE_EXECUTE_READWRITE, &protection))
            failure = {"page protection", GetLastError()};
        if (!failure.stage) {
            std::memcpy(entry, patch.data(), size);
            VirtualProtect(entry, size, protection, &protection);
            FlushInstructionCache(GetCurrentProcess(), entry, size);
        }
    }
    if (failure.stage) {
        VirtualFree(relay, 0, MEM_RELEASE);
        return refuse(failure);
    }
    std::ostringstream line;
    line << label << " hooked at 0x" << std::hex << std::uppercase << code.rva;
    log_line("INFO", line.str());
    return true;
}

}
