/*
 * myerror.h
 *
 * Copyright (C) 2026 Rishav Das (r1shavd)
 *
 * Contains custom functions which mimics working error handling 
 * library functions, these may be slow and make your code sluggish
 * that's why i haven't added them to auto include by default.
 * Use in case you want complete freedom from strerror() in "string.h"
 *
 * @note    This still depends upon "linux/errno.h" for manual codes
 *          as i didn't wanna do that much hardwork ;/
 **
 * Licensed under GPL License
*/

#ifndef MYERROR_HELPERS_H

#define MYERROR_HELPERS_H 1

#include <linux/errno.h>

/* Older Linux headers do not define these constants.  */
# ifndef ENOTSUP
#  define ENOTSUP		EOPNOTSUPP
# endif

# ifndef ECANCELED
#  define ECANCELED		125
# endif

# ifndef EOWNERDEAD
#  define EOWNERDEAD		130
# endif

#ifndef ENOTRECOVERABLE
#  define ENOTRECOVERABLE	131
# endif

# ifndef ERFKILL
#  define ERFKILL		132
# endif

# ifndef EHWPOISON
#  define EHWPOISON		133
# endif


// Thread-Safe Configuration
#ifndef __cplusplus

#  if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
        
    /* C11 native thread-local storage */
#    define _CUSTOM_TLS _Thread_local
#  elif defined(_MSC_VER)
        
    /* MSVC thread-local storage */
#    define _CUSTOM_TLS __declspec(thread)
#  elif defined(__GNUC__) || defined(__clang__)
        
    /* GCC/Clang thread-local storage */
#    define _CUSTOM_TLS __thread
#  else
        
    /* Fallback for single-threaded or legacy environments */
#    define _CUSTOM_TLS
#  endif

#else

#  if __cplusplus >= 201103L       
    /* C++11 native thread-local storage */
#    define _CUSTOM_TLS thread_local
#  else
        
#    define _CUSTOM_TLS    
#  endif

#endif

// External Linkage Header
extern _CUSTOM_TLS int __custom_errno_storage;

/*
 * Target function returning the address
 * of the thread-local variable
*/
static inline int* __custom_errno_location(void)
{
    return &__custom_errno_storage;
}

// The Core Macro Definition
#undef errno
#define errno (*__custom_errno_location())


char* str_error(int errnum);

#endif  /* MYERROR_HELPERS_H */
