# Directory header - Helpers library

This module provides a small collection of directory manipulation utilities
implemented using native GNU/Linux kernel system calls instead of the standard
C library.

The primary goal of this implementation is educational—to understand Linux
filesystem internals while exposing a lightweight API that can be reused across
different projects.

Unlike implementations built on top of `opendir()`, `readdir()` and
`closedir()`, this module directly communicates with the kernel through
`openat()`, `getdents64()`, `unlinkat()` and `close()`.

---

## Features

* Native Linux kernel syscall implementation
* Directory tree printing similar to the GNU/Linux `tree` utility
* Recursive directory deletion
* Retrieve directory contents into a dynamically allocated array
* Lightweight custom directory entry abstraction
* No dependency on POSIX directory stream functions

---

## Public API

### Read Directory Items

```c
int count;

struct DirEntry *entries = dir_getitems(".", &count);
```

Each entry contains:

* filename
* inode number
* file type

Example:

```text
README.md
src
include
Makefile
```

---

### Print Directory Tree

```c
dir_printtree(".", 0, 0ULL);
```

Example:

```text
├── README.md
├── include
│   ├── helpers.h
│   └── print.h
└── src
    ├── basics.c
    └── dir.c
```

---

### Remove Directory Recursively

```c
int status = dir_remove("./old_project");
```

The function recursively removes all files and nested directories before deleting
the supplied directory itself.

---

## DirEntry Structure

Each directory item is represented by the following structure.

```c
struct DirEntry {
    char *name;
    unsigned char type;
    unsigned long long inode;
};
```

The `type` field stores the standard Linux directory type returned by
`getdents64()`.

Common values include:

| Value | Meaning |
|------:|---------|
| 4 | Directory (`DT_DIR`) |
| 8 | Regular file (`DT_REG`) |
| 10 | Symbolic link (`DT_LNK`) |

---

## Internal Architecture

The directory subsystem follows the workflow below.

```text
dir_printtree()
        │
        ▼
dir_getitems()
        │
        ▼
openat()
        │
        ▼
getdents64()
        │
        ▼
Create DirEntry array
        │
        ▼
Recursive traversal
```

Recursive deletion follows a similar path.

```text
dir_remove()
        │
        ▼
_dir_rec_purge()
        │
        ▼
openat()
        │
        ▼
getdents64()
        │
        ▼
unlinkat()
        │
        ▼
close()
```

---

## Memory Management

`dir_getitems()` dynamically allocates memory for both the returned array and
every filename stored inside it.

The caller is responsible for releasing all allocated memory.

Example:

```c
for (int i = 0; i < count; i++)
    free(entries[i].name);

free(entries);
```

---

## Design Philosophy

This implementation intentionally emphasizes:

* educational value
* understanding Linux kernel interfaces
* small reusable APIs
* minimal dependencies
* readable source code

instead of providing a complete replacement for the POSIX directory API.

---

## Limitations

Current limitations include:

* GNU/Linux only
* Uses Linux-specific `getdents64()`
* No directory sorting
* No file metadata retrieval
* No symbolic link resolution
* No filtering callbacks

---

## Future Improvements

Potential future additions include:

* file size information
* permissions
* owner and group lookup
* recursive directory iterator
* directory copy utilities
* filesystem statistics
* configurable sorting

---

## License

Licensed under the GNU General Public License (GPL).

See the `LICENSE` file at the project root for details.
