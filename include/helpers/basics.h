/*
 * basics.h
 *
 * Copyright (C) 2026 Rishav Das (r1shavd)
 *
 * This header contains my customized functions and small
 * re-usable code snippets which I often use in my projects.
 * These functions may move into their separate header file
 * as they grow.
 *
 * Licensed under GPL License
*/

#ifndef BASICS_HELPERS_H

#define BASICS_HELPERS_H 1

#include <stddef.h>

// String operation related helpers
// - - -
size_t str_len(const char* str);

int strcompare(const char* str1, const char* str2);
int strncompare(
        const char* str1,
        const char* str2,
        int n);

char* str_duplicate(const char* str);
void* memcopy(
        void* dest,
        const void* src,
        unsigned long n);
char* str_ncopy(
        char* dest,
        const char* src,
        size_t n);

char * str_cat(char* target, char* str);
char* str_ncat(char* target, char* str, int n);

char* str_token(char* str, const char* delimiter);
char* str_token_r(
        char* str,
        const char* delimiter,
        char** saveptr);

char* str_chr(const char* str, int ch);
// - - -

#endif    /* BASICS_HELPERS_H */
