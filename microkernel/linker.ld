ENTRY(main)

SECTIONS {
  . = 0x00100000;

  /* Multiboot header */
  .multiboot :
  {
    KEEP(*(.multiboot))
  }

  /* Code section: Read + Execute */
  .text :
  {
    *(.text)
  }

  /* Read-only data */
  .rodata :
  {
    *(.rodata)
  }

  /* Data section: Read + Write */
  .data :
  {
    *(.data)
  }

  /* BSS section: Read + Write */
  .bss :
  {
    *(.bss)
    *(COMMON)
  }
}

