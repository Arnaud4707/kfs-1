#include "../include/terminal.h"

void	change_screen(uint8_t* sc)
{
	uint16_t buff[SCREEN_WIDTH * SCREEN_HEIGHT];
	size_t	term_c;
	size_t	term_x;
	size_t	term_y;
	size_t	bar;
	size_t	retro_bar;
	for (uint8_t y = 0; y < SCREEN_HEIGHT; y++){
		term_c = vga_window[0].terminal_color;
		term_x = vga_window[0].terminal_column;
		term_y = vga_window[0].terminal_row;
		bar = vga_window[0].vertical_bar;
		retro_bar = vga_window[0].retro_vertical_bar;
		vga_window[0].terminal_color = vga_window[*sc].terminal_color;
		vga_window[0].terminal_column = vga_window[*sc].terminal_column;
		vga_window[0].terminal_row = vga_window[*sc].terminal_row;
		vga_window[0].vertical_bar = vga_window[*sc].vertical_bar;
		vga_window[0].retro_vertical_bar = vga_window[*sc].retro_vertical_bar;
		vga_window[*sc].terminal_color = term_c;
		vga_window[*sc].terminal_column = term_x;
		vga_window[*sc].terminal_row = term_y;
		vga_window[*sc].vertical_bar = bar;
		vga_window[*sc].retro_vertical_bar = retro_bar;

		for (uint8_t x = 0; x < SCREEN_WIDTH; x++){
			uint16_t index = y * SCREEN_WIDTH + x;
			buff[index] = vga_window[0].terminal_buffer[index];
			vga_window[0].terminal_buffer[index] = vga_window[*sc].terminal_buffer[index];
			vga_window[*sc].terminal_buffer[index] = buff[index];
		}
	}
	*sc = 0;
	cursor_location(vga_window[0].terminal_column, vga_window[0].terminal_row);
}