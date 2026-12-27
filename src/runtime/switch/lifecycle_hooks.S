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

.section .text.save_body_trampoline,"ax",%progbits
.balign 4
.global infinifusion_switch_save_body_trampoline
.hidden infinifusion_switch_save_body_trampoline
.type infinifusion_switch_save_body_trampoline,%function
infinifusion_switch_save_body_trampoline:

    .inst 0xa9bc7bfd
    .inst 0xf9000bf7
    .inst 0x910003fd
    .inst 0xa90257f6
    adrp x16, infinifusion_switch_save_body_resume
    ldr x16, [x16, #:lo12:infinifusion_switch_save_body_resume]
    br x16
.size infinifusion_switch_save_body_trampoline, . - infinifusion_switch_save_body_trampoline

.section .text.save_state_trampoline,"ax",%progbits
.balign 4
.global infinifusion_switch_save_state_trampoline
.hidden infinifusion_switch_save_state_trampoline
.type infinifusion_switch_save_state_trampoline,%function
infinifusion_switch_save_state_trampoline:

    .inst 0xd10143ff
    .inst 0xa9017bfd
    .inst 0x910043fd
    .inst 0xf90013f7
    adrp x16, infinifusion_switch_save_state_resume
    ldr x16, [x16, #:lo12:infinifusion_switch_save_state_resume]
    br x16
.size infinifusion_switch_save_state_trampoline, . - infinifusion_switch_save_state_trampoline

.section .text.unite_trampoline,"ax",%progbits
.balign 4
.global infinifusion_switch_unite_trampoline
.hidden infinifusion_switch_unite_trampoline
.type infinifusion_switch_unite_trampoline,%function
infinifusion_switch_unite_trampoline:

    .inst 0xa9bd7bfd
    .inst 0xf9000bf5
    .inst 0x910003fd
    .inst 0xa9024ff4
    adrp x16, infinifusion_switch_unite_resume
    ldr x16, [x16, #:lo12:infinifusion_switch_unite_resume]
    br x16
.size infinifusion_switch_unite_trampoline, . - infinifusion_switch_unite_trampoline

.section .text.hit_check_trampoline,"ax",%progbits
.balign 4
.global infinifusion_switch_hit_check_trampoline
.hidden infinifusion_switch_hit_check_trampoline
.type infinifusion_switch_hit_check_trampoline,%function
infinifusion_switch_hit_check_trampoline:

    .inst 0x6db63bef
    .inst 0x6d0133ed
    .inst 0x6d022beb
    .inst 0x6d0323e9
    adrp x16, infinifusion_switch_hit_check_resume
    ldr x16, [x16, #:lo12:infinifusion_switch_hit_check_resume]
    br x16
.size infinifusion_switch_hit_check_trampoline, . - infinifusion_switch_hit_check_trampoline

.section .text.hit_hp_trampoline,"ax",%progbits
.balign 4
.global infinifusion_switch_hit_hp_trampoline
.hidden infinifusion_switch_hit_hp_trampoline
.type infinifusion_switch_hit_hp_trampoline,%function
infinifusion_switch_hit_hp_trampoline:

    .inst 0xfc160fee
    .inst 0x6d0133ed
    .inst 0x6d022beb
    .inst 0x6d0323e9
    adrp x16, infinifusion_switch_hit_hp_resume
    ldr x16, [x16, #:lo12:infinifusion_switch_hit_hp_resume]
    br x16
.size infinifusion_switch_hit_hp_trampoline, . - infinifusion_switch_hit_hp_trampoline

.section .text.hit_mp_trampoline,"ax",%progbits
.balign 4
.global infinifusion_switch_hit_mp_trampoline
.hidden infinifusion_switch_hit_mp_trampoline
.type infinifusion_switch_hit_mp_trampoline,%function
infinifusion_switch_hit_mp_trampoline:

    .inst 0xfc190fea
    .inst 0x6d00a3e9
    .inst 0xf90017fc
    .inst 0xa901fbfd
    adrp x16, infinifusion_switch_hit_mp_resume
    ldr x16, [x16, #:lo12:infinifusion_switch_hit_mp_resume]
    br x16
.size infinifusion_switch_hit_mp_trampoline, . - infinifusion_switch_hit_mp_trampoline

.section .text.passive_number_code,"ax",%progbits
.balign 32
.global infinifusion_switch_passive_number_code
.hidden infinifusion_switch_passive_number_code
.type infinifusion_switch_passive_number_code,%function
infinifusion_switch_passive_number_code:
    .space 265 * 32
.global infinifusion_switch_passive_number_code_end
.hidden infinifusion_switch_passive_number_code_end
infinifusion_switch_passive_number_code_end:
.size infinifusion_switch_passive_number_code, . - infinifusion_switch_passive_number_code

.section .note.GNU-stack,"",%progbits
