#pragma once

#include "game/constants.hpp"
#include "unreal/property_layout.hpp"
#include "unreal/property_chain.hpp"
#include "unreal/engine_bindings.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace infinifusion::runtime::windows::build {

struct Image {
    static constexpr std::uint32_t timestamp = 0x6790DFF5;
    static constexpr std::uint32_t image_size = 0x14C6D000;
};

struct Allocator {
    using Image = build::Image;
    static constexpr std::uintptr_t global_rva = 0x4375EB0;
    static constexpr std::uintptr_t wrapper_rva = 0xDC8E40;
    static constexpr std::ptrdiff_t realloc_slot = 0x20;
    static constexpr std::array<std::uint8_t, 79> wrapper_bytes{
        0x48, 0x89, 0x5C, 0x24, 0x08, 0x48, 0x89, 0x74, 0x24, 0x10, 0x57, 0x48, 0x83, 0xEC, 0x20, 0x48,
        0x8B, 0xF1, 0x41, 0x8B, 0xD8, 0x48, 0x8B, 0x0D, 0x54, 0xD0, 0x5A, 0x03, 0x48, 0x8B, 0xFA, 0x48,
        0x85, 0xC9, 0x75, 0x0C, 0xE8, 0xF7, 0x13, 0xFF, 0xFF, 0x48, 0x8B, 0x0D, 0x40, 0xD0, 0x5A, 0x03,
        0x48, 0x8B, 0x01, 0x44, 0x8B, 0xCB, 0x4C, 0x8B, 0xC7, 0x48, 0x8B, 0xD6, 0x48, 0x8B, 0x5C, 0x24,
        0x30, 0x48, 0x8B, 0x74, 0x24, 0x38, 0x48, 0x83, 0xC4, 0x20, 0x5F, 0x48, 0xFF, 0x60, 0x20};
};

struct Serial {
    static constexpr std::ptrdiff_t registry_this_delta = 0x10;
    static constexpr std::ptrdiff_t master_offset = 0xB8;
    using Image = build::Image;
    static constexpr std::uintptr_t operation_rva = 0x10A4B70;

    static constexpr std::array<std::uint8_t, 150> code{
        0x40, 0x57, 0x48, 0x83, 0xEC, 0x20, 0x4C, 0x8B, 0xC9, 0x3B, 0x51, 0x24, 0x7D, 0x2B, 0x8B, 0xC2, 0x99,
        0x0F, 0xB7, 0xD2, 0x03, 0xC2, 0x44, 0x8B, 0xC0, 0x0F, 0xB7, 0xC0, 0x2B, 0xC2, 0x48, 0x8B, 0x51, 0x10,
        0x48, 0x98, 0x41, 0xC1, 0xF8, 0x10, 0x4D, 0x63, 0xC0, 0x48, 0x8D, 0x0C, 0x40, 0x4A, 0x8B, 0x04, 0xC2,
        0x48, 0x8D, 0x3C, 0xC8, 0xEB, 0x02, 0x33, 0xFF, 0x8B, 0x47, 0x10, 0x85, 0xC0, 0x75, 0x4E, 0x48, 0x89,
        0x5C, 0x24, 0x30, 0xBB, 0x01, 0x00, 0x00, 0x00, 0xF0, 0x41, 0x0F, 0xC1, 0x99, 0xB8, 0x00, 0x00, 0x00,
        0xFF, 0xC3, 0x81, 0xFB, 0xE8, 0x03, 0x00, 0x00, 0x7F, 0x20, 0x44, 0x8B, 0xCB, 0x4C, 0x8D, 0x05, 0x97,
        0xA6, 0x30, 0x02, 0xBA, 0x92, 0x01, 0x00, 0x00, 0x48, 0x8D, 0x0D, 0xD3, 0xA4, 0x00, 0x02, 0xE8, 0xF6,
        0x51, 0xD9, 0xFF, 0xE8, 0x31, 0x86, 0xD9, 0xFF, 0x33, 0xC0, 0xF0, 0x0F, 0xB1, 0x5F, 0x10, 0x0F, 0x45,
        0xD8, 0x8B, 0xC3, 0x48, 0x8B, 0x5C, 0x24, 0x30, 0x48, 0x83, 0xC4, 0x20, 0x5F, 0xC3};
};

