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

// String operation related helpers
//
int strcompare(const char* str1, const char* str2);
int strncompare(
        const char* str1,
        const char* str2,
        int n);

char* str_memcopy(const char* str);
char * str_cat(char* target, char* str);
char* str_ncat(char* target, char* str, int n);

#endif    /* BASICS_HELPERS_H */
