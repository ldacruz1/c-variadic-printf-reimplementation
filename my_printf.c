#include <stdarg.h>
#include <unistd.h>

int output_char(char value)
{
    if (write(1, &value, 1) < 0)
        return (-1);
    return (1);
}

int output_text(const char *text)
{
    int index;
    int count;
    int written;

    if (text == 0)
        text = "(null)";
    index = 0;
    count = 0;
    while (text[index] != '\0')
    {
        written = output_char(text[index]);
        if (written < 0)
            return (-1);
        count += written;
        index++;
    }
    return (count);
}

int output_unsigned(unsigned long number, unsigned int base, const char *digits)
{
    int count;
    int written;
    char digit;

    count = 0;
    if (number >= (unsigned long)base)
    {
        count = output_unsigned(number / base, base, digits);
        if (count < 0)
            return (-1);
    }
    digit = digits[number % base];
    written = output_char(digit);
    if (written < 0)
        return (-1);
    return (count + written);
}

int output_signed(int number)
{
    unsigned int magnitude;
    int count;
    int written;

    count = 0;
    if (number < 0)
    {
        written = output_char('-');
        if (written < 0)
            return (-1);
        count += written;
        magnitude = (unsigned int)(-(number + 1));
        magnitude += 1;
    }
    else
        magnitude = (unsigned int)number;
    written = output_unsigned(magnitude, 10, "0123456789");
    if (written < 0)
        return (-1);
    return (count + written);
}

int output_pointer(void *pointer)
{
    unsigned long address;
    int count;
    int written;

    address = (unsigned long)pointer;
    count = output_char('0');
    if (count < 0)
        return (-1);
    written = output_char('x');
    if (written < 0)
        return (-1);
    count += written;
    written = output_unsigned(address, 16, "0123456789abcdef");
    if (written < 0)
        return (-1);
    return (count + written);
}

int my_printf(char * restrict format, ...)
{
    va_list arguments;
    int index;
    int count;
    int written;
    char specifier;

    va_start(arguments, format);
    index = 0;
    count = 0;
    while (format[index] != '\0')
    {
        if (format[index] != '%')
        {
            written = output_char(format[index]);
            if (written < 0)
            {
                va_end(arguments);
                return (-1);
            }
            count += written;
            index++;
        }
        else
        {
            index++;
            if (format[index] == '\0')
            {
                written = output_char('%');
                if (written < 0)
                {
                    va_end(arguments);
                    return (-1);
                }
                count += written;
                break;
            }
            specifier = format[index];
            if (specifier == 'd')
                written = output_signed(va_arg(arguments, int));
            else if (specifier == 'o')
                written = output_unsigned(va_arg(arguments, unsigned int), 8, "01234567");
            else if (specifier == 'u')
                written = output_unsigned(va_arg(arguments, unsigned int), 10, "0123456789");
            else if (specifier == 'x')
                written = output_unsigned(va_arg(arguments, unsigned int), 16, "0123456789abcdef");
            else if (specifier == 'X')
                written = output_unsigned(va_arg(arguments, unsigned int), 16, "0123456789ABCDEF");
            else if (specifier == 'c')
                written = output_char((char)va_arg(arguments, int));
            else if (specifier == 's')
                written = output_text(va_arg(arguments, char *));
            else if (specifier == 'p')
                written = output_pointer(va_arg(arguments, void *));
            else if (specifier == '%')
                written = output_char('%');
            else
            {
                written = output_char('%');
                if (written >= 0)
                    written += output_char(specifier);
            }
            if (written < 0)
            {
                va_end(arguments);
                return (-1);
            }
            count += written;
            index++;
        }
    }
    va_end(arguments);
    return (count);
}