struct Dispatch {
    using Image = build::Image;
    static constexpr std::ptrdiff_t slot = 68 * sizeof(void*);
    static constexpr std::uintptr_t object_rva = 0x10B3830;
    static constexpr std::uintptr_t actor_rva = 0x1FFEB60;
    static constexpr std::array<std::uint8_t, 32> object_prefix{
        0x40, 0x55, 0x56, 0x57, 0x41, 0x54, 0x41, 0x55, 0x41, 0x56, 0x41, 0x57, 0x48, 0x81, 0xEC, 0xF0,
        0x00, 0x00, 0x00, 0x48, 0x8D, 0x6C, 0x24, 0x30, 0x48, 0x89, 0x9D, 0x18, 0x01, 0x00, 0x00, 0x48};
    static constexpr std::array<std::uint8_t, 32> actor_prefix{
        0x48, 0x89, 0x5C, 0x24, 0x10, 0x48, 0x89, 0x6C, 0x24, 0x18, 0x57, 0x48, 0x83, 0xEC, 0x20, 0xF7,
        0x82, 0xB0, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x49, 0x8B, 0xE8, 0x48, 0x8B, 0xFA, 0x48};
};

struct Values {
    using Image = build::Image;
    static constexpr std::string_view import_bytes =
        "48895c240848896c2410488974241848897c242041564883ec30488b6c24684d8bf0488bda4c8bc5418bd1418bf9488bf1e8"
        "da27890084c074304885db742b488b4424600fbaef1b4c8b16448bcf48896c24284d8bc6488bd34889442420488bce41ff92"
        "b0000000eb0233c0488b5c2440488b6c2448488b742450488b7c24584883c430415ec3";
    static constexpr std::string_view copy_bytes =
        "405341544155415641574883ec40448b515c4d8bf0458be14c8bfa488bd9458d6aff41f7da440369584523eaf781b0000000"
        "00100000741b488b89b8000000458bcc488b01ff90b000000084c00f850d010000f783b000000000200000741f450fafec49"
        "8bd6498bcf4d63c54883c440415f415e415d415c5be95ceb0702488b4350488d4c242048894424284889bc24800000004889"
        "5c2420c7442430ffffffff66c74424340101c644243600e8eecf8bff488b7c24284885ff0f849800000048896c2470488974"
        "2478660f1f4400004585e47e5c33db4963ed498bf40f1f0048634f4c4803cb4a8d14314e8d14394c3bd274348b4740480fba"
        "e01e73148b473c498bca0faf47384c63c0e8caea0702eb16488b074c8bc2448b4f38498bd2488bcfff90b80000004803dd48"
        "83ee0175af488b4720488d4c24204889442428e85ccf8bff488b7c24284885ff7582488b742478488b6c2470488bbc248000"
        "00004883c440415f415e415d415c5bc3";
    static constexpr std::string_view initialize_bytes =
        "4889542410535556574154415541564883ec20448b495c488bda8b71584c8bf1ffce458be04103f133d241f7d9488bcb4123"
        "f18bc689742470410fafc04c63c0e861840702498bbeb80000004533ed4885ff7439488b07488bcfff501084c075284585e4"
        "7e234863ee418bf40f1f4000488b07488bd3488bcfff50184803dd4883ee0175eb8b742470448b6f0845396e580f8e930000"
        "00498b5e704c897c24604532ff4885db0f84790000004c8b7424684584ff756f8b43380faf433c03434c413bc57e504585e4"
        "7e4e4863ee498bfe498bf48b4340480fbae009731a8b433833d20faf433c48634b4c4803cf4c63c0e8b1830702eb13486353"
        "4c488bcb488b034803d7ff90f80000004803fd4883ee0175c0eb0341b701488b5b588b7424704885db758c4c8b7c24604883"
        "c420415e415d415c5f5e5d5bc3";
    static constexpr std::string_view user_initialize_bytes =
        "405355564883ec20418be8488bda488bf1e88aad89fe4885db0f84af00000048897c2440488dbed8000000488b07488bcf4c"
        "89742450ff503884c07409488b07488bcfff5020488b07488bcfff50104c8bf04885c0746d8b565c448d42fff7da44034658"
        "4423c285ed7e594c897c2458488bfd4d63f866660f1f84000000000041b9010000004d8bc6488bd3488bcee8cc4589fe488b"
        "d3488d4c2448e8af099afe488bd3488bcee814bc85fe488d4c2448e8ea0c9afe4903df4883ef0175c14c8b7c2458488b7c24"
        "404c8b7424504883c4205e5d5bc3";
    static constexpr std::string_view destroy_bytes =
        "4055415441574883ec30f781b0000000006000004c8be2458bf8488be90f852f0100008b415c8b495848895c2458488b9db8"
        "00000048897424608d70ff03f148897c2468f7d84c896c242823f04c897424204533ed897424504885db7442488b03488bcb"
        "ff502884c0742e4585ff7e294c63f6498bfc418bf70f1f8000000000488b03488bd7488bcbff50304903fe4883ee0175eb8b"
        "742450448b6b088b4d58413bcd0f8e90000000488b9d800000004532f64885db0f847d00000048b900000000100000004584"
        "f6756e8b433c0faf433803434c413bc57e4f48854b40754c4585ff7e474863ee33ff498bf70f1f00488b434048c1e824f6d0"
        "a80174164863534c488bcb488b034803d74903d4ff90f00000004803fd4883ee0175d348b90000000010000000eb0341b601"
        "488b5b688b7424504885db758d4c8b6c2428488b7c2468488b742460488b5c24584c8b7424204883c430415f415c5dc3";
    static constexpr std::string_view name_bytes =
        "40534883ec20837a0800488bd97405488b12eb07488d1595a9d90041b801000000e8aa29bafe488bc34883c4205bc3";
    static constexpr std::string_view add_bytes =
        "48895c241048896c2418565741564883ec20488bda488bf1488bd1498be8488d4c2440e868caffff4c8b76284d85f6751f8b"
        "4608c1e804a801750d488bcee81d07ebfee80817e6fee8136054004c8bf04c8b06488bd3488bce41ff90a0020000418b565c"
        "458b465841ffc84403c2f7da4423c233d24963c8e83389bcfe4d8b1641b801000000488bd0498bce488bf841ff92b0020000"
        "41b9010000004c8bc5488bd7498bcee8b69bd4fe4c8b0e4c8bc7488bd3488bce41ff9178020000488d0d94c93102ff15966d"
        "e700488b5c2440488d5424404c8bc3488d0d7270f101e87dda6cfe48634424404533c083f8ff7411488d1440488b055570f1"
        "01488d0cd0eb03498bc883690801751f498bd04c89442440488bcbe8a6c30000488bd3488d0d2c70f101e887215bfe488d0d"
        "28c93102488b5c2448488b6c24504883c420415e5f5e48ff251f6de700";
    static constexpr std::string_view remove_bytes =
        "48895c241848897424204889542410574883ec20488bda488bf9488bd1488d4c2430e8f940feff488b77284885f6751f8b47"
        "08c1e804a801750d488bcfe8ae7de9fee8998de4fee8a4d65200488bf08b4f383b4f640f84da0000008bcbe80e77cafe0344"
        "243c4c8d4768488b4f704c635f784885c948984c0f45c1498d4bff4823c8418b148883faff0f84a60000004c8b4f304863ca"
        "488d044949391cc1740f418b54c11083faff75e9e986000000488d0449498b5cc1084d8d14c18b47383b47647440418d43ff"
        "4863c8496342144823c8418b04884d8d048883f8ff7425903bc2741948984c8d40014e8d0440438b04c14f8d04c183f8ff75"
        "e5eb07418b421041890041b801000000488d4f30e81d9c59fe4885db741d488b0641b801000000488bd3488bceff90b80200"
        "00488bcbe88b3dbafe488d0dac3f3002ff15aee3e500488b5c2430488d5424304c8bc3488d0d8ae6ef01e895506bfe486344"
        "24304533c083f8ff7411488d1440488b056de6ef01488d0cd0eb03498bc883690801751f498bd04c89442430488bcbe8be39"
        "ffff488bd3488d0d44e6ef01e89f9759fe488d0d403f3002488b5c2440488b7424484883c4205f48ff253ae3e500";
    static constexpr std::string_view identical_bytes =
        "4c8bdc49895b0849896b10565741564883ec50418be9498bf04c8bf2488bd94d85c00f84ca000000f681b000000002743148"
        "8b89b8000000498d531841c6431800498953b8498bd6488b01ff90c000000084c0740d0fb6842480000000e992000000488b"
        "4350488d4c2430488944243848895c2430c7442440ffffffff66c74424440101c644244600e8b2d98bff488b7c24384885ff"
        "745633db395f387e32908bc3448bcd0faf473c488bcf4863d04863474c4803d0488b074c8d04324903d6ff908800000084c0"
        "7428ffc33b5f387ccf488b4720488d4c24304889442438e85cd98bff488b7c24384885ff75aab001eb0232c0488b5c247048"
        "8b6c24784883c450415e5f5ec3";
    static constexpr std::uintptr_t add_rva = 0x21FD920;
    static constexpr std::uintptr_t remove_rva = 0x2216290;
    static constexpr std::uintptr_t initialize_rva = 0xF4DCC0;
    static constexpr std::uintptr_t user_initialize_rva = 0x26B2F20;
    static constexpr std::uintptr_t destroy_rva = 0xF487F0;
    static constexpr std::uintptr_t copy_rva = 0xF47580;
    static constexpr std::uintptr_t identical_rva = 0xF46BE0;
    static constexpr std::uintptr_t import_rva = 0x803620;
    static constexpr std::uintptr_t name_rva = 0x23146B0;
    static constexpr std::ptrdiff_t structure_initialize_slot = 0x2b0;
    static constexpr std::ptrdiff_t structure_destroy_slot = 0x2b8;
    static constexpr std::ptrdiff_t property_initialize_slot = 0xf8;
    static constexpr std::ptrdiff_t property_destroy_slot = 0xf0;
    static constexpr std::ptrdiff_t property_alignment_slot = 0x110;
    static constexpr std::ptrdiff_t property_copy_slot = 0xb8;
    static constexpr std::ptrdiff_t property_identical_slot = 0x88;
    static constexpr std::ptrdiff_t property_export_slot = 0xa8;
    static constexpr std::ptrdiff_t property_import_slot = 0xb0;
    static constexpr std::ptrdiff_t table_add_slot = 0x2a8;
    static constexpr std::ptrdiff_t table_remove_slot = 0x2a0;
    static constexpr std::ptrdiff_t structure_alignment = 0x5c;
};

