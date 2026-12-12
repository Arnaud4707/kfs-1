#include "../include/terminal.h"
#include "../include/color.h"
#include "../include/keyboard.h"
#include "../libc/include/stdio.h"
#include "../include/gdt.h"
#include "../shell/include/kshell.h"
#include "../include/vga.h"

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
		printf(BLUE"Shell %u: "ENDCOLOR, fs.current_screen);
		size_t col = vga_window[fs.current_screen].terminal_column;
		size_t row = vga_window[fs.current_screen].terminal_row;
		limit_shell = &(vga_window[fs.current_screen].terminal_buffer[row * VGA_WIDTH + col]);
		while (1)
		{
			ps2_wait_read();
			data = ps2_read_data();
			if (KEY_PRESS(data, KEY_ENTER_PRESSED))
			{
				terminal_putchar('\n');
				buff[buffPointer] = '\0';
				execute_command();
				break;
			}
			else
				keyboard(data);
			if (vga_window[fs.current_screen].terminal_row == 0 && vga_window[fs.current_screen].terminal_column == 0)
				break;
		}
	}
}
