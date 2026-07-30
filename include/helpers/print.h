/*
 * print.h
 *
 * Copyright (C) 2026 Rishav Das (r1shavd)
 *
 * This header contains my customized form of print statements
 * and logs printing. This is my personal implementation rather
 * than going wrapper over printf. I prefer to get into deeper
 * level calls into the system.
 * I made this also because let's not implement <stdio.h>
 *
 * Licensed under GPL License
*/

#ifndef PRINT_HELPERS_H

#define PRINT_HELPERS_H 1

#include <stddef.h>

int print(const char* format, ...);

// Color formatted console logs
void print_error(const char* format, ...);
void print_success(const char* format, ...);
void print_warning(const char* format, ...);
void print_progress(const char* format, ...);

// Under testing
int print_col(const char* ansii_code,
        const char* format, ...);

int snprint(char *buffer, size_t size,
        const char *format, ...);

#endif    /* PRINT_HELPERS_H */
