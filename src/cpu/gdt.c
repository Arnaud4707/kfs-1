#include "../include/gdt.h"
#include "../libc/include/stdio.h"
#include <stdint.h>

uint64_t	gdt[GDT_ENTRIES] __attribute__((section(".gdt"), aligned(8)));
extern uint32_t stack_bottom;
extern uint32_t stack_top;

uint64_t	create_descriptor(uint32_t base, uint32_t limit, uint16_t flag)
{
	uint64_t descriptor = 0;

	// Create the high 32 bit segment
	descriptor = limit & 0x000F0000; // set limit bits 19:16
	descriptor |= (flag << 8) & 0x00F0FF00; // set type, p, dpl, s, g, d/b, l and avl fields
	descriptor |= (base >> 16) & 0x000000FF; // set base bits 23:16
	descriptor |= base & 0xFF000000;         // set base bits 31:24

	// Shift by 32 to allow for low part of segment
	descriptor <<= 32;

	// Create the low 32 bit segment
	descriptor |= base << 16;         // set base bits 15:0
	descriptor |= limit & 0x0000FFFF; // set limit bits 15:0

	// printf("0x%x\n", descriptor);
	return (descriptor);
}

void	gdt_init(void)
{
	gdt[0] = create_descriptor(0, 0, 0);
	gdt[1] = create_descriptor(0, 0x000FFFFF, (GDT_CODE_PL0));
	gdt[2] = create_descriptor(0, 0x000FFFFF, (GDT_DATA_PL0));
	gdt[3] = create_descriptor(0, 0x000FFFFF, (GDT_CODE_PL3));
	gdt[4] = create_descriptor(0, 0x000FFFFF, (GDT_DATA_PL3));

	setGdt(sizeof(gdt) - 1, (uint32_t)gdt);
	reloadSegments();
}

uint32_t	get_esp(void)
{
	uint32_t esp;

	__asm__ volatile("movl %%esp, %0" : "=r"(esp));
	return esp;
}

uint32_t	get_ebp(void)
{
	uint32_t ebp;

	__asm__ volatile("movl %%ebp, %0" : "=r"(ebp));
	return ebp;
}

void	print_stack_info(void)
{
	uint32_t	esp = get_esp();
	uint32_t	bottom = (uint32_t)&stack_bottom;
	uint32_t	top = (uint32_t)&stack_top;

	printf("\n========== KERNEL STACK ==========\n");

	printf("Stack bottom : 0x%x\n", bottom);
	printf("Stack top    : 0x%x\n", top);
	printf("Current ESP  : 0x%x\n", esp);
	printf("Stack size   : %u bytes\n", top - bottom);

	if (esp >= bottom && esp <= top)
	{
		printf("Stack used   : %u bytes\n", top - esp);
		printf("Stack free   : %u bytes\n", esp - bottom);
	}
	else
	{
		printf("WARNING: ESP is outside stack bounds!\n");
	}

	printf("==================================\n");
}

void	dump_stack(void)
{
	uint32_t bottom = (uint32_t)&stack_bottom;
	uint32_t top = (uint32_t)&stack_top;

	printf("\n========== KERNEL DUMP STACK ==========\n");

	for (uint8_t i = 0; i <= 16; i++)
	{
		if (top - (i * 4) <= bottom)
			break;
		printf("%d| addr: 0x%x  | value: %d \n", i, (uint32_t)(top - (i * 4)), *(uint32_t *)(top - (i * 4)));
	}

	printf("==================================\n");

}