struct Objects {
    static constexpr std::uint32_t need_postload = 0x1000u;
    static constexpr std::uint32_t class_default = 0x10u;
    static constexpr std::ptrdiff_t object_index = 0xC;
    using Image = build::Image;
    static constexpr std::uintptr_t registry_rva = 0x043FA660;
    static constexpr std::uintptr_t append_string_rva = 0x00EBB6F0;
    static constexpr std::int32_t elements_per_chunk = 0x10000;
    static constexpr std::size_t item_size = 0x18;
    static constexpr std::string_view registry_pattern =
        "48 8B ?? ?? ?? ?? ?? 48 8B ?? ?? 48 8D ?? ?? EB ?? 33 ?? 8B ?? ?? C1 ??";
    static constexpr std::string_view append_string_pattern =
        "48 89 ?? ?? ?? E8 ?? ?? ?? ?? 48 8B ?? ?? 48 85 ?? 75 ?? 48 8B ?? ?? ?? 48 8B ??";
    static constexpr std::array<std::uint8_t, 60> cdo_schema_bytes{
        0x40, 0x53, 0x48, 0x83, 0xEC, 0x20, 0x48, 0x8B, 0x59, 0x40, 0x48, 0x85, 0xDB, 0x74, 0x25,
        0x48, 0x8B, 0x83, 0x18, 0x01, 0x00, 0x00, 0x48, 0x85, 0xC0, 0x75, 0x1B, 0x48, 0x8B, 0x03,
        0x48, 0x8B, 0xCB, 0xFF, 0x90, 0xA0, 0x03, 0x00, 0x00, 0x48, 0x8B, 0x83, 0x18, 0x01, 0x00,
        0x00, 0x48, 0x83, 0xC4, 0x20, 0x5B, 0xC3, 0x33, 0xC0, 0x48, 0x83, 0xC4, 0x20, 0x5B, 0xC3};
    static constexpr std::uintptr_t cdo_schema_rva = 0xF4A550;
    static constexpr std::uintptr_t default_postload_rva = 0x01062740;
    static constexpr std::ptrdiff_t postload_slot = 0x70;
    struct RegistryHeader {
        std::uintptr_t chunks{}, preallocated{};
        std::int32_t max_elements{}, num_elements{}, max_chunks{}, num_chunks{};
        bool operator==(const RegistryHeader&) const = default;
    };
    static_assert(sizeof(RegistryHeader) == 0x20);
    static_assert(offsetof(RegistryHeader, num_elements) == 0x14);
    struct Slot {
        void* object{};
        std::uint32_t flags{}, cluster{};
        std::int32_t serial{}, padding{};
    };
    static_assert(sizeof(Slot) == 0x18 && offsetof(Slot, serial) == 0x10);
    static constexpr unreal::FieldChainLayout field_chain{0x40, 0x50, 0x20, 0x28};
    static constexpr unreal::PropertyHeaderLayout property_header{0x50, 0x08, 0x28, 0x38, 0x3c, 0x40, 0x4c};
    static constexpr unreal::ReflectionLayout reflection{.property = property_header,
                                                         .fields = field_chain,
                                                         .object_flags = 8,
                                                         .object_class = 0x10,
                                                         .object_outer = 0x20,
                                                         .structure_children = 0x48,
                                                         .ufield_next = 0x28,
                                                         .structure_size = 0x58,
                                                         .structure_alignment = Values::structure_alignment,
                                                         .field_class_name = 0,
                                                         .property_inner = 0x78,
                                                         .property_second = 0x80,
                                                         .bool_byte = 0x79,
                                                         .bool_mask = 0x7b,
                                                         .class_default_object = 0x118,
                                                         .bool_byte_mask = 0x7a,
                                                         .enum_names = 0x40,
                                                         .array_data = 0,
                                                         .array_num = 8,
                                                         .array_max = 12,
                                                         .function_flags = 0xb0,
                                                         .function_parameter_bytes = 0xb6,
                                                         .function_num_parameters = 0xb4,
                                                         .function_return_offset = 0xb8,
                                                         .function_native = 0xd8,
                                                         .table_row_struct = 0x28,
                                                         .table_row_map = 0x30,
                                                         .table_pair_name = 0,
                                                         .table_pair_value = 8,
                                                         .table_pair_stride = 24};
};

