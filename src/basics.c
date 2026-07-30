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

size_t str_len(const char* str)
{
    /*
     * @brief   Implementation of "strlen()" from "string.h"
     *
     * @params[const char*] str
     *
     * @return  Length of string (int)
    */

    size_t len = 0;
    
    while (str[len] != '\0')
    {
        len++;
    }
    
    return len;
}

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

char* str_duplicate(const char* str)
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

void* memcopy(
        void* dest,
        const void* src,
        unsigned long n)
{
    /*
     * @brief   Implementation of "memcopy()" from "string.h"
     *
     * @desc    Copies "n" bytes from a given src to destination
     *          address
     *
     * @params dest
     * @params src
     * @params[size_t] n        Count of bytes to copy
     *
    */

    char *d = (char *)dest;
    const char *s = (const char *)src;
    while (n--) *d++ = *s++;
    return dest;
}

char* str_ncopy(
        char* dest,
        const char* src,
        size_t n)
{
    /*
     * @brief   Implementation of "str_ncpy()" from "string.h"
     *
     * @params[char*] dest
     * @params[const char*] src
     * @params[size_t] n
     *
     * @return  Resultant dest char pointer
     * 
    */

    char *tmp = dest; 

    while (n > 0 && *src != '\0')
    {
        *dest++ = *src++;
        n--;
    }

    while (n > 0)
    {
        *dest++ = '\0';
        n--;
    }

    return tmp;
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

static int is_delimiter(char c, const char* delimiter)
{
    /*
     * @brief   Helper for "str_token()" to check if a
     *          char matches any delimiter or not
     *
     * @params[char c]      Char which is being iterated
     * @params[const char*] delimiter
     *
     * @return  1 in case match
     *          0 else case
    */

    while (*delimiter != '\0')
    {
        if (c == *delimiter)
            return 1;
        delimiter++;
    }

    return 0;
}

char* str_token(char* str, const char* delimiter)
{
    /*
     * @brief   Implementation of "strtok()" from "string.h"
     *
     * @params[char*] str
     * @params[const char*] delimiter
     *
     * @return  the char* token
    */

    static char *next_token = NULL;

    if (str != NULL)
        next_token = str;

    if (next_token == NULL || *next_token == '\0')
        return NULL;
    
    while (*next_token != '\0' && is_delimiter(*next_token, delimiter))
        next_token++;

    if (*next_token == '\0')
        return NULL;

    char *token_start = next_token;

    while (*next_token != '\0')
    {
        if (is_delimiter(*next_token, delimiter))
        {
            // Cut the string here by placing a null-terminator
            *next_token = '\0';
            
            // Move tracker past the current null-terminator for the next call
            next_token++;
            return token_start;
        }
        next_token++;
    }

    return token_start;
}

char* str_token_r(
        char* str,
        const char* delimiter,
        char** saveptr)
{
    /*
     * @brief   Implementation of "strtok_r()"
     *          from "string.h"
     *
     * @params[char*] str
     * @params[const char*] delimiter
     * @params[char**] saveptr      -> safety check ptr
     *
     * @return  the tokens
    */

    if (saveptr == NULL)
        return NULL;

    char *next_token;

    // If a new string is passed, start from the beginning of it
    // Otherwise, resume from where the saveptr left off
    if (str != NULL)
        next_token = str;
    else
        next_token = *saveptr;

    // CASE -> no token found
    if (next_token == NULL || *next_token == '\0')
    {
        *saveptr = NULL;
        return NULL;
    }

    // CASE -> skipped delims, got good token
    while (*next_token != '\0' && is_delimiter(*next_token, delimiter))
    {
        next_token++;
    }

    // CASE -> skipped delims, got end '\0'
    if (*next_token == '\0')
    {
        *saveptr = next_token;
        return NULL;
    }

    char *token_start = next_token;

    // Finding the next token
    while (*next_token != '\0') {
        if (is_delimiter(*next_token, delimiter))
        {
            // Cut the str here via null-terminator
            *next_token = '\0';
            
            // Store the position
            *saveptr = next_token + 1;
            return token_start;
        }
        next_token++;
    }

    *saveptr = next_token;
    return token_start;
}

char* str_chr(const char* str, int ch)
{
    /*
     * @brief   Implementation of "strchr()" from "string.h"
     *
     * @params[const char*] str
     * @params[int] ch
     *
     * @return  Pointer to item in string
     *          "NULL" in error case
    */

    char c = (char) ch;

    while (*str != '\0')
    {
        if (*str == c)
            return (char *)str; 
        str++;
    }

    if (c == '\0')
        return (char*) str;

    return NULL;
}
