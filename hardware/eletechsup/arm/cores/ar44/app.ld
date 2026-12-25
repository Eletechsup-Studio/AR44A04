ENTRY(Reset_Handler)
MEMORY {
 FLASH (rx) : ORIGIN = 0x08001000, LENGTH = 0x4c00
 RAM (rwx) : ORIGIN = 0x200000c0, LENGTH = 0xb38
}
_stack = ORIGIN(RAM) + LENGTH(RAM);
SECTIONS {
 .text : {
 KEEP(*(.vectors))
 *(.text*) *(.rodata*)
 . = ALIGN(4);
 _ctors = .;
 KEEP(*(SORT(.init_array.*))) KEEP(*(.init_array))
 _ectors = .;
 } >FLASH
 .ARM.exidx : { *(.ARM.exidx*) } >FLASH
 .data : { _data = .; *(.data*) . = ALIGN(4); _edata = .; } >RAM AT>FLASH
 _sidata = LOADADDR(.data);
 .bss (NOLOAD) : { _bss = .; *(.bss*) *(COMMON) . = ALIGN(4); _ebss = .; } >RAM
 ASSERT(_ebss + 512 <= _stack, "Less than 512 bytes for stack")
}
