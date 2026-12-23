/* The linker script says WHERE each part of the program goes in memory. */

ENTRY(_start)

SECTIONS
{
    . = 0x80000000;

    .text   : { *(.text*) }
    .rodata : { *(.rodata*) }
    .data   : { *(.data*) }
    .bss    : { *(.bss*) *(COMMON) }
}
