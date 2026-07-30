/*
 * print.c
 *
 * Copyright (C) 2026 Rishav Das (r1shavd)
 *
 * Licensed under GPL License
 * See the LICENSE file at project root for details
*/

#include "helpers/print.h"
#include "helpers/basics.h"
#include "helpers/myerror.h"

#include <unistd.h>
#include <stdarg.h>
#include <stdlib.h>
#include <pthread.h>

// To lock mulltiple thread creation during a print call
static pthread_mutex_t _print_lock_mutex = PTHREAD_MUTEX_INITIALIZER;

static int _putchar(char c)
{
    /*
     @brief    custom implementation of putchar()

     Uses the same methodology: native system call / raw
                write()
     Handles output to output file decriptor

     @params[char] c    the character to output on console
     @return            the character written cast to an "unsigned char"
                        on success
                        Or -1 (EOF) in error case
    */

    return (write(STDOUT_FILENO, &c, 1) == 1) ? (unsigned char) c : -1;

}

static int _putstr(const char* str)
{
    /*
    * @brief    Custom implementation of fputs().
    *
    * Writes an entire null-terminated string to the console output by
    * repeatedly invoking _putchar() for each character in the sequence.
    *
    * If a NULL pointer is supplied, the string "(null)" is printed
    * instead to mimic standard printf() behavior.
    *
    * @params[const char*] str    The string to output to the console.
    *
    * @return                     Number of characters written on success.
    *                             Or -1 (EOF) in case of an error.
    */

    int count = 0;

    if (!str)
        str = "(null)";

    while (*str) {
        if (_putchar(*str++) == -1)
            return -1;
        count++;
    }

    return count;
}

static int _print_num(long n)
{
    /*
     @brief    For escaping integers (especially negative)
     
     This function is my own implementation to handle numeric input
     in case of putting it into output stream / file descriptor.
     handles -ve outputs and base conversions cleanly.
     uses recursion to trace digits in math seq order.

     @params[long] n  the integer to parse on the console output
     @return          returns count of _putchar called (-1 for ERROR)
    */

    int count = 0;

    // -ve
    if (n < 0) {
        count += _putchar('-');
        n = (unsigned long) (-(n+1) + 1);
    } else {
        n = (unsigned long) n;
    }

    if (n / 10) {
        count += _print_num(n / 10);
    }
    count += _putchar((n%10) + '0');
    return count;
}

static int _formatted_print(const char* format, va_list args)
{
    /*
     @brief    Wrapper for shared print functionality

     This function provides internal implementation which is
     shared between print() and other wrapper fns. Formats the
     inputted const char* with the format specifiers/

     @params[const char*] format -> text to display on output
     @params[va_list] args       -> formatting sequence

     @return    printed_chars count
     @note      returns -1 in ERROR case
    */

    if (!format)
        return -1;

    int printed_chars = 0;

    for (int i = 0; format[i] != '\0'; i++) {

        if (format[i] == '%') {
            i++;

            if (format[i] == '\0')
                return -1;

            switch (format[i]) {

            case 'c': {
                char c = (char)va_arg(args, int);
                printed_chars += _putchar(c);
                break;
            }

            case 's': {
                char *str = va_arg(args, char *);

                if (!str)
                    str = "(null)";

                while (*str)
                    printed_chars += _putchar(*str++);

                break;
            }

            case 'd':
            case 'i': {
                int num = va_arg(args, int);
                printed_chars += _print_num(num);
                break;
            }
            case 'l':
                if (format[i + 1] == 'd' || format[i + 1] == 'i') {
                    long num = va_arg(args, long);
                    printed_chars += _print_num(num);
                    i++;
                }
                break;

            case '%':
                printed_chars += _putchar('%');
                break;

            default:
                printed_chars += _putchar('%');
                printed_chars += _putchar(format[i]);
                break;
            }

        } else {
            printed_chars += _putchar(format[i]);
        }
    }

    return printed_chars;
}

static int is_tty_color_supported(void)
{
    /*
    * @brief    Checks whether ANSI color output is supported.
    *
    * Determines whether the current stdout stream is attached to an
    *  interactive terminal capable of interpreting ANSI escape codes.
    *
    * Color output is disabled in the following situations:
    *
    *      * stdout redirected to a file
    *      * stdout redirected to a pipe
    *      * TERM environment variable is missing
    *      * terminal type is reported as "dumb"
    *
    * @return                         1 in case ANSI colors are
    *                                 supported.
    *
    *                                 0 in case ANSI colors are not
    *                                 supported.
    *
    * @note                          This function intentionally
    *                                returns 1 for success to allow
    *                                usage directly in conditional
    *                                statements:
    *
    *                                  if (is_tty_color_supported())
    *                                      ...
    */

    if (!isatty(STDOUT_FILENO))
        return 0;
    const char* term = getenv("TERM");

    if (!term)
        return 0;

    if (strcompare(term, "dumb") == 0)
        return 0;

    return 1;
}

enum _PRINT_STATUS {
    // contains status codes for formatted console output in logs case.
    
