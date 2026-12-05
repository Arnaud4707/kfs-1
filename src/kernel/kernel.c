#include "../include/terminal.h"
#include "../include/color.h"
#include "../include/keyboard.h"
#include "../libc/include/stdio.h"
#include "../include/gdt.h"
#include <stdint.h>

/* Check if the compiler thinks you are targeting the wrong operating system. */
#if defined(__linux__)
	#error "You are not using a cross-compiler, you will most certainly run into trouble"
#endif

/* This tutorial will only work for the 32-bit ix86 targets. */
#if !defined(__i386__)
	#error "This tutorial needs to be compiled with a ix86-elf compiler"
#endif

void kernel_main(void) 
{
	/* Initialize GDT */
	gdt_init();
	// /* Initialize terminal interface */
	terminal_initialize();
	enable_cursor(13 , 15);
	uint8_t data = 0;

	while (1)
	{
		ps2_wait_read();
		data = ps2_read_data();
		// print_hex(data);
		keyboard(data);
	};
}
