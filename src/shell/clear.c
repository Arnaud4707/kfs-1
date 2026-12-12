#include "../include/terminal.h"
#include "../include/vga.h"

void    clear(void)
{
    for (size_t y = 0; y < SCREEN_HEIGHT; y++) {
		for (size_t x = 0; x < SCREEN_WIDTH; x++) {
			const size_t index = y * SCREEN_WIDTH + x;
			vga_window[fs.current_screen].terminal_buffer[index] = vga_entry(' ', vga_window[fs.current_screen].terminal_color);
		}
	}
    vga_window[fs.current_screen].terminal_column =0;
    vga_window[fs.current_screen].terminal_row= 0;
    vga_window[fs.current_screen].vertical_bar= 0;
	load_screen();
}