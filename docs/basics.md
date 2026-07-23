# Basics header - Helpers library

This module contains small reusable helper functions that are frequently used
throughout the Helpers library and other projects.

Most functions are intentionally lightweight and focus on common string
operations without introducing unnecessary dependencies.

As the library grows, some of these utilities may eventually be separated into
their own dedicated modules.

---

## Features

* Simple string comparison
* Dynamic string duplication
* Lightweight implementation
* Minimal dependencies
* Reusable across all Helpers modules

---

## Public API

### Compare Strings

```c
if (strcompare(str1, str2) == 0) {
    print_success("Strings match");
}
```

Returns:

```text
0  -> strings are equal
!=0 -> strings differ
```

---

### Duplicate String

```c
char *copy = str_memcopy(original);
```

Example:

```c
char *name = str_memcopy("helpers");
```

The returned memory is dynamically allocated and must be released by the caller.

```c
free(name);
```

---

## Internal Usage

Several components of the Helpers library depend on this module.

For example, the directory subsystem duplicates filenames before returning them
to the caller.

```text
dir_getitems()
        │
        ▼
str_memcopy()
```

---

## Memory Management

Functions returning dynamically allocated memory transfer ownership to the
caller.

Failure to release allocated memory will result in memory leaks.

---

## Design Philosophy

The Basics module exists to avoid repeatedly rewriting common utility
functions throughout different projects.

The focus is on:

* simplicity
* readability
* portability
* educational value

rather than providing a complete replacement for the C standard library.

---

## Limitations

Current functionality is intentionally small.

It currently provides only:

* string comparison
* string duplication

---

## Future Improvements

Potential additions include:

* string length
* string copy
* string concatenation
* memory comparison
* memory copy
* character classification
* integer parsing
* utility macros

---

## License

Licensed under the GNU General Public License (GPL).

See the `LICENSE` file at the project root for details.
