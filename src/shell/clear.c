#include "../include/terminal.h"
#include "../include/vga.h"

void    clear(void)
{
    for (size_t y = 0; y < VGA_HEIGHT; y++) {
		for (size_t x = 0; x < VGA_WIDTH; x++) {
			const size_t index = y * VGA_WIDTH + x;
			vga_window[fs.screen].terminal_buffer[index] = vga_entry(' ', vga_window[fs.screen].terminal_color);
		}
	}
    vga_window[fs.screen].terminal_column =0;
    vga_window[fs.screen].terminal_row= 0;
}