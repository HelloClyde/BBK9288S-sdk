OUTPUT_FORMAT("elf32-c33", "elf32-c33", "elf32-c33")

OUTPUT_ARCH(c33)

SEARCH_DIR(.);

SECTIONS
{
	__dp = 0x00000000;

	. = 0x2700000;

	.startup :
	{
		Down_Ctr0.o(.text)
	}

	.iram 0x800 : AT(0x2700100)
	{
	}

	.ivar 0x3FC0 :
	{
		__START_var = .;
		IGlobalVar.o(.bss);
		__END_var = .;
	}

	.text 0x2701800 : AT(0x2701800)
	{
		*(.text)
	}

	.rodata :
	{
		*(.rodata)
	}

	.data :
	{
		*(.data)
	}

	.bss :
	{
		*(.bss)
	}
}
