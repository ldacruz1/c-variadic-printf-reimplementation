# My Printf

**Author:** Lucas Gabriel Da Cruz Leite

## Task

The objective is to recreate a limited version of the C printf function. The implementation must accept a format string and variadic arguments, then write the formatted result to standard output for the conversions required by the subject.

## Description

This project implements my_printf in C with helper functions for characters, strings, signed integers, unsigned integers, hexadecimal values, octal values, and pointers. It uses va_list to read arguments and write to send output without using printf or related functions. The code has no global or static variables.

## Installation

Compile the required source with GCC using the project flags:

    gcc -Wall -Wextra -Werror -c my_printf.c

For a local executable, compile my_printf.c together with a test file that contains a main function. Memory checking can be performed with an additional -g3 -fsanitize=address build during local testing.

## Usage

Include the prototype int my_printf(char * restrict format, ...); in a test program, compile it with my_printf.c, and call it with normal text and the supported conversions. Examples include my_printf with a signed value and my_printf with a string value.

## Qwasar Reference

This implementation follows the official My Printf activity in Qwasar Season 01 Arc 01. It implements the required variadic function, the authorized output and argument-handling operations, the specified conversion characters, the required compiler warnings, and the restrictions described by the subject.

## Supported Conversions

- %d prints a signed decimal integer.
- %o prints an unsigned integer in octal notation.
- %u prints an unsigned decimal integer.
- %x prints an unsigned integer in lowercase hexadecimal notation.
- %X prints an unsigned integer in uppercase hexadecimal notation.
- %c writes an integer converted to an unsigned character.
- %s writes a string until its terminating null character.
- %p prints a pointer as a hexadecimal address.

## Questions From the Subject

### How are variable arguments handled?

The function initializes a va_list with va_start, reads each argument with va_arg according to its conversion character, and releases the list with va_end before returning.

### Which functions are authorized?

The implementation uses write for output and the required variadic macros va_start, va_arg, and va_end. It does not call printf or any related formatted-output function.

### How are numeric values converted?

A recursive helper divides an unsigned value by the selected base and writes the remaining digit. The same helper supports decimal, octal, and hexadecimal output, while a separate helper handles the sign of a decimal integer.

### How is code quality controlled?

The source is compiled with -Wall -Wextra -Werror. It avoids global variables, static variables, multiline macros, and inclusion of another C source file, as required by the activity.
