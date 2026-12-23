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

.section .text.unit_cap_trampoline,"ax",%progbits
.balign 4
.global infinifusion_switch_unit_cap_trampoline
.hidden infinifusion_switch_unit_cap_trampoline
.type infinifusion_switch_unit_cap_trampoline,%function
infinifusion_switch_unit_cap_trampoline:

    .inst 0xd10203ff
    .inst 0xa9027bfd
    .inst 0x910083fd
    .inst 0xa9036ffc
    adrp x16, infinifusion_switch_unit_cap_resume
    ldr x16, [x16, #:lo12:infinifusion_switch_unit_cap_resume]
    br x16
.size infinifusion_switch_unit_cap_trampoline, . - infinifusion_switch_unit_cap_trampoline

.section .text.script_body_trampoline,"ax",%progbits
.balign 4
.global infinifusion_switch_script_body_trampoline
.hidden infinifusion_switch_script_body_trampoline
.type infinifusion_switch_script_body_trampoline,%function
infinifusion_switch_script_body_trampoline:

    .inst 0xd101c3ff
    .inst 0xa9047bfd
    .inst 0x910103fd
    .inst 0xf9002bf5
    adrp x16, infinifusion_switch_script_body_resume
    ldr x16, [x16, #:lo12:infinifusion_switch_script_body_resume]
    br x16
.size infinifusion_switch_script_body_trampoline, . - infinifusion_switch_script_body_trampoline

.section .text.process_internal_trampoline,"ax",%progbits
.balign 4
.global infinifusion_switch_process_internal_trampoline
.hidden infinifusion_switch_process_internal_trampoline
.type infinifusion_switch_process_internal_trampoline,%function
infinifusion_switch_process_internal_trampoline:

    .inst 0xd10203ff
    .inst 0xa9057bfd
    .inst 0x910143fd
    .inst 0xa90657f6
    adrp x16, infinifusion_switch_process_internal_resume
    ldr x16, [x16, #:lo12:infinifusion_switch_process_internal_resume]
    br x16
.size infinifusion_switch_process_internal_trampoline, . - infinifusion_switch_process_internal_trampoline

.section .note.GNU-stack,"",%progbits
