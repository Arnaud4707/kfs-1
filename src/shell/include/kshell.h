#ifndef KSHELL_H
#define KSHELL_H

#include "../../include/color.h"
#include "../../libc/include/stdio.h"

#define BUFFER_SIZE 21
extern	char buff[BUFFER_SIZE];
extern	volatile	uint8_t buffPointer;
extern	uint16_t*	limit_shell;
void	execute_command(void);
void    clear(void);
void	help(void);

static inline char	add_buff_Shell(const char c)
{
	if (buffPointer < BUFFER_SIZE - 1)
	{
		buff[buffPointer] = c;
		buffPointer++;
	}
	return c;
};

static inline void	rm_buff_Shell(void)
{
	if (buffPointer > 0)
	{
		buff[buffPointer] = 0;
		buffPointer--;
	}
};

static inline void	clear_buff_Shell(void)
{
	for (uint8_t i = 0; i < BUFFER_SIZE; i++)
		buff[i] = 0;
	buffPointer = 0;
};

#endif
