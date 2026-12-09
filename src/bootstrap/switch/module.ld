/* ELF/MOD0 section layout reference: Skyline Project, application.ld/crt0.s.
 * Retained MIT notice for that structural reference; no Skyline executable
 * framework or runtime is linked. This compact diagnostic layout is scoped to
 * three NSO load segments plus the dynamic table, without application CRT/TLS.
 *
 * MIT License
 * Copyright (c) 2020 The Skyline Project
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
OUTPUT_FORMAT(elf64-littleaarch64)
OUTPUT_ARCH(aarch64)
ENTRY(__module_start)
PHDRS {
    text PT_LOAD FLAGS(5);
    rodata PT_LOAD FLAGS(4);
    data PT_LOAD FLAGS(6);
    dynamic PT_DYNAMIC FLAGS(6);
    tls PT_TLS FLAGS(4);
}
SECTIONS {
    . = 0;
    .text : { KEEP(*(.text.module_start)) *(.text .text.*) } :text
    .plt : { *(.plt .plt.*) } :text

    . = ALIGN(0x1000);
    .module_name : { KEEP(*(.rodata.module_name)) } :rodata
    .rodata ALIGN(8) : { KEEP(*(.rodata.mod0)) *(.rodata .rodata.*) } :rodata
    .gcc_except_table : { *(.gcc_except_table .gcc_except_table.*) } :rodata
    .eh_frame ALIGN(8) : {
        HIDDEN(__module_eh_frame = .);
        KEEP(*(.eh_frame)) *(.eh_frame.*)
        LONG(0)
    } :rodata
    .hash : { *(.hash) } :rodata
    .dynsym : { *(.dynsym) } :rodata
    .dynstr : { *(.dynstr) } :rodata
    .rela.dyn : { *(.rela.dyn) } :rodata
    .rela.plt : { *(.rela.plt) } :rodata
    .note.gnu.build-id : { *(.note.gnu.build-id) } :rodata

    . = ALIGN(0x1000);
    .data : { *(.data .data.*) } :data
    .module_ctors ALIGN(8) : {
        HIDDEN(__module_init_array_start = .);
        KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*))) KEEP(*(.init_array))
        HIDDEN(__module_init_array_end = .);
    } :data
    .module_dtors ALIGN(8) : { KEEP(*(.fini_array .fini_array.*)) } :data
    .data.rel.ro : { *(.data.rel.ro .data.rel.ro.*) } :data
    .got : { *(.got .got.*) } :data
    .dynamic : { HIDDEN(__module_dynamic = .); *(.dynamic) } :data :dynamic
    /* Advance the global counter even when .tdata has no input. Otherwise
       ld can place .tbss before the aligned, empty .tdata in probe-free builds. */
    . = ALIGN(4096);
    .tdata : {
        HIDDEN(__module_tdata_start = .);
        *(.tdata .tdata.*)
        HIDDEN(__module_tdata_end = .);
    } :data :tls
    .tbss : {
        *(.tbss .tbss.*)
        HIDDEN(__module_tbss_end = .);
    } :data :tls
    ASSERT((__module_tdata_start & 4095) == 0 &&
        __module_tdata_end >= __module_tdata_start &&
        __module_tbss_end >= __module_tdata_end &&
        __module_tbss_end - __module_tdata_start <= 4096,
        "Invalid module-owned TLS image extent")
    ASSERT(MAX(ALIGNOF(.tdata), ALIGNOF(.tbss)) <= 16, "Unsupported local-exec TLS TCB bias")
    .bss ALIGN(8) (NOLOAD) : {
        HIDDEN(__module_bss_start = .);
        *(.bss .bss.*) *(COMMON)
        . = ALIGN(8);
        HIDDEN(__module_bss_end = .);
        HIDDEN(__end__ = .);
    } :data
    /DISCARD/ : { *(.comment) *(.note.GNU-stack) }
}