struct ScriptCalls {
    using Image = build::Image;
    static constexpr std::uintptr_t natives_rva = 0x43F9210;
    struct Handler {
        std::uint8_t opcode;
        std::uintptr_t rva;
        std::size_t size;
        std::array<std::uint8_t, 32> prefix;
    };
    static constexpr std::array<Handler, 3> handlers{{
        {0x00, 0x10C3190, 32, {0x48, 0x89, 0x6C, 0x24, 0x18, 0x56, 0x48, 0x83, 0xEC, 0x60, 0x48,
                               0x8B, 0x42, 0x20, 0x48, 0x8B, 0xE9, 0x4D, 0x8B, 0xC8, 0x48, 0x8B,
                               0xF2, 0x48, 0x8B, 0x08, 0x48, 0x83, 0xC0, 0x08, 0x48, 0x89}},
        {0x48, 0x10C3140, 32, {0x48, 0x8B, 0x42, 0x20, 0x4D, 0x8B, 0xC8, 0x48, 0x8B, 0x08, 0x48,
                               0x83, 0xC0, 0x08, 0x48, 0x89, 0x42, 0x20, 0x48, 0x8B, 0x42, 0x78,
                               0x48, 0x89, 0x4A, 0x30, 0x48, 0x39, 0x08, 0x74, 0x0A, 0x90}},
        {0x68, 0x10C0D20, 32, {0x48, 0x8B, 0x42, 0x20, 0x4C, 0x8B, 0x08, 0x48, 0x83, 0xC0, 0x08,
                               0x48, 0x89, 0x42, 0x20, 0x49, 0x8B, 0x49, 0x20, 0x48, 0x8B, 0x89,
                               0x18, 0x01, 0x00, 0x00, 0x49, 0xFF, 0xA1, 0xD8, 0x00, 0x00}},
    }};
    static constexpr unreal::ScriptCallLayout layout{.frame_node = 0x10,
                                                     .frame_object = 0x18,
                                                     .frame_code = 0x20,
                                                     .frame_locals = 0x28,
                                                     .frame_most_recent_property = 0x30,
                                                     .frame_most_recent_address = 0x38,
                                                     .frame_out_parms = 0x78,
                                                     .frame_current_native = 0x88,
                                                     .out_property = 0,
                                                     .out_address = 8,
                                                     .out_next = 0x10,
                                                     .out_record_size = 0x18,
                                                     .local_variable = 0x00,
                                                     .local_out_variable = 0x48,
                                                     .end_parameters = 0x16,
                                                     .call_math = 0x68};
    struct Code {
        std::uintptr_t rva;
        std::size_t size;
        std::array<std::uint8_t, 32> prefix;
    };

