/*
 * basics.c
 *
 * Copyright (C) Rishav Das (r1shavd)
 *
 * Contains small snippets which are required often in my projects
 * Some stuff may get a specific file in case their usage grows
 * with time.
 *
 * Licensed under GPL License
 * See the LICENSE file at project root for details
 *
*/

#include "helpers/basics.h"
#include "helpers/print.h"

#include <stdlib.h>

int strcompare(const char* str1, const char* str2)
{
    int str1_len = sizeof(str1) / sizeof(str1[0]);
    int str2_len = sizeof(str2) / sizeof(str2[0]);
    
    if (str1_len != str2_len)
        return -1;
    
    for (int i = 0; i < str1_len; i++) {
        if (str1[i] != str2[i])
            return -1;
    }

    return 0;
}

char* str_memcopy(const char* str) {
    if (str == NULL) return NULL;

    int length = 0;
    while (str[length] != '\0') {
        length++;
    }

    char* dest = malloc((length + 1) * sizeof(char));
    if (dest == NULL)
        return NULL;

    for (int i = 0; i <= length; i++)
        dest[i] = str[i];

    return dest;
}
