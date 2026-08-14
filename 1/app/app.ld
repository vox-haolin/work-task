
MEMORY
{
    FLASH(rx) : ORIGIN = 0x08008000,LENGTH = 32K
    RAM (rwx) : ORIGIN = 0x02008000,LENGTH = 20K
}

_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    .isr_vector : { KEEP(*(.isr_vector)) } > FLASH
    .text : {*(.text*)} > FLASH
    .rodata : {*(.rodata*)} > FLASH
    .data : {*(.data*)} > RAM AT > FLASH
    .bss : {*(.bss*)} > RAM

}
