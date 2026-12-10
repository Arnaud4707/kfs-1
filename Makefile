NAME= kfs-1
KERNEL= iso/boot/$(NAME)
ISO= $(NAME).iso

HEADER_LIB= libc/include
HEADER_SHELL= shell/include

DIR_SRC= src/
DIR_OBJ= obj/

CODE_KERNEL= kernel/kernel.c
CODE_TERMINAL= drivers/terminal.c drivers/color.c drivers/keyboard.c drivers/screen.c
CODE_GDT_C= cpu/gdt.c
CODE_GDT_S= cpu/load_gdt.s
CODE_BOOT= boot/boot.s
CODE_LIBC= libc/stdio/printf.c libc/stdio/puts.c libc/string/strlen.c libc/string/memcmp.c \
			libc/string/memset.c
CODE_SHELL= shell/kshell.c shell/clear.c

SRCK= $(addprefix $(DIR_SRC),$(CODE_KERNEL))
SRCT= $(addprefix $(DIR_SRC),$(CODE_TERMINAL))
SRCSHELL= $(addprefix $(DIR_SRC),$(CODE_SHELL))
SRCB= $(addprefix $(DIR_SRC),$(CODE_BOOT))
SRCGDTC= $(addprefix $(DIR_SRC), $(CODE_GDT_C))
SRCGDTS= $(addprefix $(DIR_SRC), $(CODE_GDT_S))

SRCLIBC= $(addprefix $(DIR_SRC),$(CODE_LIBC))

OBJ= $(patsubst $(DIR_SRC)%.c,$(DIR_OBJ)%.o,$(SRCK))
OBJ+= $(patsubst $(DIR_SRC)%.c,$(DIR_OBJ)%.o,$(SRCT))
OBJ+= $(patsubst $(DIR_SRC)%.c,$(DIR_OBJ)%.o,$(SRCSHELL))
OBJ+= $(patsubst $(DIR_SRC)%.c,$(DIR_OBJ)%.o,$(SRCLIBC))
OBJ+= $(patsubst $(DIR_SRC)%.c,$(DIR_OBJ)%.o,$(SRCGDTC))
OBJ+= $(patsubst $(DIR_SRC)%.s,$(DIR_OBJ)%.o,$(SRCGDTS))
OBJ+= $(patsubst $(DIR_SRC)%.s,$(DIR_OBJ)%.o,$(SRCB))

LDSCRIPT= linker.ld

AS= i686-elf-as
ASFLAGS= --32

CC= i686-elf-gcc
CFLAGS= -Wall -Wextra -Werror -I include -m32 -march=i386 -mtune=i386 -O2
CFLAGS+= -fno-builtin -ffreestanding -fno-exceptions
CFLAGS+= -fno-stack-protector -nostdlib -nodefaultlibs -fno-pie -fno-pic
CFLAGS+= -ffunction-sections -fdata-sections

LD= i686-elf-ld
LDFLAGS= -m elf_i386 --no-pie --gc-sections -T $(LDSCRIPT) --build-id=none -nostdlib

$(DIR_OBJ)boot/%.o: $(DIR_SRC)boot/%.s
	mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -c $< -o $@

$(DIR_OBJ)cpu/%.o: $(DIR_SRC)cpu/%.s
	mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -c $< -o $@

$(DIR_OBJ)cpu/%.o: $(DIR_SRC)cpu/%.c 
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(DIR_OBJ)kernel/%.o: $(DIR_SRC)kernel/%.c 
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(DIR_OBJ)drivers/%.o: $(DIR_SRC)drivers/%.c 
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(DIR_OBJ)libc/stdio/%.o: $(DIR_SRC)libc/stdio/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I $(HEADER_LIB) -c $< -o $@

$(DIR_OBJ)libc/string/%.o: $(DIR_SRC)libc/string/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I $(HEADER_LIB) -c $< -o $@

$(DIR_OBJ)shell/%.o: $(DIR_SRC)shell/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -I $(HEADER_SHELL) -c $< -o $@

all: $(ISO)

$(KERNEL): $(OBJ) $(LDSCRIPT)
	mkdir -p $(dir $@)
	$(LD) $(LDFLAGS) -o $(KERNEL) $(OBJ)

$(ISO): $(KERNEL)
	grub-mkrescue -o $(ISO) iso

run_kernel: $(KERNEL)
	qemu-system-i386 -kernel $(KERNEL)

run_iso: $(ISO)
	qemu-system-i386 -cdrom $(ISO)

clean:
	rm -rf $(DIR_OBJ)

fclean: clean
	rm -rf $(ISO) $(KERNEL) 

re: fclean all

.PHONY: all clean fclean re run_iso run_kernel
