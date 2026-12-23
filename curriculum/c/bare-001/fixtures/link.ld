/* The linker script says WHERE each part of the program goes in memory. */

ENTRY(_start)

SECTIONS
{
    /* TODO 3: the machine starts running at address 0x80000000, where RAM begins.
       Set the location counter to that address: . = 0x80000000; */

    .text   : { *(.text*) }
    .rodata : { *(.rodata*) }
    .data   : { *(.data*) }
    .bss    : { *(.bss*) *(COMMON) }
}