    static constexpr Code script_function{
        0x10B3BD0, 32, {0x48, 0x89, 0x5C, 0x24, 0x08, 0x48, 0x89, 0x6C, 0x24, 0x10, 0x48, 0x89, 0x74, 0x24, 0x18, 0x57,
                        0x41, 0x56, 0x41, 0x57, 0x48, 0x83, 0xEC, 0x30, 0x4C, 0x8B, 0x72, 0x10, 0x49, 0x8B, 0xF8, 0x48}};

    static constexpr std::uintptr_t script_body_rva = 0x10B3CE0;
    static constexpr std::array<std::uint8_t, 5> script_body_prologue{0x48, 0x89, 0x5C, 0x24, 0x08};
    static constexpr std::array<std::uint8_t, 27> script_body_following{
        0x48, 0x89, 0x74, 0x24, 0x20, 0x57, 0x48, 0x83, 0xEC, 0x70, 0x48, 0x8B, 0x05, 0xC2,
        0x6E, 0x22, 0x03, 0x48, 0x33, 0xC4, 0x48, 0x89, 0x44, 0x24, 0x60, 0x48, 0x8B};
};

struct Tick {
    using Image = build::Image;
    static constexpr std::uintptr_t rva = 0x022627D0;
    static constexpr std::string_view pattern =
        "44 88 44 24 18 55 53 57 41 54 41 57 48 8D 6C 24 C9 48 81 EC C0 00 00 00";
    static constexpr std::array<std::uint8_t, 17> prologue{
        0x44, 0x88, 0x44, 0x24, 0x18, 0x55, 0x53, 0x57, 0x41, 0x54, 0x41, 0x57, 0x48, 0x8D, 0x6C, 0x24, 0xC9};
};

