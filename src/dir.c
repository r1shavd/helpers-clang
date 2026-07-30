/*
 * dir.c
 *
 * Copyright (C) 2026 Rishav Das (r1shavd)
 *
 * Contains definitons for helpers/dir.h helper lib
 *
 * Licensed under GPL License
 * See the LICENSE file at project root for details
*/

#define _GNU_SOURCE
#define _DEFAULT_SOURCE

#include "helpers/dir.h"
#include "helpers/basics.h"
#include "helpers/print.h"
#include "helpers/myerror.h"

//#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <sys/stat.h>
#include <limits.h>

// POSIX flags constants for fs operations
#define O_RDONLY        00000000
#define O_DIRECTORY     00020000
#define AT_FDCWD        -100
#define AT_REMOVEDIR    0x200

// Internal system call layer
static long _k_openat(
        int dfd,
        const char *filename,
        int flags,
        int mode)
{
    /*
    * @brief           Raw Linux kernel wrapper for openat() syscall.
    *
    * Opens a file or directory relative to the supplied directory
    * file descriptor using direct kernel invocation.
    *
    * @params[int]     dfd         Base directory file descriptor.
    * @params[str]     filename    Path of the file or directory.
    * @params[int]     flags       File open flags.
    * @params[int]     mode        File permission bits (if required).
    *
    * @return          File descriptor on success.
    *                  Negative kernel error code on failure.
    */

    long ret;

#if defined(__x86_64__)
    __asm__ volatile (
            "movq %1, %%rdi\n\t"
            "movq %2, %%rsi\n\t"
            "movq %3, %%rdx\n\t"
            "movq %4, %%r10\n\t"
            "movq $257, %%rax\n\t"
            "syscall"
            : "=a"(ret)
            : "r"((long) dfd),
              "r"(filename),
              "r"((long) flags),
              "r"((long) mode)
            : "rdi", "rsi", "rdx", "r10",
              "rcx", "r11", "memory");
#elif defined(__aarch64__)
    __asm__ volatile (
            "mov x0, %1\n\t"
            "mov x1, %2\n\t"
            "mov x2, %3\n\t"
            "mov x3, %4\n\t"
            "mov x8, #56\n\t"
            "svc #0"
            : "=r"(ret)
            : "r"((long) dfd),
              "r"(filename),
              "r"((long) flags),
              "r"((long) mode)
            : "x0", "x1", "x2", "x3",
              "x8", "memory");
#endif

    return ret;
}

static long _k_getdents64(
        unsigned int fd,
        struct linux_dirent64 *dirp,
        unsigned int count)
{
    /*
    * @brief           Raw Linux kernel wrapper for getdents64() syscall.
    *
    * Reads directory entries directly from the kernel into the
    * supplied buffer.
    *
    * @params[uint]    fd          Open directory file descriptor.
    * @params[struct]  dirp        Destination buffer for entries.
    * @params[uint]    count       Size of the destination buffer.
    *
    * @return          Number of bytes read.
    *                  Negative kernel error code on failure.
    */

    long ret;

#if defined(__x86_64__)
    __asm__ volatile (
            "movq %1, %%rdi\n\t"
            "movq %2, %%rsi\n\t"
            "movq %3, %%rdx\n\t"
            "movq $217, %%rax\n\t"
            "syscall"
            : "=a"(ret)
            : "r"((long) fd),
              "r"(dirp),
              "r"((long) count)
            : "rdi", "rsi", "rdx",
              "rcx", "r11", "memory");
#elif defined(__aarch64__)
    __asm__ volatile (
            "mov x0, %1\n\t"
            "mov x1, %2\n\t"
            "mov x2, %3\n\t"
            "mov x8, #61\n\t"
            "svc #0"
            : "=r"(ret)
            : "r"((long) fd),
              "r"(dirp),
              "r"((long) count)
            : "x0", "x1", "x2",
              "x8", "memory");
#endif

    return ret;
}

static long _k_unlinkat(
        int dfd,
        const char *pathname,
        int flags)
{
    /*
     * @brief           Raw Linux kernel wrapper for unlinkat() syscall.
     *
     * Removes a file or directory relative to the supplied directory
     * file descriptor.
     *
     * @params[int]     dfd         Base directory file descriptor.
     * @params[str]     pathname    Target file or directory path.
     * @params[int]     flags       Removal flags (e.g. AT_REMOVEDIR).
     *
     * @return          Zero on success.
     *                  Negative kernel error code on failure.
    */

    long ret;

#if defined(__x86_64__)
    __asm__ volatile (
            "movq %1, %%rdi\n\t"
            "movq %2, %%rsi\n\t"
            "movq %3, %%rdx\n\t"
            "movq $263, %%rax\n\t"
            "syscall"
            : "=a"(ret)
            : "r"((long) dfd),
              "r"(pathname),
              "r"((long) flags)
            : "rdi", "rsi", "rdx",
              "rcx", "r11", "memory");
#elif defined(__aarch64__)
    __asm__ volatile (
            "mov x0, %1\n\t"
            "mov x1, %2\n\t"
            "mov x2, %3\n\t"
            "mov x8, #35\n\t"
            "svc #0"
            : "=r"(ret)
            : "r"((long) dfd),
              "r"(pathname),
              "r"((long) flags)
            : "x0", "x1", "x2",
              "x8", "memory");
#endif

    return ret;
}

