/*
 * scan.c
 *
 * Copyright (C) 2026 Rishav Das (r1shavd)
 *
 * Licensed under GPL License
 * See the LICENSE file at project root for details
*/

#include "helpers/scan.h"
#include "helpers/basics.h"
#include "helpers/myerror.h"

#include <stdarg.h>
#include <unistd.h>
#include <stdbool.h>

static bool _is_whitespace(char c)
{
    /*
     * @brief   Helper function to identify whitespaces
     *           in "STDIN" funcs
     *
     * @params[char] c
     *
    */
    
    return (c == ' ' ||
            c == '\t' ||
            c == '\n' ||
            c == '\r' ||
            c == '\v' ||
            c == '\f');
}

static bool _is_digit(char c)
{
    /*
     * @brief   Helper function to identify digits
     *          in "STDIN" funcs
     *
     * @params[char] c
     *
    */

    return (c >= '0' && c <= '9');
}

int sscan(
        const char* str,
        const char* format, ...)
{
    /*
     * @brief   Implementation of "sscanf()" from "stdio.h"
     *
     * @params[const char*] str
     * @params[const char*] format
     * @params[va_list] args ...
     *
     * @note    May break in some cases as not fully tight
     *          enough of sscanf, and may induct more kernel
     *          calls, less feature and formatting.
     *
    */

    va_list args;
    va_start(args, format);
    
    int matched_count = 0;
    const char *s = str;
    const char *f = format;
    
    while (*f)
    {
        // Handling whitespaces in format string
        if (_is_whitespace(*f))
        {
            while (_is_whitespace(*f))
                f++;
            
            while (_is_whitespace(*s))
                s++;
            
            continue;
        }
        
        // Handling format specifiers
        if (*f == '%')
        {
            f++; // Move past '%'
            
            bool suppress = false;

            if (*f == '\0')
                break; 

            else if (*f == '*')
            {
                suppress = true;
                f++;
                continue;
            }
            
            // Parse optional field width (e.g. %4d, %10s)
            int width = 0;
            while (_is_digit(*f))
            {
                width = width * 10 + (*f - '0');
                f++;
            }

            // Literal '%' matching
            if (*f == '%')
            {
                if (*s != '%')
                    break;
                
                s++;
                f++;
                continue;
            }
            
            // %c: Character matching
            if (*f == 'c')
            {
                // If input ends prematurely
                if (*s == '\0')
                    break;
                
                char *out_c = va_arg(args, char *);
                *out_c = *s;
                
                s++;
                f++;
                matched_count++;
                continue;
            }
            
            // Skipping first idx whitespaces for %d and %s
            while (_is_whitespace(*s))
                s++;
            
            // %d: Integer matching
            if (*f == 'd')
            {
                if (*s == '\0')
                    break;
                
                bool negative = false;
                
                if (*s == '-')
                {
                    negative = true;
                    s++;
                }
                else if (*s == '+')
                {
                    s++;
                }
                
                // Malformed integer
                if (!_is_digit(*s))
                    break;
                
                int value = 0;
                int digits = 0;

                while (_is_digit(*s) &&
                        (width == 0 || digits < width))
                {
                    value = value * 10 + (*s - '0');
                    s++;
                    digits++;
                }

                if (negative)
                    value = -value;
                
                if (!suppress)
                {
                    int *out_i = va_arg(args, int *);
                    *out_i = value;
                    matched_count++;
                }

                f++;
                continue;
            }
            
            // %s: String matching
            if (*f == 's')
            {
                if (*s == '\0')
                    break;
                
                char *out_s = va_arg(args, char *);
                int copied = 0;

                while (*s &&
                        !_is_whitespace(*s) &&
                        (width == 0 || copied < width))
                {
                    *out_s++ = *s++;
                    copied++;
                }

                *out_s = '\0'; // Null-terminate destination string
                
                f++;
                matched_count++;
                continue;
            }
            
            // Unsupported specifier
            break; 
        }
        
        // Handle literal character matching
        if (*s != *f)
            break;

        s++;
        f++;
    }
    
    va_end(args);
    return matched_count;
}

static char _next_char(bool consume)
{
    /*
     * @brief   Helper func to operate on low level
     *          reading of next character on "STDIN"
     *          buffer
     *
     * @params[bool consume]
     *
    */

    static char buffer = 0;
    static bool has_buffered = false;

    if (has_buffered)
    {
        char temp = buffer;
        if (consume)
            has_buffered = false;
        
        return temp;
    }

    char c;
    ssize_t bytes = read(STDIN_FILENO, &c, 1);
    
    if (bytes <= 0)
        return '\0'; // End of file or error

    if (!consume)
    {
        buffer = c;
        has_buffered = true;
    }

    return c;
}

int scan(const char *format, ...)
{
    /*
     * @brief   Implementation of "scanf()" from "stdio.h"
     *
     * @params[const char*] str
     * @params[const char*] format
     * @params[va_list] args ...
     *
     * @note    May break in some cases as not fully tight
     *          enough of sscanf, and may induct more kernel
     *          calls
     *
    */
    
    va_list args;
    va_start(args, format);

    int matched_count = 0;
    const char *f = format;

    while (*f)
    {
        // Handling whitespace in format string
        if (_is_whitespace(*f))
        {
            while (_is_whitespace(*f))
                f++;

            while (_is_whitespace(_next_char(false)))
                _next_char(true); // Consume input whitespace
            
            continue;
        }

        // Handling format specifiers
        if (*f == '%')
        {
            f++; // Move past '%'

            if (*f == '\0')
                break;

            // Literal '%' matching
            if (*f == '%')
            {
                if (_next_char(false) != '%')
                    break;
                
                _next_char(true); // Consume '%'
                f++;
                continue;
            }

            // %c: Character matching (does not skip whitespace)
            if (*f == 'c')
            {
                char curr = _next_char(true);
                
                if (curr == '\0')
                    break;

                char *out_c = va_arg(args, char *);
                *out_c = curr;

                f++;
                matched_count++;
                continue;
            }

            // Skip leading whitespace for %d and %s
            while (_is_whitespace(_next_char(false)))
                _next_char(true);

            // %d: Integer matching
            if (*f == 'd')
            {
                char curr = _next_char(false);
                if (curr == '\0')
                    break;

                bool negative = false;
                if (curr == '-')
                {
                    negative = true;
                    _next_char(true); // Consume '-'
                }
                else if (curr == '+')
                {
                    _next_char(true); // Consume '+'
                }

                if (!_is_digit(_next_char(false)))
                    break; // Malformed int

                int value = 0;
                while (_is_digit(_next_char(false)))
                    value = value * 10 + (_next_char(true) - '0');

                if (negative)
                {
                    value = -value;
                }

                int *out_i = va_arg(args, int *);
                *out_i = value;

                f++;
                matched_count++;
                continue;
            }

            // %s: String matching
            if (*f == 's')
            {
                if (_next_char(false) == '\0') break;

                char *out_s = va_arg(args, char *);
                while (_next_char(false) != '\0' &&
                        !_is_whitespace(_next_char(false)))
                {
                    *out_s = _next_char(true);
                    out_s++;
                }

                *out_s = '\0'; // Null-terminate destination string

                f++;
                matched_count++;
                continue;
            }

            break; // Unsupported specifier
        }

        // Handle literal character matching
        if (_next_char(false) != *f)
            break;
        
        _next_char(true); // Consume matched literal character
        f++;
    }

    va_end(args);
    return matched_count;
}
