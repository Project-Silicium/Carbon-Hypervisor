ENTRY (_start)

SECTIONS
{
    . = 0x0;

    .text : {
        *(.text*)
    }

    .rodata : {
        *(.rodata*)
    }

    .data : {
        *(.data*)
    }

    . = ALIGN(16);
    .stack : {
        __stack_bottom = .;
        . += 0x4000;
        __stack_top = .;
        . += 7 * 0x2000; // Should have a specific core count passed through.
        __stack_end = .;
    }

    .bss : {
        *(.bss*)
        *(COMMON)
    }
    .image_end : { BYTE(0) }
}
