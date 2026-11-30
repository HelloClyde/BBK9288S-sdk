ENTRY(DL_AppMain)
SECTIONS {
  __dp = 0;
  . = 0x02700000;
  .startup : { KEEP(*(.startup)) }
  ASSERT(SIZEOF(.startup) <= 0x1800, "startup overlaps application")
  .text 0x02701800 : { *(.text) *(.text.*) }
  .rodata : { *(.rodata) *(.rodata.*) *(.srodata*) }
  .data : { *(.data) *(.data.*) *(.sdata*) }
  .bss : { __bss_start__ = .; *(.bss) *(.bss.*) *(.sbss*) *(COMMON) __bss_end__ = .; }
  . = ALIGN(4);
  .payload_tail : { LONG(0xffffffff) }
  __payload_end__ = .;
  ASSERT(__payload_end__ <= 0x02800000, "application exceeds loader limit")
  /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) *(.llvm_addrsig) }
}
