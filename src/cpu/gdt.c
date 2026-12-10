#include "../include/gdt.h"
#include "../libc/include/stdio.h"
#include <stdint.h>

uint64_t	gdt[GDT_ENTRIES] __attribute__((section(".gdt"), aligned(8)));
extern uint32_t stack_bottom;
extern uint32_t stack_top;

static uint64_t	create_descriptor(uint32_t base, uint32_t limit, uint16_t flag)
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

static uint32_t	get_esp(void)
{
	uint32_t esp;

	__asm__ volatile("movl %%esp, %0" : "=r"(esp));
	return esp;
}

static uint16_t	get_CS(void)
{
	uint16_t cs;

	__asm__ volatile("movw %%cs, %0" : "=r"(cs));
	return cs;
}

static uint16_t	get_DS(void)
{
	uint16_t ds;

	__asm__ volatile("movw %%ds, %0" : "=r"(ds));
	return ds;
}

static uint16_t	get_ES(void)
{
	uint16_t es;

	__asm__ volatile("movw %%es, %0" : "=r"(es));
	return es;
}

static uint16_t	get_FS(void)
{
	uint16_t fs;

	__asm__ volatile("movw %%fs, %0" : "=r"(fs));
	return fs;
}


static uint16_t	get_GS(void)
{
	uint16_t gs;

	__asm__ volatile("movw %%gs, %0" : "=r"(gs));
	return gs;
}


static uint16_t	get_SS(void)
{
	uint16_t ss;

	__asm__ volatile("movw %%ss, %0" : "=r"(ss));
	return ss;
}

static gdtr	get_GDT(void)
{
	gdtr result;

	__asm__ volatile("sgdt %0" : "=m"(result));
	return result;
}

void	stack_info(void)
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

	for (uint8_t i = 0; top - (i * 4) > bottom; i++)
	{
		if (top - (i * 4) <= bottom)
			break;
		uint32_t addr = (uint32_t )(top - (i * 4));
		uint8_t* val = (uint8_t *)addr;
		printf("%d| addr: 0x%x | value: %x %x %x %x  ASCII: %c%c%c%c\n",
			i, addr, val[0], val[1], val[2], val[3],
			(val[0] >= 32 && val[0] <= 126) ? val[0] : '.' ,
			(val[1] >= 32 && val[1] <= 126) ? val[1] : '.' ,
			(val[2] >= 32 && val[2] <= 126) ? val[2] : '.' ,
			(val[3] >= 32 && val[3] <= 126) ? val[3] : '.' );
	}

	printf("==================================\n");
}

