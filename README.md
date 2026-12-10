*This project has been created as part of the 42 curriculum by lensauva.*

# Get Next Line

## Description

**Get Next Line** is a project of the 42 curriculum. The goal is to write a function, `get_next_line()`, that returns **one line at a time** from a file descriptor, so that repeated calls (for example in a loop) read an entire file line by line.

Besides adding a very useful function to the personal toolbox, the project introduces an important C concept: **static variables**, which keep a state alive between two calls of the same function.

Prototype:

```c
char *get_next_line(int fd);
```

Behavior:

- Returns the line that was read, **including the terminating `\n`**, except when the end of the file is reached and the file does not end with a `\n`.
- Returns `NULL` when there is nothing left to read, or when an error occurs.
- Works on regular files as well as on any file descriptor readable with `read()` (standard input, pipes, etc.).
- The size of the `read()` buffer is defined at compile time with `-D BUFFER_SIZE=n`. A default value is defined in the header if the flag is not given.

Constraints followed in this project:

- Written in C, in accordance with the Norm.
- Compiled with `cc` and the flags `-Wall -Wextra -Werror`.
- Allowed external functions: `read`, `malloc`, `free`.
- No `libft`, no `lseek()`, no global variables.
- The file is read progressively: the whole file is never read at once.

### Project parts

| Part | Files | Content |
|---|---|---|
| Mandatory | `get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h` | Reads a line from a single file descriptor, with a static variable keeping the remainder of the last read. |
| Bonus | `get_next_line_bonus.c`, `get_next_line_utils_bonus.c`, `get_next_line_bonus.h` | Same algorithm, using **only one static variable**, and able to handle **several file descriptors at the same time**. |


## Instructions

### Compilation

All the files are at the root of the repository. The project is compiled directly with `cc` (no library is built):

```bash
# Mandatory part
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl

# Bonus part
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```

### Usage

Read a whole file, line by line:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("file.txt", O_RDONLY);
    if (fd < 0)
        return (1);
    line = get_next_line(fd);
    while (line)
    {
        printf("%s", line);
        free(line);
        line = get_next_line(fd);
    }
    close(fd);
    return (0);
}
```

The returned line is allocated with `malloc`: it is up to the caller to `free` it.

### Testing

Test programs are not part of the submission. Cases worth testing:

- Different buffer sizes: `1`, `5`, `42`, `9999`, `10000000`.
- Empty file, file with only `\n`, file without a trailing `\n`, very long lines, many short lines.
- Reading from standard input.
- Several file descriptors read alternately (bonus).
- Memory: `valgrind --leak-check=full ./gnl`.

## Algorithm

### Data structure

The state kept between two calls is the **remainder** of the last `read()`: because `read()` returns `BUFFER_SIZE` bytes at a time, it often goes past the end of the current line and consumes the beginning of the next one. These extra bytes must not be lost.

```c
typedef struct s_memfile
{
    char    buffer[BUFFER_SIZE];   // remainder of the previous read
    size_t  len;                   // number of valid bytes in buffer
}   t_memfile;
```

- **Mandatory part**: a single static `t_memfile` is enough.
- **Bonus part**: a single static array `static t_memfile keep_line[NB_FD_MAX];` (with `NB_FD_MAX = 1024`) is indexed by the file descriptor. Each descriptor therefore owns its own remainder, which allows reading several file descriptors alternately while still using **only one static variable**.

### Steps of a call to `get_next_line(fd)`

1. **Start the line.** A new buffer of `BUFFER_SIZE + 1` bytes is allocated, filled with zeros, and the remainder of `fd` (`keep_line[fd]`) is copied at its beginning. The extra byte guarantees room for the final `'\0'`.
2. **Read until a newline is found.** While there is no `'\n'` among the bytes collected so far:
   - `read()` is called on `fd`. The first call asks for `BUFFER_SIZE - len` bytes (so that the first block is exactly full once the remainder is counted), the following ones ask for `BUFFER_SIZE` bytes.
   - If `read()` returns an error (`-1`), the function stops and returns `NULL`.
   - If `read()` returns 0: the loop stops.
3. **Last line without `'\n'`.** If the loop ended without any `'\n'`, the line is the last one: the remainder is reset, the line is terminated with `'\0'` and returned.
4. **Normal case.** If a `'\n'` was found:
   - everything located **after** the `'\n'` is copied back into `keep_line[fd]` (this is the new remainder) and `len` is updated;
   - the line is cut right after the `'\n'` with a `'\0'` and returned.

### Justification of the choices

- **Reading as little as possible.** The loop stops as soon as a `'\n'` is present in the collected data. The file is never read entirely before being processed, as required by the subject.
- **A fixed-size remainder is always enough.** The `'\n'` is found either in the old remainder (the new remainder is then strictly smaller) or in the last block read, which contains at most `BUFFER_SIZE` bytes (the new remainder is then at most `BUFFER_SIZE - 1` bytes). The remainder therefore always fits in `char buffer[BUFFER_SIZE]`, with no dynamic allocation to manage and nothing to free when the program ends.
- **Dealing with any `BUFFER_SIZE`.** With `BUFFER_SIZE = 1`, the function reads byte by byte: slow because of the many system calls, but correct. With a very large `BUFFER_SIZE`, a single `read()` often gets several lines at once, and the remainder stored in the static variable is reused by the next calls. The algorithm does not depend on the relation between the buffer size and the line size.
- **Cost.** A line of length `L` needs about `L / BUFFER_SIZE` system calls. Since the buffer grows linearly, the copies cost `O(L² / BUFFER_SIZE)` in total in the worst case: `BUFFER_SIZE` is therefore a trade-off between the number of system calls and the memory used.
- **Multiple file descriptors (bonus).** Indexing the static array by `fd` gives a direct, constant-time access to the state of each descriptor, without a linked list to browse or clean. `NB_FD_MAX = 1024` matches the usual default limit of open file descriptors.

## Technical choices

- **Static helpers**: the helpers used by a single file (`ft_strndup`, `ft_memadd`, `ft_memchr`, `get_line`) are declared `static` to limit their scope. The helpers shared between files (`ft_bzero`, `ft_memcpy`, `ft_reset_memfile`) are in `get_next_line_utils(_bonus).c`.
- **Split of the work**: `get_line()` takes care of reading and collecting data until a newline or the end of the file; `get_next_line()` extracts the line and updates the remainder.
- **Error handling**: `read` errors and `malloc` errors both end up as a `NULL` return value (internally, `get_line()` returns `-1` for a read error and `ERROR_MALLOC` for an allocation error).
- **Memory footprint (bonus)**: the static array takes `NB_FD_MAX * (BUFFER_SIZE + sizeof(size_t))` bytes, whatever the number of descriptors actually used. This is the price of the constant-time access by file descriptor.

## Resources

### References

- `man 2 read`, `man 3 malloc`, `man 3 free`
- Kernighan & Ritchie, *The C Programming Language*
- peer to peer
- The 42 Norm

### Use of AI

> - *[writing/proofreading this README]*
