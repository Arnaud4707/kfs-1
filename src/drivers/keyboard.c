#include "../include/vga.h"
#include "../include/terminal.h"
#include "../include/keyboard.h"
#include "../include/screen.h"
#include "../shell/include/kshell.h"

volatile uint8_t STATUS_KEY = 0;
char buff[21];
volatile	uint8_t buffPointer = 0;
uint16_t*	limit_shell = NULL;


uint8_t ps2_read_status(void)
{
    return inb(PS2_STATUS); 
}

uint8_t	ps2_read_data(void)
{
	return inb(PS2_DATA);
}

void	ps2_write_data(uint8_t data)
{
	outb(PS2_DATA, data);
}

void	ps2_wait_write(void)
{
	while (inb(PS2_STATUS) & 0x02)
    	;
}

void	ps2_wait_read(void)
{
    while (!(inb(PS2_STATUS) & 0x01))
        ;
}

void    keyboard(uint8_t data)
{
    static char shift = 0;
    static bool lockshift = false;
    static bool checklockshift = false;

    if (KEY_PRESS(data, KEY_ESCAPE_RELEASED))
        reboot();
    else if (KEY_PRESS(data, KEY_LSHIFT_PRESSED))
        STATUS_KEY |= (1 << BLSHIFT);
    else if (KEY_PRESS(data, KEY_LSHIFT_RELEASED))
        STATUS_KEY &= ~(1 << BLSHIFT);
    else if (KEY_PRESS(data, KEY_RSHIFT_PRESSED))
        STATUS_KEY |= (1 << BRSHIFT);
    else if (KEY_PRESS(data, KEY_RSHIFT_RELEASED))
        STATUS_KEY &= ~(1 << BRSHIFT);
    else if (KEY_PRESS(data, KEY_CRTL_PRESSED))
        STATUS_KEY |= (1 << BCRTL);
    else if (KEY_PRESS(data, KEY_CRTL_RELEASED))
    {
        if (fs.current_screen != fs.previous_screen)
        {
            load_screen();
            fs.previous_screen = fs.current_screen;
	        cursor_location(vga_window[fs.current_screen].terminal_column, vga_window[fs.current_screen].terminal_row);
        }
        STATUS_KEY &= ~(1 << BCRTL);
    }
    else if (KEY_PRESS(data, KEY_LOCKSHIFT_PRESSED))
    {
        if (!(lockshift))
            STATUS_KEY ^= (1 << BLOCKSHIFT);
        else
            checklockshift = true;
    }
    else if (KEY_PRESS(data, KEY_LOCKSHIFT_RELEASED))
    {
        if (checklockshift)
        {
            STATUS_KEY ^= (1 << BLOCKSHIFT);
            checklockshift = false;
        }
    }
    else if (KEY_PRESS(data, KEY_ALTGR_PRESSED))
        STATUS_KEY |= (1 << BALTGR);
    else if (KEY_PRESS(data, KEY_ALTGR_RELEASED))
        STATUS_KEY &= ~(1 << BALTGR);
    else if (KEY_PRESS(data, KEY_DELATE_PRESSED) || KEY_PRESS(data, KEY_BACK_PRESSED))
    {
		size_t col = vga_window[fs.current_screen].terminal_column;
		size_t row = vga_window[fs.current_screen].terminal_row;
        uint16_t* current_addr = &(vga_window[fs.current_screen].terminal_buffer[row * VGA_WIDTH + col]);
        if (current_addr <= limit_shell)
            return;
        if (vga_window[fs.current_screen].terminal_column > 0)
        {
            if (vga_window[fs.current_screen].terminal_column >= 1)
                --(vga_window[fs.current_screen].terminal_column);
            terminal_putchar(' ');
            if (vga_window[fs.current_screen].terminal_column >= 1)
                --(vga_window[fs.current_screen].terminal_column);
            cursor_location(vga_window[fs.current_screen].terminal_column,   vga_window[fs.current_screen].terminal_row);
            rm_buff_Shell();
        }
        else if (vga_window[fs.current_screen].terminal_row > 0){
            --(vga_window[fs.current_screen].terminal_row);
            vga_window[fs.current_screen].terminal_column = VGA_WIDTH - 1;
            terminal_putchar(' ');
            --(vga_window[fs.current_screen].terminal_row);
            vga_window[fs.current_screen].terminal_column = VGA_WIDTH - 1;
            cursor_location(vga_window[fs.current_screen].terminal_column,   vga_window[fs.current_screen].terminal_row);
            rm_buff_Shell();
        }
    }
    else if (KEY_PRESS(data, KEY_TAB_PRESSED))
    {
        if ((STATUS_KEY & (1 << BCRTL)) && ((STATUS_KEY & (1 << BLSHIFT)) || (STATUS_KEY & (1 << BRSHIFT))))
        {
            fs.previous_screen = fs.current_screen;
            fs.current_screen = ((uint8_t)(fs.current_screen - 1)) % NB_SCREEN;
            // fs.current_screen = (fs.current_screen - 1) & 3;
        }
        else if ((STATUS_KEY & (1 << BCRTL)))
        {
            fs.previous_screen = fs.current_screen;
            // fs.current_screen = (fs.current_screen + 1) & 3;
            fs.current_screen = ((uint8_t)(fs.current_screen + 1)) % NB_SCREEN;
        }
        else
            terminal_writestring("  ");
    }
    else if (KEY_PRESS(data, KEY_ENTER_PRESSED))
        // terminal_putchar('\n');
    ;
    else if (KEY_PRESS(data, KEY_A_PRESSED))
        terminal_putchar(add_buff_Shell('a' - shift));
    else if (KEY_PRESS(data, KEY_Z_PRESSED))
        terminal_putchar(add_buff_Shell('z' - shift));
    else if (KEY_PRESS(data, KEY_E_PRESSED))
    {
        if (STATUS_KEY & (1 << BALTGR))
            terminal_writestring("€");
        else
            terminal_putchar(add_buff_Shell('e' - shift));
    }
    else if (KEY_PRESS(data, KEY_R_PRESSED))
        terminal_putchar(add_buff_Shell('r' - shift));
    else if (KEY_PRESS(data, KEY_T_PRESSED))
        terminal_putchar(add_buff_Shell('t' - shift));
    else if (KEY_PRESS(data, KEY_Y_PRESSED))
        terminal_putchar(add_buff_Shell('y' - shift));
    else if (KEY_PRESS(data, KEY_U_PRESSED))
        terminal_putchar(add_buff_Shell('u' - shift));
    else if (KEY_PRESS(data, KEY_I_PRESSED))
        terminal_putchar(add_buff_Shell('i' - shift));
    else if (KEY_PRESS(data, KEY_O_PRESSED))
        terminal_putchar(add_buff_Shell('o' - shift));
    else if (KEY_PRESS(data, KEY_P_PRESSED))
        terminal_putchar(add_buff_Shell('p' - shift));
    else if (KEY_PRESS(data, KEY_Q_PRESSED))
        terminal_putchar(add_buff_Shell('q' - shift));
    else if (KEY_PRESS(data, KEY_S_PRESSED))
        terminal_putchar(add_buff_Shell('s' - shift));
    else if (KEY_PRESS(data, KEY_D_PRESSED))
        terminal_putchar(add_buff_Shell('d' - shift));
    else if (KEY_PRESS(data, KEY_F_PRESSED))
        terminal_putchar(add_buff_Shell('f' - shift));
    else if (KEY_PRESS(data, KEY_G_PRESSED))
        terminal_putchar(add_buff_Shell('g' - shift));
    else if (KEY_PRESS(data, KEY_H_PRESSED))
        terminal_putchar(add_buff_Shell('h' - shift));
    else if (KEY_PRESS(data, KEY_J_PRESSED))
        terminal_putchar(add_buff_Shell('j' - shift));
    else if (KEY_PRESS(data, KEY_K_PRESSED))
        terminal_putchar(add_buff_Shell('k' - shift));
    else if (KEY_PRESS(data, KEY_L_PRESSED))
        terminal_putchar(add_buff_Shell('l' - shift));
    else if (KEY_PRESS(data, KEY_M_PRESSED))
        terminal_putchar(add_buff_Shell('m' - shift));
    else if (KEY_PRESS(data, KEY_W_PRESSED))
        terminal_putchar(add_buff_Shell('w' - shift));
    else if (KEY_PRESS(data, KEY_X_PRESSED))
        terminal_putchar(add_buff_Shell('x' - shift));
    else if (KEY_PRESS(data, KEY_C_PRESSED))
        terminal_putchar(add_buff_Shell('c' - shift));
    else if (KEY_PRESS(data, KEY_V_PRESSED))
        terminal_putchar(add_buff_Shell('v' - shift));
    else if (KEY_PRESS(data, KEY_B_PRESSED))
        terminal_putchar(add_buff_Shell('b' - shift));
    else if (KEY_PRESS(data, KEY_N_PRESSED))
        terminal_putchar(add_buff_Shell('n' - shift));
    else if (KEY_PRESS(data, KEY_SPACE_PRESSED))
        terminal_putchar(add_buff_Shell(' '));
    else if (KEY_PRESS(data, KEY_1_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_putchar(add_buff_Shell('1'));
        else
            terminal_putchar(add_buff_Shell('&'));
    }
    else if (KEY_PRESS(data, KEY_2_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_putchar(add_buff_Shell('2'));
        else if (STATUS_KEY & ((uint8_t)1 << BALTGR))
            terminal_putchar(add_buff_Shell('~'));
        else
            terminal_writestring("é");
    }
    else if (KEY_PRESS(data, KEY_3_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_putchar(add_buff_Shell('3'));
        else if (STATUS_KEY & ((uint8_t)1 << BALTGR))
            terminal_putchar(add_buff_Shell('#'));
        else
            terminal_putchar(add_buff_Shell('"'));
    }
    else if (KEY_PRESS(data, KEY_4_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_putchar(add_buff_Shell('4'));
        else if (STATUS_KEY & ((uint8_t)1 << BALTGR))
            terminal_putchar(add_buff_Shell('{'));
        else
            terminal_putchar(add_buff_Shell('\''));
    }
    else if (KEY_PRESS(data, KEY_5_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_putchar(add_buff_Shell('5'));
        else if (STATUS_KEY & ((uint8_t)1 << BALTGR))
            terminal_putchar(add_buff_Shell('['));
        else
            terminal_putchar(add_buff_Shell('('));
    }
    else if (KEY_PRESS(data, KEY_6_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_putchar(add_buff_Shell('6'));
        else if (STATUS_KEY & ((uint8_t)1 << BALTGR))
            terminal_putchar(add_buff_Shell('|'));
        else
            terminal_putchar(add_buff_Shell('-'));
    }
    else if (KEY_PRESS(data, KEY_7_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_putchar(add_buff_Shell('7'));
        else if (STATUS_KEY & ((uint8_t)1 << BALTGR))
            terminal_putchar(add_buff_Shell('`'));
        else
            terminal_writestring("è");
    }
    else if (KEY_PRESS(data, KEY_8_PRESSED))
    {
        if ((STATUS_KEY & ((uint8_t)1 << BLSHIFT) || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))))
            terminal_putchar(add_buff_Shell('8'));
        else if (STATUS_KEY & ((uint8_t)1 << BALTGR))
            terminal_putchar(add_buff_Shell('\\'));
        else
            terminal_putchar(add_buff_Shell('_'));
    }
    else if (KEY_PRESS(data, KEY_9_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_putchar(add_buff_Shell('9'));
        else if (STATUS_KEY & ((uint8_t)1 << BALTGR))
            terminal_putchar(add_buff_Shell('^'));
        else
            terminal_writestring("ç");
    }
    else if (KEY_PRESS(data, KEY_0_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_putchar(add_buff_Shell('0'));
        else if (STATUS_KEY & ((uint8_t)1 << BALTGR))
            terminal_putchar(add_buff_Shell('@'));
        else
            terminal_writestring("à");
    }
    else if (KEY_PRESS(data, KEY_SPECIAL01_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_writestring("Œ");
        else
            terminal_writestring("œ");
    }
    else if (KEY_PRESS(data, KEY_SPECIAL02_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_writestring("°");
        else if (STATUS_KEY & ((uint8_t)1 << BALTGR))
            terminal_putchar(add_buff_Shell(']'));
        else
            terminal_putchar(add_buff_Shell(')'));
    }
    else if (KEY_PRESS(data, KEY_SPECIAL03_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_putchar(add_buff_Shell('+'));
        else if (STATUS_KEY & ((uint8_t)1 << BALTGR))
            terminal_putchar(add_buff_Shell('}'));
        else
            terminal_putchar(add_buff_Shell('='));
    }
    else if (KEY_PRESS(data, KEY_SPECIAL05_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_writestring("£");
        else if (STATUS_KEY & ((uint8_t)1 << BALTGR))
            terminal_writestring("ê");
        else
            terminal_writestring("$");
    }
    else if (KEY_PRESS(data, KEY_SPECIAL06_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_writestring("µ");
        else
            terminal_putchar(add_buff_Shell('*'));
    }
    else if (KEY_PRESS(data, KEY_SPECIAL07_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_putchar(add_buff_Shell('%'));
        else
            terminal_writestring("ù");
    }
    else if (KEY_PRESS(data, KEY_SPECIAL08_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_putchar(add_buff_Shell('?'));
        else
            terminal_putchar(add_buff_Shell(','));
    }
    else if (KEY_PRESS(data, KEY_SPECIAL09_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_putchar(add_buff_Shell('.'));
        else
            terminal_putchar(add_buff_Shell(';'));
    }
    else if (KEY_PRESS(data, KEY_SPECIAL10_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_putchar(add_buff_Shell('/'));
        else
            terminal_putchar(add_buff_Shell(':'));
    }
    else if (KEY_PRESS(data, KEY_SPECIAL11_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_writestring("§");
        else
            terminal_putchar(add_buff_Shell('!'));
    }
    else if (KEY_PRESS(data, KEY_SPECIAL12_PRESSED))
    {
        if (STATUS_KEY & ((uint8_t)1 << BLSHIFT)
        || (STATUS_KEY & ((uint8_t)1 << BLOCKSHIFT))
        || (STATUS_KEY & (1 << BRSHIFT)))
            terminal_putchar(add_buff_Shell('>'));
        else
            terminal_putchar(add_buff_Shell('<'));
    }
    else if (KEY_PRESS(data, KEY_UP_PRESSED))
    {
        if (vga_window[fs.current_screen].vertical_bar - vga_window[fs.current_screen].retro_vertical_bar > 0)
        {
            vga_window[fs.current_screen].retro_vertical_bar++;
            load_screen();
        }
    }
    else if (KEY_PRESS(data, KEY_DOWN_PRESSED))
    {
        if (vga_window[fs.current_screen].retro_vertical_bar > 0)
        {
            vga_window[fs.current_screen].retro_vertical_bar--;
            load_screen();
        }
    }
    else if (KEY_PRESS(data, KEY_LEFT_PRESSED))
    {
        if (vga_window[fs.current_screen].retro_vertical_bar > 0)
	    {
	    	vga_window[fs.current_screen].retro_vertical_bar = 0;
	    	load_screen();
	    }
        size_t col = vga_window[fs.current_screen].terminal_column;
		size_t row = vga_window[fs.current_screen].terminal_row;
        uint16_t* current_addr = &(vga_window[fs.current_screen].terminal_buffer[row * VGA_WIDTH + col]);
        if (current_addr <= limit_shell)
            return;
        if (vga_window[fs.current_screen].terminal_column >=  1)
        {
            vga_window[fs.current_screen].arrow++;
            --(vga_window[fs.current_screen].terminal_column);
        }
        cursor_location(vga_window[fs.current_screen].terminal_column, vga_window[fs.current_screen].terminal_row);
    }
    else if (KEY_PRESS(data, KEY_RIGHT_PRESSED))
    {
        if (vga_window[fs.current_screen].retro_vertical_bar > 0)
	    {
	    	vga_window[fs.current_screen].retro_vertical_bar = 0;
	    	load_screen();
	    }
        if (vga_window[fs.current_screen].arrow == 0)
            return;
        if (vga_window[fs.current_screen].terminal_column < (VGA_WIDTH - 1))
        {
            vga_window[fs.current_screen].arrow--;
            ++(vga_window[fs.current_screen].terminal_column);
        }
        cursor_location(vga_window[fs.current_screen].terminal_column, vga_window[fs.current_screen].terminal_row);
    }
    // else {
    //     print_hex(data);
    // }

    if (STATUS_KEY & (1 << BLSHIFT)
    || STATUS_KEY & (1 << BLOCKSHIFT)
    || (STATUS_KEY & (1 << BRSHIFT)))
        shift = 32;
    else
        shift = 0;

    if (STATUS_KEY & (1 << BLOCKSHIFT))
        lockshift = true;
    else
        lockshift = false;
}
