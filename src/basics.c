/*
 * basics.c
 *
 * Copyright (C) Rishav Das (r1shavd)
 *
 * Contains definitons for helpers/basics.h helper lib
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
    /*
     * @brief   Implementation of strcmp() from "string.h"
     *          Compares two strings given in params 
     *
     * @param[const char*] str1
     * @param[const char*] str2
     *
     * @return      0 in case of true
     *              -1 else case
     *
    */

    while (*str1 != '\0' || *str2 != '\0') {
        if (*str1 != *str2)
            return -1;
        str1++;
        str2++;
    }
    return 0;
}

int strncompare(const char* str1, const char* str2, int n)
{
    /*
     * @brief   Implementation of strncmp() from "string.h"
     *          Compares two strings upto 'n' chars
     *
     * @param[const char*] str1
     * @param[const char*] str2
     * @param[int] n
     *
     * @return      0 for matched str
     *              -1 else case
    */

    for (int i = 0; i < n; i++) {
        if ((char) *(str1 + i) != (char) *(str2 + i))
            return -1;
    }
    
    return 0;
}

char* str_memcopy(const char* str)
{
    /*
     * @brief   Implementation for strdup() from "string.h"
     *  
     * @desc    Allocated memory to a string ptr 
     *          and copies the value of the previous
     *          string
     *
     * @param[const char*] str  The string whose val is to
     *                          be copied
     *
     * @return                  created string (char*)
     *
    */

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

char* str_cat(char* target, char* str)
{
    /*
     * @brief   Implementation of strcat() from "string.h"
     *          Concatenates a string to target string
     *
     * @param[const char*] target   The string target
     * @param[const char*] str      The string value to cat
     *
     * @return      target string pointer
     *
    */

    char* temp = target;

    while (*temp != '\0')
        temp++;

    while (*str != '\0') {
        *temp = *str;
        str++;
        temp++;
    }

    *temp = '\0';
    return target; 
}

char* str_ncat(char* target, char* str, int n)
{
    /*
     * @brief   Implementation of strncat() from "string.h"
     *          Concatenates a string to target string
     *
     * @param[const char*] target   The string target
     * @param[const char*] str      The string value to cat
     * @param[int] n                count of chars
     *
     * @return      target string pointer
     *
    */

    char* temp = target;

    while (*temp != '\0')
        temp++;

    while (*str != '\0' && n >= 0) {
        *temp = *str;
        str++;
        temp++;

        n--;
    }

    *temp = '\0';
    return target; 
}