    STATUS_ERROR,
    STATUS_SUCCESS,
    STATUS_WARNING,
    STATUS_PROGRESS,
    STATUS_NONE,
};

static int _formatted_print_color(
        int status,
        const char* format,
        va_list args)
{
    /*
     * @brief   wrapper around _formatted_print() to display logs output

     * displays logs outout in these actions:
        * error logs
        * success logs
        * progress logs
        * warning logs

     * @params[int] status { STATUS_ERROR, STATUS_WARNING,
                             STATUS_SUCCESS, STATUS_PROGRESS }
     * @return             char count to console output
     *                     -1 (EOF) in error case
    */
 
    const char* _color[] = {
        "\033[0;91m",    // RED for STATUS_ERROR
        "\033[0;92m",    // GREEN for STATUS_SUCCESS
        "\033[0;93m",    // YELLOW for STATUS_WARNING
        "\033[3;93m"     // YELLOW again for STATUS_PROGRESS
    };
    const char* _symbol[] = {
        "!",    // STATUS_ERROR
        "*",    // STATUS_SUCCESS
        "!",    // STATUS_WARNING
        "~"     // STATUS_PROGRESS
    };

     if (status < STATUS_ERROR || status > STATUS_PROGRESS)
        return -1;

    if (_putchar('[') == -1)
        return -1;

    if (is_tty_color_supported()) {
        if (_putstr(_color[status]) == -1)
            return -1;

        if (_putstr(_symbol[status]) == -1)
            return -1;

        if (_putstr("\033[0m") == -1)
            return -1;
    } else {
        if (_putstr(_symbol[status]) == -1)
            return -1;
    }

    if (_putstr("] ") == -1)
        return -1;

    int tmp = _formatted_print(format, args);
    
    if (_putchar('\n') == -1)
        return -1;

    return tmp;
}

static int _print_internalwrap(
        int status,
        const char* format,
        va_list args)
{
    /*
    * @brief    Centralized internal print dispatcher.
    *
    * Provides a common implementation shared between print() and
    * the various logging wrappers such as:
    *
    *      print_error()
    *      print_success()
    *      print_warning()
    *      print_progress()
    *
    * Responsible for:
    *
    *      * acquiring and releasing the global print mutex
    *      * dispatching plain or colored output handlers
    *      * ensuring thread-safe console output
    *      * preventing interleaving of log messages
    *
    * Depending on the supplied status code, this function forwards
    * execution to either:
    *
    *      _formatted_print()
    *
    * or:
    *
    *      _formatted_print_color()
    *
    * @params[int] status            Output mode selector.
    *
    *                                STATUS_NONE
    *                                STATUS_ERROR
    *                                STATUS_SUCCESS
    *                                STATUS_WARNING
    *                                STATUS_PROGRESS
    *
    * @params[const char*] format    Format string supplied by caller.
    *
    * @params[va_list] args          Variable argument list associated
    *                                with the format string.
    *
    * @return                        Number of characters written to
    *                                console output.
    *                                Or -1 (EOF) in error case.
    *
    * @note                          This function owns the global
    *                                mutex lock for the entire print
    *                                subsystem.
    */

    int tmp;
    pthread_mutex_lock(&_print_lock_mutex);
    
    if (status == STATUS_NONE)
        tmp = _formatted_print(format, args);
    else
        tmp = _formatted_print_color(status, format, args);

    pthread_mutex_unlock(&_print_lock_mutex);
    return tmp;
}

int print(const char* format, ...)
{
    /*
    * @brief    Custom implementation of printf() from <stdio.h>
    *
    * Public entry point for formatted console output. Accepts a
    * variable number of arguments and forwards the formatting work
    * to the internal print wrapper responsible for thread safety and
    * optional log formatting.
    *
    * Currently supports:
    *      %c
    *      %s
    *      %d
    *      %i
    *      %ld
    *      %li
    *      %%
    *
    * @params[const char*] format    The format string to display on
    *                                 console output.
    *
    * @params[va_list ...] ...       Arguments corresponding to the
    *                                supplied format specifiers.
    *
    * @return                        Number of characters written to
    *                                console output.
    *                                Or -1 (EOF) in error case.
    *
    * @note                          This function provides plain
    *                                console output without any log
    *                                prefixes or ANSI color handling.
    */

    va_list args;
    va_start(args, format);

    int tmp = _print_internalwrap(STATUS_NONE, format, args);

    // cleanup
    va_end(args);
    return tmp;
}

/*
* @brief wrapper functions around _formatted_print_color() to display
*        logs:
*
*        ERROR
*        SUCCESS
*        WARNING
*        PROGRESS
*
* Usage:
* 
* print_error("failed to execute task at %d", p_id);
* [!] Failed to execute task at 1009
*
* print_success("file downloaded: %s", filename);
* [*] File downloaded: test.txt
*
* print_warning("File size increased 50% threshold");
* [!] File size increased 50% threshold
*
* print_progress("File downloading at %s", filename);
* [~] File downloading at test.txt
*
* @params[const char*] format  text to put on console log ouput
* @params[va_list ...] ...     args (format specifiers)
*
* @return                      void (NULL)
* @note                        prints failure and errno "EIO" in
*                              error case
*/
void print_error(const char* format, ...)
{
    va_list args;
    va_start(args, format);

    if (_print_internalwrap(STATUS_ERROR, format, args) == -1) {
        errno = EIO;
    }

    va_end(args);
}

