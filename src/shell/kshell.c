#include "include/kshell.h"
#include "../libc/include/string.h"
#include "../libc/include/stdio.h"
#include "../include/io.h"
#include "../include/gdt.h"

void	execute_command(void)
{
	uint8_t i = 0;
	while (buff[i] == ' ')
		i++;
	if (memcmp(buff + i, "reboot", strlen("reboot")) == 0)
	{
		reboot();
	}
	else if (memcmp(buff + i, "printstack", strlen("printstack")) == 0)
	{
		print_stack_info();
		clear_buff_Shell();
	}
	else if (memcmp(buff + i, "dumpstack", strlen("dumpstack")) == 0)
	{
		dump_stack();
		clear_buff_Shell();
	}
	else if (memcmp(buff + i, "halt", strlen("halt")) == 0)
	{
		halt();
		clear_buff_Shell();
	}
	else if (memcmp(buff + i, "clear", strlen("clear")) == 0)
	{
		clear();
		clear_buff_Shell();
	}
	else if (memcmp(buff+i, "", 1) == 0)
	{
		clear_buff_Shell();
		return;
	}
	else {
		printf(RED"Error"ENDCOLOR": "LIGHT_BROWN"%s"ENDCOLOR" is not a command\n", buff + i);
	}
	clear_buff_Shell();
}