struct Hooks {
    using Image = build::Image;
    static constexpr std::uintptr_t entry_rva = 0x01056840;
    static constexpr std::array<std::uint8_t, 6> prologue{0x40, 0x53, 0x48, 0x83, 0xEC, 0x20};
    static constexpr std::array<std::uint8_t, 26> following{
        0x48, 0x8B, 0xD9, 0x8B, 0x49, 0x08, 0x8B, 0xC1, 0xC1, 0xE8, 0x0C, 0xA8, 0x01,
        0x74, 0x63, 0x0F, 0xBA, 0xF1, 0x0C, 0x89, 0x4B, 0x08, 0x48, 0x8B, 0xCB, 0xE8};
};

struct UniteParser {
    using Image = build::Image;
    static constexpr std::uintptr_t entry_rva = 0xB1CA60;
    static constexpr std::array<std::uint8_t, 5> prologue{0x48, 0x89, 0x4C, 0x24, 0x08};
    static constexpr std::array<std::uint8_t, 14> following{0x55, 0x56, 0x41, 0x55, 0x48, 0x8B, 0xEC,
                                                            0x48, 0x81, 0xEC, 0x80, 0x00, 0x00, 0x00};
};

struct UnitCap {
    using Image = build::Image;
    static constexpr std::uintptr_t entry_rva = 0xAAF010;
    static constexpr std::array<std::uint8_t, 5> prologue{0x44, 0x88, 0x44, 0x24, 0x18};
    static constexpr std::array<std::uint8_t, 21> following{0x48, 0x89, 0x4C, 0x24, 0x08, 0x53, 0x55,
                                                            0x56, 0x57, 0x41, 0x54, 0x41, 0x55, 0x41,
                                                            0x56, 0x41, 0x57, 0x48, 0x83, 0xEC, 0x38};

    static constexpr std::array<game::CodeSite, 1> big_cap{
        {{0xAAF13A, 0, game::CodeSite::Encoding::X86Imm32, 1, 5, {0xB9, 0x0F, 0x27, 0x00, 0x00}}}};
};

namespace limit_999 {
constexpr auto imm = game::CodeSite::Encoding::X86Imm32;
constexpr game::CodeSite cmp_ecx(std::uintptr_t rva) { return {rva, 0, imm, 2, 6, {0x81, 0xF9, 0xE7, 0x03, 0, 0}}; }
constexpr game::CodeSite cmp_edx(std::uintptr_t rva) { return {rva, 0, imm, 2, 6, {0x81, 0xFA, 0xE7, 0x03, 0, 0}}; }
constexpr game::CodeSite cmp_eax(std::uintptr_t rva) { return {rva, 0, imm, 1, 5, {0x3D, 0xE7, 0x03, 0, 0}}; }
constexpr game::CodeSite mov_ebx(std::uintptr_t rva) { return {rva, 0, imm, 1, 5, {0xBB, 0xE7, 0x03, 0, 0}}; }
constexpr game::CodeSite mov_edi(std::uintptr_t rva) { return {rva, 0, imm, 1, 5, {0xBF, 0xE7, 0x03, 0, 0}}; }
constexpr game::CodeSite mov_ecx(std::uintptr_t rva) { return {rva, 0, imm, 1, 5, {0xB9, 0xE7, 0x03, 0, 0}}; }
}
struct StatItems {
    using Image = build::Image;
    using Site = game::CodeSite;
    struct Entry {
        std::uintptr_t rva;
        std::array<std::uint8_t, 5> prologue;
        std::array<std::uint8_t, 14> following;
    };
    static constexpr std::array<std::uint8_t, 5> save_rbx_8{0x48, 0x89, 0x5C, 0x24, 0x08},
        save_rbx_10{0x48, 0x89, 0x5C, 0x24, 0x10}, save_rbx_18{0x48, 0x89, 0x5C, 0x24, 0x18};

