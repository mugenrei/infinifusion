.section .text.module_start,"ax",%progbits
.global __module_start
.hidden __module_start
.type __module_start,%function
__module_start:
    b .Lreturn
    .word __module_mod0 - __module_start
.Lreturn:
    ret
.size __module_start, . - __module_start

.section .rodata.mod0,"a",%progbits
.balign 4
.global __module_mod0
.hidden __module_mod0
__module_mod0:
    .ascii "MOD0"
    .word __module_dynamic - __module_mod0
    .word __module_bss_start - __module_mod0
    .word __module_bss_end - __module_mod0
    .word 0
    .word 0
    .word __module_runtime - __module_mod0

.section .rodata.module_name,"a",%progbits
    .word 0
    .word .Lname_end - .Lname
.Lname:
    .ascii "infinifusion-switch-diagnostic"
.Lname_end:
    .byte 0

.section .bss.module_runtime,"aw",%nobits
.balign 8
.global __module_runtime
.hidden __module_runtime
__module_runtime:
    .skip 0xd0

.section .text.svc,"ax",%progbits
.balign 4
.global svcQueryMemory
.hidden svcQueryMemory
.type svcQueryMemory,%function
svcQueryMemory:

    str x1, [sp, #-16]!
    svc #0x06
    ldr x2, [sp], #16
    str w1, [x2]
    ret
.size svcQueryMemory, . - svcQueryMemory

.global svcOutputDebugString
.hidden svcOutputDebugString
.type svcOutputDebugString,%function
svcOutputDebugString:

    svc #0x27
    ret
.size svcOutputDebugString, . - svcOutputDebugString

.macro direct_svc name, number
    .global \name
    .hidden \name
    .type \name,%function
\name:
    svc #\number
    ret
.endm
.macro output32_svc name, number
    .global \name
    .hidden \name
    .type \name,%function
\name:
    str x0, [sp, #-16]!
    svc #\number
    ldr x2, [sp], #16
    str w1, [x2]
    ret
.endm
.macro output64_svc name, number
    .global \name
    .hidden \name
    .type \name,%function
\name:
    str x0, [sp, #-16]!
    svc #\number
    ldr x2, [sp], #16
    str x1, [x2]
    ret
.endm

output32_svc svcCreateThread, 0x08
direct_svc svcStartThread, 0x09
direct_svc svcExitThread, 0x0a
direct_svc svcSleepThread, 0x0b
direct_svc svcCloseHandle, 0x16
output32_svc svcWaitSynchronization, 0x18
direct_svc svcSendSyncRequest, 0x21
output64_svc svcGetProcessId, 0x24
output64_svc svcGetInfo, 0x29
output32_svc svcReplyAndReceive, 0x43
direct_svc svcMapProcessMemory, 0x74
direct_svc svcUnmapProcessMemory, 0x75
output64_svc svcGetThreadId, 0x25
direct_svc svcBreak, 0x26

.global svcCreateSession
.hidden svcCreateSession
.type svcCreateSession,%function
svcCreateSession:
    stp x0, x1, [sp, #-16]!
    svc #0x40
    ldp x3, x4, [sp], #16
    str w1, [x3]
    str w2, [x4]
    ret

.section .text.postload_trampoline,"ax",%progbits
.balign 4
.global infinifusion_switch_postload_trampoline
.hidden infinifusion_switch_postload_trampoline
.type infinifusion_switch_postload_trampoline,%function
infinifusion_switch_postload_trampoline:

    .inst 0xd100c3ff
    .inst 0xa9017bfd
    .inst 0x910043fd
    .inst 0xa9024ff4
    adrp x16, infinifusion_switch_postload_resume
    ldr x16, [x16, #:lo12:infinifusion_switch_postload_resume]
    br x16
.size infinifusion_switch_postload_trampoline, . - infinifusion_switch_postload_trampoline

.section .text.mount_trampoline,"ax",%progbits
.balign 4
.global infinifusion_switch_mount_trampoline
.hidden infinifusion_switch_mount_trampoline
.type infinifusion_switch_mount_trampoline,%function
infinifusion_switch_mount_trampoline:

    .inst 0xa9bc7bfd
    .inst 0xf9000bf7
    .inst 0x910003fd
    .inst 0xa90257f6
    adrp x16, infinifusion_switch_mount_resume
    ldr x16, [x16, #:lo12:infinifusion_switch_mount_resume]
    br x16
.size infinifusion_switch_mount_trampoline, . - infinifusion_switch_mount_trampoline

.section .text.tick_trampoline,"ax",%progbits
.balign 4
.global infinifusion_switch_tick_trampoline
.hidden infinifusion_switch_tick_trampoline
.type infinifusion_switch_tick_trampoline,%function
infinifusion_switch_tick_trampoline:

    .inst 0xd102c3ff
    .inst 0x6d0423e9
    .inst 0xa9057bfd
    .inst 0x910143fd
    adrp x16, infinifusion_switch_tick_resume
    ldr x16, [x16, #:lo12:infinifusion_switch_tick_resume]
    br x16
.size infinifusion_switch_tick_trampoline, . - infinifusion_switch_tick_trampoline

.section .text.module_tls,"ax",%progbits
.balign 4
.global __aarch64_read_tp
.hidden __aarch64_read_tp
.type __aarch64_read_tp,%function
__aarch64_read_tp:
    stp x1, x2, [sp, #-16]!
    mrs x1, tpidrro_el0
    lsr x1, x1, #9
    adrp x2, infinifusion_switch_contexts
    add x2, x2, #:lo12:infinifusion_switch_contexts
    and x0, x1, #63
    ldr x0, [x2, x0, lsl #3]
1:
    cbz x0, 3f
    ldr w2, [x0]
    sub x2, x2, x1
    cbz x2, 2f
    ldr x0, [x0, #8]
    b 1b
2:
    add x0, x0, #1, lsl #12
    add x0, x0, #0xff0
    ldp x1, x2, [sp], #16
    ret
3:
    ldp x1, x2, [sp], #16
    sub sp, sp, #0x2c0
    stp x1, x2, [sp, #0x00]
    stp x3, x4, [sp, #0x10]
    stp x5, x6, [sp, #0x20]
    stp x7, x8, [sp, #0x30]
    stp x9, x10, [sp, #0x40]
    stp x11, x12, [sp, #0x50]
    stp x13, x14, [sp, #0x60]
    stp x15, x16, [sp, #0x70]
    stp x17, x18, [sp, #0x80]
    str x30, [sp, #0x90]
    mrs x1, nzcv
    mrs x2, fpcr
    mrs x3, fpsr
    stp x1, x2, [sp, #0xa0]
    str x3, [sp, #0xb0]
    stp q0, q1, [sp, #0xc0]
    stp q2, q3, [sp, #0xe0]
    stp q4, q5, [sp, #0x100]
    stp q6, q7, [sp, #0x120]
    stp q8, q9, [sp, #0x140]
    stp q10, q11, [sp, #0x160]
    stp q12, q13, [sp, #0x180]
    stp q14, q15, [sp, #0x1a0]
    stp q16, q17, [sp, #0x1c0]
    stp q18, q19, [sp, #0x1e0]
    stp q20, q21, [sp, #0x200]
    stp q22, q23, [sp, #0x220]
    stp q24, q25, [sp, #0x240]
    stp q26, q27, [sp, #0x260]
    stp q28, q29, [sp, #0x280]
    stp q30, q31, [sp, #0x2a0]
    bl infinifusion_switch_tls_base
    ldp q0, q1, [sp, #0xc0]
    ldp q2, q3, [sp, #0xe0]
    ldp q4, q5, [sp, #0x100]
    ldp q6, q7, [sp, #0x120]
    ldp q8, q9, [sp, #0x140]
    ldp q10, q11, [sp, #0x160]
    ldp q12, q13, [sp, #0x180]
    ldp q14, q15, [sp, #0x1a0]
    ldp q16, q17, [sp, #0x1c0]
    ldp q18, q19, [sp, #0x1e0]
    ldp q20, q21, [sp, #0x200]
    ldp q22, q23, [sp, #0x220]
    ldp q24, q25, [sp, #0x240]
    ldp q26, q27, [sp, #0x260]
    ldp q28, q29, [sp, #0x280]
    ldp q30, q31, [sp, #0x2a0]
    ldp x1, x2, [sp, #0xa0]
    ldr x3, [sp, #0xb0]
    msr nzcv, x1
    msr fpcr, x2
    msr fpsr, x3
    ldr x30, [sp, #0x90]
    ldp x17, x18, [sp, #0x80]
    ldp x15, x16, [sp, #0x70]
    ldp x13, x14, [sp, #0x60]
    ldp x11, x12, [sp, #0x50]
    ldp x9, x10, [sp, #0x40]
    ldp x7, x8, [sp, #0x30]
    ldp x5, x6, [sp, #0x20]
    ldp x3, x4, [sp, #0x10]
    ldp x1, x2, [sp, #0x00]
    add sp, sp, #0x2c0
    ret
.size __aarch64_read_tp, . - __aarch64_read_tp

.section .note.GNU-stack,"",%progbits