void	gdt_info(const char c)
{
	gdtr gdtr = get_GDT();
	uint64_t* addr = (uint64_t *)gdtr.base;
	uint8_t access = 0;
	uint8_t flags = 0;
	uint32_t limit = 0;

	if (c != 'h' || c == '\0')
	{
		printf("\n========== KERNEL GDT ==========\n");
		printf("\n GDT :\n");
	
		printf("    GDT base addres: 0x%x\n", gdtr.base);
		printf("    GDT limite: 0x%x \n", gdtr.limit);
		printf("    GDT size: %u bytes \n", (gdtr.limit + 1) / 8);

		printf("\n GDT DESCRIPTOR :\n");
	}
	else {
		printf("Usage: gdtinfo [OPTION]\n");
		printf("List informations about options beaviors.\n\n");
		printf("This options list is about descriptors content and purpose.\n");
		printf(" -a			List informations about Access byte\n");
		printf(" -f			List informations about Flags\n");
		printf(" -A			List all informations\n");
		printf(" -h			List of options\n");
		return;
	}

	if (c == '\0')
	{
		for (uint32_t i = 0; i <= gdtr.limit / 8; i++)
		{
			access = (addr[i] >> 40) & (0xFF);
			limit = (addr[i] & 0xFFFF) | (((addr[i] >> 48) & 0xF) << 16) ; 
			flags = (addr[i] >> 52) & (0xF);
			printf("   GDT[%u] Content\n", i);
			printf(" - Access: 0x%x \n", access);
			printf(" - Limit: 0x%x \n", limit);
			printf(" - Flags: 0x%x \n", flags);
		}
	}
	else if (c == 'a')
	{
		for (uint32_t i = 0; i <= gdtr.limit / 8; i++)
		{
			access = (addr[i] >> 40) & (0xFF);
			printf("   GDT[%u] Access Byte\n", i);
			printf(" P    - Segment present: 0x%x \n", (access >> 7) & 0x1);
			printf(" DPL  - Descriptor privilege level: 0x%x \n", (access >> 5) & 0x3);
			printf(" S    - Descriptor type: 0x%x \n", (access >> 4) & 0x1);
			printf(" TYPE - Segment type: 0x%x \n", (access >> 4) & 0xF);
		}
	}
	else if (c == 'A')
	{
		for (uint32_t i = 0; i <= gdtr.limit / 8; i++)
		{
			access = (addr[i] >> 40) & (0xFF);
			limit = (addr[i] & 0xFFFF) | (((addr[i] >> 48) & 0xF) << 16) ; 
			flags = (addr[i] >> 52) & (0xF);
			printf("   GDT[%u] Content\n", i);
			printf(" - Access: 0x%x \n", access);
			printf(" - Limit: 0x%x \n", limit);
			printf(" - Flags: 0x%x \n", flags);
			printf("\n Access Byte\n");
			printf(" P    - Segment present: 0x%x \n", i, (access >> 7) & 0x1);
			printf(" DPL  - Descriptor privilege level: 0x%x \n", i, (access >> 5) & 0x3);
			printf(" S    - Descriptor type: 0x%x \n", i, (access >> 4) & 0x1);
			printf(" TYPE - Segment type: 0x%x \n", i, (access >> 4) & 0xF);
			printf("\n Flags\n");
			printf(" D   - Granularity: 0x%x \n", flags >> 3);
			printf(" D/B - Default operation size: 0x%x \n", (flags >> 2) & 0x1);
			printf(" L   - 64-bit code segment: 0x%x \n", (flags >> 1) & 0x1);
			printf(" AVL - Available and reserved bits: 0x%x \n", flags & 0x1);

		}
	}
	else if (c == 'f')
	{
		for (uint32_t i = 0; i <= gdtr.limit / 8; i++)
		{
			flags = (addr[i] >> 52) & (0xF);
			printf("   GDT[%u] Flags\n", i);
			printf(" D   - Granularity: 0x%x \n", flags >> 3);
			printf(" D/B - Default operation size: 0x%x \n", (flags >> 2) & 0x1);
			printf(" L   - 64-bit code segment: 0x%x \n", (flags >> 1) & 0x1);
			printf(" AVL - Available and reserved bits: 0x%x \n", flags & 0x1);
		}
	}
}

void	register_segment(void)
{
	uint16_t cs = get_CS();
	uint16_t ds = get_DS();
	uint16_t es = get_ES();
	uint16_t fs = get_FS();
	uint16_t gs = get_GS();
	uint16_t ss = get_SS();

	printf("========= Kernel SEGMENT REGISTER ======= \n");

	printf(" CS: addr 0x%x Index: %u TI: %u RPL: %u \n", cs, (cs & 0xFFF8) >> 3, cs & 0x4, cs & 0x3);
	printf(" CS: addr 0x%x Index: %u TI: %u RPL: %u \n", ds, (ds & 0xFFF8) >> 3, ds & 0x4, ds & 0x3);
	printf(" CS: addr 0x%x Index: %u TI: %u RPL: %u \n", es, (es & 0xFFF8) >> 3, es & 0x4, es & 0x3);
	printf(" CS: addr 0x%x Index: %u TI: %u RPL: %u \n", fs, (fs & 0xFFF8) >> 3, fs & 0x4, fs & 0x3);
	printf(" CS: addr 0x%x Index: %u TI: %u RPL: %u \n", gs, (gs & 0xFFF8) >> 3, gs & 0x4, gs & 0x3);
	printf(" CS: addr 0x%x Index: %u TI: %u RPL: %u \n", ss, (ss & 0xFFF8) >> 3, ss & 0x4, ss & 0x3);
}