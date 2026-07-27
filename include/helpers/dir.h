/*
 * dir.h
 *
 * Copyright (C) 2026 Rishav Das (r1shavd)
 *
 * This header contains useful functions requried for doing directory
 * operations on GNU/Linux via native kernel calls. This is my personal
 * implementation to learn and make it a bit customized as per I want.
 *
 * Licensed under GPL License
*/

#ifndef DIR_HELPERS_H

#define DIR_HELPERS_H 1

struct linux_dirent64 {
    // Kernel's directory entry structure for getdents64
 
    unsigned long long d_ino;    // 64-bit inode number
    long long          d_off;    // 64-bit offset to next structure
    unsigned short     d_reclen; // Size of this entire entry
    unsigned char      d_type;   // File type (DT_REG, DT_DIR, etc.)
    char               d_name[]; // Null-terminated filename
} __attribute__((packed));

// Standard GNU/Linux kernel directory macros
#ifndef DT_DIR    // type: directory
#define DT_DIR 4
#endif

#ifndef DT_REG    // type: regular file
#define DT_REG 8
#endif

#define TREE_BUF_SIZE 1024 * 1024   /* 1MB buffer (dir tree raw) */

struct DirEntry {
    // Custom data struct to save entries for directory items

    char *name;
    unsigned char type; // 4 = DIR (DT_DIR)
                        // 8 = FILE (DT_REG)
                        // 10 = LINK (DT_LNK)
    unsigned long long inode;
};

#define BUF_SIZE (1024 * 256)    /* 256KB raw buffer size */

int dir_remove(const char* path);

struct DirEntry* dir_getitems(
        const char* dir_path,
        int* list_count
        );

void dir_printtree(
        const char* base_path,
        int level,
        unsigned long long prefix_mask
        );

#endif    /* DIR_HELPERS_H */
