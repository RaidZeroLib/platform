ENTRY(boot)
SECTIONS {
    . = 0x03c00000;
    .text : { *(.text.boot) *(.text*) *(.rodata*) *(.data*) }
    .bss (NOLOAD) : { *(.bss*) }
}
