# Print header - Helpers library

This is my implementation for a custom _stdio_ library where I create essentials
like prinft() and defined my own custom functions for logging on console output.

This implementation avoids dependencies on `printf()` and instead performs direct
output using the `write()` system call. Yes, this may clutter a lot of kernel calls
unlike the traditional _printf()_ from _stdio_ lib where all the output data is
merged in a single STDOUT stream and then kernel calls are made. But yes, I made
a relatively smaller source file.

---

## Features

* Custom implementation of `printf()`-like functionality
* Direct system call based output using `write()`
* Thread-safe console output using `pthread_mutex_t`
* ANSI colored log messages for supported terminals
* Automatic fallback to plain symbols on unsupported terminals
* Lightweight and dependency-free formatting engine
* Support for both normal output and structured logging

---

## Supported Format Specifiers

| Specifier | Description    |
| --------- | -------------- |
| `%c`      | Character      |
| `%s`      | String         |
| `%d`      | Signed integer |
| `%i`      | Signed integer |
| `%ld`     | Long integer   |
| `%li`     | Long integer   |
| `%%`      | Literal `%`    |

---

## Public API

### Plain Output

```c
print("Hello %s\n", username);
```

Output:

```text
Hello r1shavd
```

---

### Error Logs

```c
print_error("Failed to open file: %s", filename);
```

Output:

```text
[!] Failed to open file: config.json
```

---

### Success Logs

```c
print_success("Successfully downloaded: %s", filename);
```

Output:

```text
[*] Successfully downloaded: index.html
```

---

### Warning Logs

```c
print_warning("Memory usage crossed threshold");
```

Output:

```text
[!] Memory usage crossed threshold
```

---

### Progress Logs

```c
print_progress("Downloading %s", filename);
```

Output:

```text
[~] Downloading archive.tar.gz
```

---

## ANSI Color Support

The library automatically detects whether ANSI escape sequences are supported by the current output stream.

Color output is disabled when:

* stdout is redirected to a file
* stdout is redirected to a pipe
* `TERM` environment variable is unavailable
* terminal type is reported as `dumb`

Example:

```bash
./program > output.log
```

Result:

```text
[!] Failed to load configuration
```

instead of:

```text
[\033[0;91m!\033[0m] Failed to load configuration
```

---

## Thread Safety

The library provides thread-safe console output using a centralized mutex lock.

Each complete log message is protected as a single critical section, preventing output interleaving between threads.

Example of protected output:

```text
[!] Failed to open socket
[*] Download complete
[~] Waiting for connection
```

instead of:

```text
[!][*] Failed Download
 complete
```

---

## Internal Architecture

The print subsystem follows the workflow below:

```text
print()
print_error()
print_success()
print_warning()
print_progress()
        │
        ▼
_print_internalwrap()
        │
        ├── mutex lock
        │
        ├── plain output
        │      └── _formatted_print()
        │
        └── colored output
               └── _formatted_print_color()
                       ├── _is_tty_color_supported()
                       └── _formatted_print()

                ↓

            _putstr()
                ↓
            _putchar()
                ↓
             write()

                ↓

          mutex unlock
```

---

## Design Philosophy

This project intentionally prioritizes:

* readability
* simplicity
* educational value
* portability
* minimal dependencies

over complete `printf()` compatibility.

The goal is not to replace `glibc printf()`, but to provide a small and understandable implementation suitable for:

* CLI tools
* educational projects
* operating system projects
* bootloaders
* embedded systems
* debugging utilities

---

## Limitations

The following features are intentionally not implemented:

* floating point formatting
* field width specifiers
* precision specifiers
* alignment flags
* hexadecimal formatting
* octal formatting
* pointer formatting
* locale support
* buffered output

---

## Future Improvements

Potential future additions include:

* `%u`
* `%x`
* `%X`
* `%p`
* buffered output support
* file descriptor based output
* configurable log levels
* timestamps
* log file support

---

## License

Licensed under the GNU General Public License (GPL).

See the `LICENSE` file at the project root for details.