static long _k_close(unsigned int fd)
{
    /*
     * @brief           Raw Linux kernel wrapper for close() syscall.
     *
     * Closes an open file descriptor through a direct kernel call.
     *
     * @params[uint]    fd          File descriptor to close.
     *
     * @return          Zero on success.
     *                  Negative kernel error code on failure.
    */

    long ret;

#if defined(__x86_64__)
    __asm__ volatile (
            "movq %1, %%rdi\n\t"
            "movq $3, %%rax\n\t"
            "syscall"
            : "=a"(ret)
            : "r"((long) fd)
            : "rdi", "rcx", "r11",
              "memory");
#elif defined(__aarch64__)
    __asm__ volatile (
            "mov x0, %1\n\t"
            "mov x8, #57\n\t"
            "svc #0"
            : "=r"(ret)
            : "r"((long) fd)
            : "x0", "x8", "memory");
#endif

    return ret;
}

/* --- RECURSIVE ENGINE LAYER --- */

static int _dir_rec_purge(const char *path)
{
    /*
     * @brief           Recursively removes a directory tree.
     *
     * Traverses the supplied directory using raw kernel calls,
     * recursively deletes nested directories and files, and
     * finally removes the parent directory itself.
     *
     * @params[str]     path        Directory path to remove.
     *
     * @return          Zero on success.
     *                  Negative kernel error code on failure.
     *
     * @note            Internal recursive helper used by dir_remove().
    */

    long fd = _k_openat(AT_FDCWD, path, O_RDONLY | O_DIRECTORY, 0);
    if (fd < 0) {
        return (int) fd;
    }

    __attribute__((aligned(16))) static char raw_buffer[TREE_BUF_SIZE];
    long nread;

    while (1) {
        nread = _k_getdents64(
                (unsigned int) fd,
                (struct linux_dirent64*) raw_buffer,
                TREE_BUF_SIZE
                );
        if (nread <= 0)
            break;

        for (long bpos = 0; bpos < nread;) {
            struct linux_dirent64 *d = (struct linux_dirent64*) (raw_buffer + bpos);

            // Skip "." and ".." recursive paths
            if (strcompare(d->d_name, ".") != 0 &&
                    strcompare(d->d_name, "..") != 0) {

                char nested_path[4096];
                snprint(
                        nested_path,
                        sizeof(nested_path),
                        "%s/%s", path, d->d_name
                        );

                if (d->d_type == DT_DIR) {
                    // Diving into nested folder struct

                    int res = _dir_rec_purge(nested_path);
                    if (res < 0) {
                        _k_close(fd);
                        return res;
                    }
                } else {
                    // if standard file asset entry found
                    // then, unlink immediately

                    long unl_res = _k_unlinkat(AT_FDCWD, nested_path, 0);
                    if (unl_res < 0) {
                        _k_close(fd);
                        return (int) unl_res;
                    }
                }
            }
            // memory pointer parsing boundary via entry size
            bpos += d->d_reclen;
        }
    }
    _k_close(fd);

    // Cleaning else of core dir
    long final_rm = _k_unlinkat(AT_FDCWD, path, AT_REMOVEDIR);
    return (int) final_rm;
}

/* --- EXPORTED PUBLIC INTERFACE ENTRYPOINT --- */

#define DIR_RM_SUCCESS       0
#define DIR_RM_NOT_FOUND    -1
#define DIR_RM_NOT_A_DIR    -2
#define DIR_RM_ACCESS_DENID -3
#define DIR_RM_UNKNOWN_ERR  -4

int dir_remove(const char* path)
{
    /*
     * @brief           Removes a directory and all of its contents.
     *
     * Public interface for recursively deleting an entire directory
     * tree. Converts raw Linux kernel error codes into library-
     * specific return values.
     *
     * @params[str]     path        Directory path to remove.
     *
     * @return          DIR_RM_SUCCESS on success.
     *                  Library-defined error code on failure.
     *
     * @note            Uses the internal recursive deletion engine.
    */

    if (!path)
        return DIR_RM_UNKNOWN_ERR;

    int result = _dir_rec_purge(path);

    if (result == 0) {
        return DIR_RM_SUCCESS;
    }

    // RAW GNU/Linux -ve registers --> custom clean lib states
    int err = -result;
    switch (err) {
        case 2:   // ENOENT
            return DIR_RM_NOT_FOUND;
        case 20:  // ENOTDIR
            return DIR_RM_NOT_A_DIR;
        case 13:  // EACCES
        case 1:   // EPERM
            return DIR_RM_ACCESS_DENID;
        default:
            return DIR_RM_UNKNOWN_ERR;
    }
}