    static constexpr Entry nahobino_add{
        0xA54300, save_rbx_8, {0x48, 0x89, 0x6C, 0x24, 0x10, 0x48, 0x89, 0x74, 0x24, 0x18, 0x57, 0x48, 0x83, 0xEC}};
    static constexpr std::array<Site, 3> nahobino_add_hp{limit_999::cmp_ecx(0xA5437B), limit_999::cmp_eax(0xA54386), limit_999::mov_ebx(0xA5438D)};
    static constexpr std::array<Site, 3> nahobino_add_mp{limit_999::cmp_ecx(0xA54345), limit_999::cmp_eax(0xA54350), limit_999::mov_ebx(0xA54357)};

    static constexpr Entry demon_add{
        0xA543C0, save_rbx_8, {0x48, 0x89, 0x6C, 0x24, 0x10, 0x48, 0x89, 0x74, 0x24, 0x18, 0x57, 0x41, 0x56, 0x41}};
    static constexpr std::array<Site, 3> demon_add_hp{limit_999::cmp_ecx(0xA54450), limit_999::cmp_eax(0xA5445B), limit_999::mov_edi(0xA54462)};
    static constexpr std::array<Site, 3> demon_add_mp{limit_999::cmp_ecx(0xA5441C), limit_999::cmp_eax(0xA54427), limit_999::mov_edi(0xA5442E)};

    static constexpr Entry nahobino_preview{
        0xA54AF0, save_rbx_10, {0x55, 0x56, 0x57, 0x41, 0x54, 0x41, 0x55, 0x41, 0x56, 0x41, 0x57, 0x48, 0x8D, 0x6C}};
    static constexpr std::array<Site, 2> nahobino_preview_hp{limit_999::mov_ecx(0xA54D13), limit_999::cmp_edx(0xA54D1E)};
    static constexpr std::array<Site, 2> nahobino_preview_mp{limit_999::mov_ecx(0xA54DE4), limit_999::cmp_edx(0xA54DEF)};

    static constexpr Entry demon_preview{
        0xA55090, save_rbx_10, {0x55, 0x56, 0x57, 0x41, 0x54, 0x41, 0x55, 0x41, 0x56, 0x41, 0x57, 0x48, 0x8B, 0xEC}};
    static constexpr std::array<Site, 2> demon_preview_hp{limit_999::mov_ecx(0xA5536A), limit_999::cmp_edx(0xA55374)};
    static constexpr std::array<Site, 2> demon_preview_mp{limit_999::mov_ecx(0xA5543A), limit_999::cmp_edx(0xA55445)};

    static constexpr Entry demon_use{
        0xA557C0, save_rbx_18, {0x55, 0x56, 0x57, 0x41, 0x54, 0x41, 0x57, 0x48, 0x83, 0xEC, 0x20, 0x45, 0x33, 0xFF}};
    static constexpr std::array<Site, 3> demon_use_mp{limit_999::cmp_edx(0xA55AC2), limit_999::mov_ecx(0xA55ACA), limit_999::cmp_eax(0xA55AD5)};

    static constexpr Entry nahobino_use{
        0xA55CD0, save_rbx_10, {0x48, 0x89, 0x6C, 0x24, 0x18, 0x56, 0x57, 0x41, 0x54, 0x41, 0x56, 0x41, 0x57, 0x48}};
    static constexpr std::array<Site, 3> nahobino_use_mp{limit_999::cmp_edx(0xA55F17), limit_999::mov_ecx(0xA55F1F), limit_999::cmp_eax(0xA55F29)};
};

struct Facts {
    using Image = build::Image;

    static constexpr std::uintptr_t passive_record_rva = 0xB0F010;
    static constexpr std::array<std::uint8_t, 5> passive_record{0xE9, 0x7B, 0xC3, 0xAB, 0x06};
    static constexpr std::uintptr_t passive_record_body_rva = 0x75CB390;
    static constexpr std::array<std::uint8_t, 16> passive_record_body{0x40, 0x53, 0x48, 0x83, 0xEC, 0x20, 0x89, 0xCB,
                                                                      0xE8, 0x83, 0xE1, 0x55, 0xF9, 0x89, 0xDA, 0x48};
};

