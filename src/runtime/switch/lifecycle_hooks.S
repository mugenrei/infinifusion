.section .text.component_copy_trampoline,"ax",%progbits
.balign 4
.global infinifusion_switch_component_copy_trampoline
.hidden infinifusion_switch_component_copy_trampoline
.type infinifusion_switch_component_copy_trampoline,%function
infinifusion_switch_component_copy_trampoline:

    .inst 0xd10343ff
    .inst 0xa90a7bfd
    .inst 0x910283fd
    .inst 0xa90b57f6
    adrp x16, infinifusion_switch_component_copy_resume
    ldr x16, [x16, #:lo12:infinifusion_switch_component_copy_resume]
    br x16
.size infinifusion_switch_component_copy_trampoline, . - infinifusion_switch_component_copy_trampoline

.section .text.unite_parser_trampoline,"ax",%progbits
.balign 4
.global infinifusion_switch_unite_parser_trampoline
.hidden infinifusion_switch_unite_parser_trampoline
.type infinifusion_switch_unite_parser_trampoline,%function
infinifusion_switch_unite_parser_trampoline:

    .inst 0xd10283ff
    .inst 0xfd001be8
    .inst 0xa9047bfd
    .inst 0x910103fd
    adrp x16, infinifusion_switch_unite_parser_resume
    ldr x16, [x16, #:lo12:infinifusion_switch_unite_parser_resume]
    br x16
.size infinifusion_switch_unite_parser_trampoline, . - infinifusion_switch_unite_parser_trampoline

.section .note.GNU-stack,"",%progbits
