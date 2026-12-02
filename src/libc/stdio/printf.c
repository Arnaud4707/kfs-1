#include <stdarg.h>
#include "../include/stdio.h"
#include "../include/string.h"

static void print_unsigned(unsigned int data, const char *base, unsigned int base_len, int *count)
{
    if (data >= base_len)
        print_unsigned(data / base_len, base, base_len, count);

    terminal_putchar(base[data % base_len]);
    (*count)++;
}

static void print_signed(int data, int *count)
{
    unsigned int value;

    if (data < 0)
    {
        terminal_putchar('-');
        (*count)++;

        value = 0u - (unsigned int)data;
    }
    else
    {
        value = (unsigned int)data;
    }

    print_unsigned(value, "0123456789", 10, count);
}

int printf(const char *format, ...)
{
    va_list ap;
    int ret = 0;

    unsigned int u;
    char c;
    char *s;

    const char *hex = "0123456789abcdef";
    const char *HEX = "0123456789ABCDEF";
    const char *oct = "01234567";
    const char *dec = "0123456789";

    va_start(ap, format);

    while (*format)
    {
        if (*format != '%')
        {
            terminal_putchar(*format++);
            ret++;
            continue;
        }

        format++;

        switch (*format++)
        {
            case 'c':
                c = (char)va_arg(ap, int);
                terminal_putchar(c);
                ret++;
                break;

            case 's':
                s = va_arg(ap, char *);

                if (s == NULL)
                    s = "(null)";

                while (*s)
                {
                    terminal_putchar(*s++);
                    ret++;
                }
                break;

            case 'd':
            case 'i':
                print_signed(va_arg(ap, int), &ret);
                break;

            case 'u':
                u = va_arg(ap, unsigned int);
                print_unsigned(u, dec, 10, &ret);
                break;

            case 'o':
                u = va_arg(ap, unsigned int);
                print_unsigned(u, oct, 8, &ret);
                break;

            case 'x':
                u = va_arg(ap, unsigned int);
                print_unsigned(u, hex, 16, &ret);
                break;

            case 'X':
                u = va_arg(ap, unsigned int);
                print_unsigned(u, HEX, 16, &ret);
                break;

            case '%':
                terminal_putchar('%');
                ret++;
                break;

            case '\0':
                format--;
                break;

            default:
                terminal_putchar('%');
                terminal_putchar(*(format - 1));
                ret += 2;
                break;
        }
    }

    va_end(ap);

    return ret;
}