struct Capacity {
    using Image = build::Image;
    using Site = game::CodeSite;
    using Encoding = Site::Encoding;
    static constexpr std::int8_t count = 0, highest = -1, below_highest = -2;
    static constexpr std::array<Site, 8> miracle_count{{

        Site{0xACC170, count, Encoding::X86Imm32, 1, 5, {0xB8, 0x92, 0x00, 0x00, 0x00}},

        Site{0x735ACF6, below_highest, Encoding::X86Imm32, 1, 5, {0x3D, 0x90, 0x00, 0x00, 0x00}},

        Site{0xACBC64, highest, Encoding::X86Imm32, 2, 6, {0x81, 0xFB, 0x91, 0x00, 0x00, 0x00}},

        Site{0xACC05F, count, Encoding::X86Imm32, 2, 6, {0x81, 0xFB, 0x92, 0x00, 0x00, 0x00}},

        Site{0xACC711, count, Encoding::X86Imm32, 2, 6, {0x81, 0xFB, 0x92, 0x00, 0x00, 0x00}},

        Site{0x7315CA0, highest, Encoding::X86Imm32, 2, 6, {0x81, 0xFB, 0x91, 0x00, 0x00, 0x00}},

        Site{0x7315DA6, count, Encoding::X86Imm32, 2, 6, {0x81, 0xFB, 0x92, 0x00, 0x00, 0x00}},

        Site{0x73621A8, count, Encoding::X86Imm32, 2, 6, {0x81, 0xFB, 0x92, 0x00, 0x00, 0x00}},
    }};
    static constexpr std::array<game::CapacitySites, 1> bindings{{{&game::miracle_count, miracle_count}}};
};

struct Diagnostics {
    using Image = build::Image;
    static constexpr std::ptrdiff_t frame_node = 0x10, frame_object = 0x18, frame_code = 0x20;
    static constexpr std::ptrdiff_t function_script = 0x60, function_exec = 0xD8;
    struct BlueprintTemplate {
        static constexpr std::uintptr_t entry_rva = 0x1FEB790;
        static constexpr std::uintptr_t resume_rva = 0x1FEB79A;
        static constexpr std::array<std::uint8_t, 10> entry{0x48, 0x89, 0x5C, 0x24, 0x20,
                                                            0x4C, 0x89, 0x44, 0x24, 0x18};
        static constexpr std::array<std::uint8_t, 10> following{0x55, 0x56, 0x57, 0x48, 0x81,
                                                                0xEC, 0xE0, 0,    0,    0};
    };
    struct BlueprintCreation {
        static constexpr std::uintptr_t entry_rva = 0x1FFD060;
        static constexpr std::uintptr_t resume_rva = 0x1FFD069;
        static constexpr std::uintptr_t null_component_rva = 0x1FFD2E9;
        static constexpr std::array<std::uint8_t, 9> entry{0x48, 0x85, 0xD2, 0x0F, 0x84,
                                                           0x80, 0x02, 0x00, 0x00};
        static constexpr std::array<std::uint8_t, 7> following{0x48, 0x89, 0x54, 0x24, 0x10, 0x53, 0x57};
    };
    struct Nkm {
        static constexpr std::uintptr_t entry_rva = 0xD151E0, destination_rva = 0xBF95020;
        static constexpr std::array<std::uint8_t, 5> entry_bytes{0xE9, 0x3B, 0xFE, 0x27, 0x0B};
        static constexpr std::array<std::uint8_t, 16> destination_bytes{
            0x48, 0x89, 0x5C, 0x24, 0x08, 0x48, 0x89, 0x74, 0x24, 0x18, 0x57, 0x48, 0x83, 0xEC, 0x30, 0x31};
    };
    struct Table {
        static constexpr std::size_t vtable_count = 86;
        static constexpr std::size_t slot79 = 79;
        static constexpr std::uintptr_t slot79_rva = 0x21FDA70;
        static constexpr std::size_t slot84 = Values::table_remove_slot / sizeof(void*);
        static constexpr std::size_t slot85 = Values::table_add_slot / sizeof(void*);

        static constexpr auto addrow_bytes = [] {
            std::array<std::uint8_t, Values::add_bytes.size() / 2> out{};
            const auto digit = [](char c) -> unsigned {
                return c <= '9' ? unsigned(c - '0') : unsigned(c - 'a' + 10);
            };
            for (std::size_t i = 0; i < out.size(); ++i)
                out[i] = static_cast<std::uint8_t>(digit(Values::add_bytes[i * 2]) * 16 +
                                                   digit(Values::add_bytes[i * 2 + 1]));
            return out;
        }();
    };
};

}