void print_success(const char* format, ...)
{
    va_list args;
    va_start(args, format);

    if (_print_internalwrap(STATUS_SUCCESS, format, args) == -1) {
        errno = EIO;
    }

    va_end(args);
}

void print_warning(const char* format, ...)
{
    va_list args;
    va_start(args, format);

    if (_print_internalwrap(STATUS_WARNING, format, args) == -1) {
        errno = EIO;
    }

    va_end(args);
}

void print_progress(const char* format, ...)
{
    va_list args;
    va_start(args, format);

    if (_print_internalwrap(STATUS_PROGRESS, format, args) == -1) {
        errno = EIO;
    }

    va_end(args);
}

// In testing defs
// - - - * - - -
int print_col(const char* ansii_code, const char* format, ...)
{
    /*
     * @brief   A wrapper over "_putstr" and "_formatted_print"
     *          to display ANSII colored output over tty
     *
     * @params[const char*] ansii_code
     *
     * @params[const char*] format    The format string to display on
     *                                 console output.
     *
     * @params[va_list ...] ...       Arguments corresponding to the
     *                                supplied format specifiers.
     *
     * @return                        Number of characters written to
     *                                console output.
     *                                Or -1 (EOF) in error case.
     *
     * @note                          This function provides plain output
     *                                in case no TTY interface is found
     *                                i.e., logging to a file
     * 
    */

    int is_tty = is_tty_color_supported() && (ansii_code != ((void*) 0));

    if (is_tty)
    {
        _putstr("\033[");
        _putstr(ansii_code);
        _putstr("m");
    }

    va_list args;
    va_start(args, format);
    int tmp = _print_internalwrap(STATUS_NONE, format, args);
    va_end(args);

    if (is_tty)
    {
        _putstr("\033[0m");
    }

    return tmp;

}

int snprint(char *buffer, size_t size,
        const char *format, ...)
{
    /*
    * @brief    Custom implementation of snprintf().
    *
    * Formats the supplied arguments according to the format
    * string and writes the resulting output into the provided
    * character buffer.
    *
    * Supports:
    *      %c %s %d %i %ld %li %%
    *
    * @params[char*] buffer         Destination output buffer.
    * @params[size_t] size          Maximum buffer size.
    * @params[const char*] format   Format string.
    * @params[va_list ...] ...      Format arguments.
    *
    * @return                       Number of characters written.
    *                               Returns -1 in error case.
    */

    if (!buffer || !format || size == 0)
        return -1;

    va_list args;
    va_start(args, format);

    size_t pos = 0;
    int written = 0;

#define BUFFER_PUTCHAR(ch)                    \
    do {                                      \
        if (pos + 1 < size)                   \
            buffer[pos] = (ch);               \
        pos++;                                \
        written++;                            \
    } while (0)

    for (size_t i = 0; format[i] != '\0'; i++) {

        if (format[i] != '%') {
            BUFFER_PUTCHAR(format[i]);
            continue;
        }
        i++;

        if (format[i] == '\0')
            break;

        switch (format[i]) {
        case 'c': {
            char c = (char) va_arg(args, int);
            BUFFER_PUTCHAR(c);
            break;
        }
        case 's': {
            char *str = va_arg(args, char *);

            if (!str)
                str = "(null)";

            while (*str)
                BUFFER_PUTCHAR(*str++);

            break;
        }
        case 'd':
        case 'i': {
            long num = va_arg(args, int);

            if (num < 0) {
                BUFFER_PUTCHAR('-');
                num = -num;
            }

            char digits[24];
            int idx = 0;

            do {
                digits[idx++] = (num % 10) + '0';
                num /= 10;
            } while (num);

            while (idx--)
                BUFFER_PUTCHAR(digits[idx]);

            break;
        }
        case 'l': {
            if (format[i + 1] == 'd' ||
                format[i + 1] == 'i') {

                long num = va_arg(args, long);

                if (num < 0) {
                    BUFFER_PUTCHAR('-');
                    num = -num;
                }

                char digits[32];
                int idx = 0;

                do {
                    digits[idx++] = (num % 10) + '0';
                    num /= 10;
                } while (num);

                while (idx--)
                    BUFFER_PUTCHAR(digits[idx]);

                i++;
            }
            break;
        }
        case '%':
            BUFFER_PUTCHAR('%');
            break;
        default:
            BUFFER_PUTCHAR('%');
            BUFFER_PUTCHAR(format[i]);
            break;
        }
    }

    if (pos >= size)
        buffer[size - 1] = '\0';
    else
        buffer[pos] = '\0';

    va_end(args);

    return written;
}
// - - - * - - - 
