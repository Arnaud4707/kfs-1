#include "../include/vga.h"
#include "../include/terminal.h"
#include "../include/color.h"
#include "../include/io.h"
#include "../shell/include/kshell.h"
#include "../libc/include/string.h"

uint16_t screen1[VGA_WIDTH * VGA_HEIGHT * 4];
uint16_t screen2[VGA_WIDTH * VGA_HEIGHT * 4];
uint16_t screen3[VGA_WIDTH * VGA_HEIGHT * 4];
uint16_t screen4[VGA_WIDTH * VGA_HEIGHT * 4];

screen_t vga_window[NB_SCREEN] = {
	{0,0, 0, 0, screen1, (uint16_t*)CURSOR, 0, 0},
	{0,0, 0, 0, screen2, (uint16_t*)CURSOR, 0, 0},
	{0,0, 0, 0, screen3, (uint16_t*)CURSOR, 0, 0},
	{0,0, 0, 0, screen4, (uint16_t*)CURSOR, 0, 0}
};

focus fs = {0, 0, (uint16_t *)VGA_MEMORY};

void	load_screen(void)
{
	for (size_t y = 0; y < VGA_HEIGHT; y++) {
		for (size_t x = 0; x < VGA_WIDTH; x++) {
			const size_t index = y * VGA_WIDTH + x;
			const size_t index_tb = (y + vga_window[fs.current_screen].vertical_bar - vga_window[fs.current_screen].retro_vertical_bar) * VGA_WIDTH + x;
			fs.vga_buff_memory[index] = vga_window[fs.current_screen].terminal_buffer[index_tb];
		}
	}
}

void terminal_initialize(void)
{
	for (uint8_t i = 0; i < NB_SCREEN; i++){
		vga_window[i].terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);

		for (size_t y = 0; y < SCREEN_HEIGHT; y++) {
			for (size_t x = 0; x < SCREEN_WIDTH; x++) {
				const size_t index = y * SCREEN_WIDTH + x;
				vga_window[i].terminal_buffer[index] = vga_entry(' ', vga_window[i].terminal_color);
			}
		}
	}
	load_screen();
}

void terminal_setcolor(uint8_t color, enum vga_screen sc) 
{
	vga_window[sc].terminal_color = color;
}

void terminal_putentryat(char c, uint8_t color, size_t x, size_t y) 
{
	const size_t index = y  * VGA_WIDTH + x;
	const size_t index_tb = (y + vga_window[fs.current_screen].vertical_bar) * VGA_WIDTH + x;
	fs.vga_buff_memory[index] = vga_entry(c, color);
	vga_window[fs.current_screen].terminal_buffer[index_tb] = vga_entry(c, color);
}

void terminal_Scrolling()
{
	limit_shell -= VGA_WIDTH;
	vga_window[fs.current_screen].terminal_row = VGA_HEIGHT - 1;
	vga_window[fs.current_screen].terminal_column = 0;
	if (++vga_window[fs.current_screen].vertical_bar < (SCREEN_HEIGHT - VGA_HEIGHT))
	{
		load_screen();
		return;
	}
	vga_window[fs.current_screen].vertical_bar = SCREEN_HEIGHT - VGA_HEIGHT - 1;
	for (size_t y = 0; (y + 1) < SCREEN_HEIGHT; y++){
		for (size_t x = 0; x < SCREEN_WIDTH; x++){
			const size_t index = y * SCREEN_WIDTH + x;
			const size_t index_bis = (y + 1) * SCREEN_WIDTH + x;
			vga_window[fs.current_screen].terminal_buffer[index] = vga_window[fs.current_screen].terminal_buffer[index_bis];
		}
	}
	for (size_t x = 0; x < SCREEN_WIDTH; x++){
		const size_t index = (SCREEN_HEIGHT - 1) * SCREEN_WIDTH + x;
		vga_window[fs.current_screen].terminal_buffer[index] = vga_entry(' ', vga_window[fs.current_screen].terminal_color);
	}
	load_screen();
}

void enable_cursor(uint8_t cursor_start, uint8_t cursor_end)
{
	outb(0x3D4, 0x0A);
	outb(0x3D5, (inb(0x3D5) & 0xC0) | cursor_start);

	outb(0x3D4, 0x0B);
	outb(0x3D5, (inb(0x3D5) & 0xE0) | cursor_end);
}

void cursor_location(size_t x, size_t y)
{
	uint16_t pos = y * VGA_WIDTH + x;
	outb(0x3D4, 0x0E);
	outb(0x3D5, (inb(0x3D5) & 0x00) | (uint8_t)((pos >> 8) & 0xFF));

	outb(0x3D4, 0x0F);
	outb(0x3D5, (inb(0x3D5) & 0x00) | (uint8_t)(pos & 0xFF));
}

void disable_cursor()
{
	outb(0x3D4, 0x0A);
	outb(0x3D5, 0x20);
}

void terminal_putchar(char c) 
{
	if (vga_window[fs.current_screen].retro_vertical_bar > 0)
	{
		vga_window[fs.current_screen].retro_vertical_bar = 0;
		load_screen();
	}
	if (color_terminal(&(vga_window[fs.current_screen].terminal_color), c) == true)
		return;
	if (c != 0x0A)
		terminal_putentryat(c, vga_window[fs.current_screen].terminal_color, vga_window[fs.current_screen].terminal_column, vga_window[fs.current_screen].terminal_row);
	else
	{
		vga_window[fs.current_screen].terminal_column = 0;
		if (++(vga_window[fs.current_screen].terminal_row) == VGA_HEIGHT)
			terminal_Scrolling();
		cursor_location(vga_window[fs.current_screen].terminal_column, vga_window[fs.current_screen].terminal_row);
		return;
	}
	if (++(vga_window[fs.current_screen].terminal_column) == VGA_WIDTH) {
		vga_window[fs.current_screen].terminal_column = 0;
		if (++(vga_window[fs.current_screen].terminal_row) == VGA_HEIGHT)
			terminal_Scrolling();
	}
	cursor_location(vga_window[fs.current_screen].terminal_column, vga_window[fs.current_screen].terminal_row);
}

void terminal_write(const char* data, size_t size)
{
	for (size_t i = 0; i < size; i++)
		terminal_putchar(data[i]);
}

void terminal_writestring(const char* data) 
{
	terminal_write(data, strlen(data));
}