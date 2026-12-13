*This project has been created as part of the 42 curriculum by aherradi.*

# get_next_line

## Description

`get_next_line` is a C function that reads and returns one line at a time from a given file descriptor:

```c
char *get_next_line(int fd);
```

Repeated calls to `get_next_line()` let you read through a file or standard input line by line until EOF. Each returned string ends with `\n`, unless the end of the file is reached and the file does not end with a newline. When there is nothing left to read or an error occurs, it returns `NULL`.

- **Mandatory** (`get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h`): handles a single file descriptor using one `static` pointer.
- **Bonus** (`get_next_line_bonus.c`, `get_next_line_utils_bonus.c`, `get_next_line_bonus.h`): manages multiple file descriptors at the same time using a single `static` array of pointers.

## Algorithm

1. **Check leftovers first:** Before calling `read()`, `get_next_line()` scans the static buffer with `ft_strchr()` for `\n`. If a newline is already sitting there from a previous read, `ft_result()` splits the buffer right after `\n`, updates the static buffer with the remaining characters, and returns the line immediately.
2. **Read in chunks:** If no `\n` is found yet, `check_and_alloc()` validates `fd` and `BUFFER_SIZE` and allocates a temporary buffer of `BUFFER_SIZE + 1` bytes. A loop calls `read(fd, var.buf, BUFFER_SIZE)`, null-terminates the chunk, and appends it to the static buffer via `ft_strjoin()` (freeing the old buffer as it grows) until either `\n` appears or `read()` returns `0` (EOF) or `-1` (error).
3. **Return and clean up:**
   - If a `\n` was found, `ft_result()` slices out the line (including `\n`) with `ft_substr()`, keeps the tail in the static buffer (or sets it to `NULL` if empty), and frees the temporary read buffer.
   - If `read()` hits EOF (`0`), whatever is left in the static buffer is duplicated and returned, and all buffers are freed and reset to `NULL`.
   - On invalid inputs or `read()`/`malloc()` errors, allocated memory is freed, the static pointer is reset to `NULL`, and `NULL` is returned.

## Instructions

Compile the mandatory or bonus files with your `main.c` (42 is used as an example) :

**Mandatory:**
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
./a.out
```
include the header file in `main.c` :
```c
#include "get_next_line.h"
```

**Bonus:**
```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
./a.out
```
include the header file in `main.c` :
```c
#include "get_next_line_bonus.h"
```

## Resources

- Linux manual pages : `man 2 read`.
- 42 `get_next_line` subject PDF.
- Discussions with my peers
- https://suspectedoceano.notion.site/get_next_line-b3fa44d60dc24817bfd6a642183a93a0

### Use of AI

AI was used to help me learn new concepts, such as:
- Static variables
- Memory layout
- Linux architecture
- File descriptors and kernel file tables