struct DirEntry* dir_getitems(
        const char* dir_path,
        int* list_count
        )
{
    /*
     * @brief           Reads elements of single dir via raw kernel calls
     *
     * @params[str]     Path for the dir to parse items
     * @params[size_t]  Size counter for dir item list
     *
     * @return          dynamically allocated array of dir items in
     *                  struct DirEntry* type
     *
     * @note            Returns NULL on failure
     */

    *list_count = 0;

    // Kernel call, read directory
    long fd = _k_openat(
            AT_FDCWD,
            dir_path,
            O_RDONLY | O_DIRECTORY, 0
            );
    
    if (fd < 0) {
        errno = (int) (-fd);
        return NULL;
    }

    char* buf = malloc(BUF_SIZE);
    if (!buf) {
        _k_close((unsigned int) fd);
        errno = ENOMEM;
        return NULL;
    }

    // Extracting directory raw entry streams straight out of FS 
    long nread = _k_getdents64(
            (unsigned int) fd,
            (struct linux_dirent64*) buf,
            BUF_SIZE
            );
    _k_close((unsigned int) fd);

    if (nread <= 0) {
        free(buf);
        
        if (nread < 0)
            errno = (int) (-nread);

        return NULL;
    }

    int count = 0;
    int capacity = 64;
    struct DirEntry* elements = malloc(sizeof(struct DirEntry) * capacity);

    if (!elements) {
        free(buf);
        return NULL;
    }

    long bpos = 0;

    // Processing the dynamic-length records inside the raw byte array
    while (bpos < nread) {
        struct linux_dirent64* d = (struct linux_dirent64*) (buf + bpos);

        if (d->d_reclen == 0)
            break;

        // F out structural loops '.' and '..'
        if (!(d->d_name[0] == '.' &&
                    (d->d_name[1] == '\0' ||
                     (d->d_name[1] == '.' &&
                      d->d_name[2] == '\0')))) {

            // expanding dest elements array block by 1 entry slot
            if (count >= capacity) {
                capacity *= 2;
                struct DirEntry *temp = realloc(elements,
                        sizeof(struct DirEntry) * capacity);

                if (!temp) {

                    for (int i = 0; i < count; i++)
                        free(elements[i].name);

                    free(elements);
                    free(buf);

                    return NULL;
                }

                elements = temp;
            }

            // saved item
            elements[count].name = str_duplicate(d->d_name);
            elements[count].type = d->d_type;
            elements[count].inode = d->d_ino;
            count++;
        }

        // Advance byte position ptr by the unique record byte step size
        bpos += d->d_reclen;
    }

    free(buf);

    struct DirEntry* temp = realloc(elements, sizeof(struct DirEntry) * count);
    if (temp)
        elements = temp;

    // updated return list counter
    *list_count = count;
    return elements;
}

void dir_printtree(
        const char* base_path,
        int level,
        unsigned long long prefix_mask)
{
    /**
    * @brief       Prints a raw directory tree structure to the STDOUT stream.
    *              Recursively traverses directories to create a visual tree, 
    *              similar to the GNU/Linux `tree` command.
    *
    * @details     This function uses native kernel calls to iterate through
    *               the filesystem. It tracks the current recursion depth and
    *               uses a bitmask to dynamically draw branch connectors
    *               (│, ├──, and └──) based on parent directory states.
    * 
    * @note        For the initial top-level call, the `level` should
    *              be set to `0` and `prefix_mask` should be initialized
    *              to `0ULL`.
    *
    * @param[in]   base_path   The path of the directory to be parsed.
    *                           Can be a relative (e.g., ".") or absolute
    *                           path.
    * @param[in]   level       The current depth of recursion.
    *                           Used to calculate  indentation spacing.
    *                           (Pass 0 on first call).
    * @param[in]   prefix_mask A 64-bit unsigned integer bitmask used to
    *                           determine whether to draw a vertical
    *                           connector or a blank space at each parent
    *                           level. (Pass 0ULL on first call).
    * 
    * @return      void        This function does not return a value.
    */

    int list_count = 0;

    struct DirEntry* entries = dir_getitems(base_path, &list_count);

    if (!entries || list_count == 0) {
        print_error("%s", str_error(errno));
        return;
    }

    for (int i = 0; i < list_count; i++) {

        int is_last = (i == list_count - 1);

        // Skipping hidden dirs and files
        if (entries[i].name[0] == '.')
            continue;

        for (int j = 0; j < level; j++) {
            print("%s", (prefix_mask & (1ULL << j)) ? "│   " : "    ");
        }

        if (entries[i].type == DT_DIR) {

            if (is_last) {
                print("└── [%s]\n", entries[i].name);
            } else {
                print("├── [%s]\n", entries[i].name);
            }

            char path[PATH_MAX];
            snprint(path, sizeof(path), "%s/%s",
                    base_path,
                    entries[i].name);
            

            /*
             Push vertical line only when current directory
             has more siblings below it
            */
            unsigned long long new_mask = prefix_mask;

            if (!is_last)
                new_mask |= (1ULL << level);

            dir_printtree(path, level + 1, new_mask);

        } else if (entries[i].type == DT_REG) {

            if (is_last) {
                print("└── %s\n", entries[i].name);
            } else {
                print("├── %s\n", entries[i].name);
            }
        }

        free(entries[i].name);
    }

    free(entries);
}
