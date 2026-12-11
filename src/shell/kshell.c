#include "include/kshell.h"
#include "../libc/include/string.h"
#include "../libc/include/stdio.h"
#include "../include/io.h"
#include "../include/gdt.h"

void	execute_command(void)
{
	uint8_t i = 0;
	if (!buff[i])
		return;
	while (buff[i] == ' ')
		i++;
	if (memcmp(buff + i, "reboot", strlen(buff + i)) == 0)
		reboot();
	else if (memcmp(buff + i, "stackinfo", strlen(buff + i)) == 0)
		stack_info();
	else if (memcmp(buff + i, "dumpstack", strlen(buff + i)) == 0)
		dump_stack();
	else if (memcmp(buff + i, "halt", strlen(buff + i)) == 0)
		halt();
	else if (memcmp(buff + i, "clear", strlen(buff + i)) == 0)
		clear();
	else if (memcmp("gdtinfo", buff + i, strlen("gdtinfo")) == 0)
	{
		i += strlen("gdtinfo");
		while (buff[i] == ' ')
			i++;
		if (memcmp(buff + i, "-a", 2) == 0)
			gdt_info('a');
		else if (memcmp(buff + i, "-A", 2) == 0)
			gdt_info('A');
		else if (memcmp(buff + i, "-f", 2) == 0)
			gdt_info('f');
		else if (memcmp(buff + i, "-h", 2) == 0)
		 	gdt_info('h');
		else if (memcmp(buff + i, "\0", 1) == 0)
		 	gdt_info('\0');
	}
	else if (memcmp(buff + i,"rsinfo", strlen(buff + i)) == 0)
	{
		register_segment();
	}
	else if (memcmp(buff + i, "help", strlen(buff + i)) == 0)
		help();
	else if (memcmp(buff + i, "", 1) == 0)
	;
	else
		printf(RED"Error"ENDCOLOR": "LIGHT_BROWN"%s"ENDCOLOR" is not a command\n", buff + i);
	clear_buff_Shell();
}

void	help(void)
{
	printf("List of utils functions.\n");
	printf("reboot      - reboot kernel to GRUB\n");
	printf("stackinfo   - display information about stack capacities and use.\n");
	printf("dumpstack   - dump stack all 8 bytes address and contents.\n");
	printf("halt        - stop CPU cycle.\n");
	printf("clear       - clear screen\n");
	printf("gdtinfo     - display information about GDT capacities, entries and contents.\n");
	printf("rsinfo      - display information about register segment.\n");
	printf("help        - display command.\n");
}
