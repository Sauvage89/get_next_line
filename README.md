*This project has been created as part of the 42 curriculum by lensauva.*

# get_next_line

---
## Description

`get_next_line` is a C function that reads a file descriptor **one line at a time**. Each call to `get_next_line(fd)` returns the next line found in `fd`, including the trailing `\n` when there is one. When there is nothing left to read, or when an error occurs, it returns `NULL`.

```c
char	*get_next_line(int fd);
```

The goal of the project is to learn about:

- file descriptors and the `read()` system call,
- `static` variables and keeping state between two calls,
- dynamic memory management (`malloc` / `free`) and avoiding leaks,
- handling an arbitrary `BUFFER_SIZE`, chosen at compile time.
- Efficiently processing large files while maintaining good performance and low execution time.

The project also has a **bonus** part: the function can handle several file descriptors at the same time, without losing the reading position of each one.

### Allowed functions

`read`, `malloc`, `free`. All other helpers (`ft_memcpy`, `ft_memchr`, ...) are re-implemented in the utils files.

### Files

| File | Role |
| --- | --- |
| `get_next_line.c` | Main function and its static helpers |
| `get_next_line_utils.c` | `ft_memcpy`, `ft_memchr`, and the growable buffer helpers |
| `get_next_line.h` | Header, `BUFFER_SIZE` default, structures and prototypes |
| `get_next_line_bonus.c` | Bonus: multiple file descriptors |
| `get_next_line_utils_bonus.c` | Bonus utils |
| `get_next_line_bonus.h` | Bonus header (adds `NB_MAX_FD`) |


---
## Instructions

### Compilation

The size of the read buffer is set with the `BUFFER_SIZE` macro. If it is not defined, it defaults to `100`.

```sh
# Mandatory part
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
	get_next_line.c get_next_line_utils.c main.c -o gnl

# Bonus part
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
	get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```

### Usage

Include the header, call `get_next_line` in a loop until it returns `NULL`, and **free every returned line**.

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

int	main()
{
	int		fd;
	char	*line;

	fd = open("name_file", O_RDONLY);
	if (fd < 0)
		return (1);
	line = (char *)0x42;
	while (line != NULL)
	{
		line = get_next_line(fd);
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```

For the bonus, include `get_next_line_bonus.h` instead. Several file descriptors can then be read in an interleaved way:

```c
line1 = get_next_line(fd1);
line2 = get_next_line(fd2);
line1 = get_next_line(fd1); /* continues where fd1 stopped */
```

### Return value

| Situation | Return value |
| --- | --- |
| A line was read | The line, ending with `\n` (except possibly for the last line of a file) |
| End of file reached, nothing left | `NULL` |
| `read` or `malloc` error | `NULL` |
| Invalid `fd` (bonus: `fd < 0` or `fd >= 1024`) | `NULL` |

## Algorithm

The implementation relies on two structures:

- **`t_strstatic`**: a fixed-size buffer of `BUFFER_SIZE` bytes. It is the `static` variable that survives between calls and stores the *leftover* data that was read after the newline of the previous line.
- **`t_stralloc`**: a heap-allocated, growable buffer used as a working area during one call.

Each call to `get_next_line` goes through the following steps:

1. **Initialisation**: a working buffer of `1024 + BUFFER_SIZE` bytes is allocated and the leftover of the previous call is copied into it.
2. **Reading**: `read` is called with `BUFFER_SIZE` bytes, writing directly at the end of the working buffer, until a `\n` is found in the freshly read data or until EOF. Only the newly read bytes are scanned for `\n`, so data is never scanned twice.
3. **Growth**: when the working buffer is about to be full, its capacity is **doubled** (`stralloc_realloc`), which keeps the number of reallocations logarithmic for very long lines.
4. **Extraction** (`bufferalloc`): the line, from the beginning of the working buffer up to and including the first `\n`, is copied into a new string of exact size.
5. **Saving the rest** (`keep_next_line`): everything located after the `\n` is copied into the static buffer, ready for the next call.
6. **Cleanup**: the working buffer is freed. An empty result is converted to `NULL`, which signals the end of the file.

If an error occurs, the static buffer for that file descriptor is reset and all temporary memory is freed.

### Bonus: multiple file descriptors

The static variable becomes an array of `NB_MAX_FD` (1024) `t_strstatic`, one per file descriptor, indexed by `fd`. Each descriptor therefore keeps its own leftover, and reads on different descriptors never interfere with each other.

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`
- peer to peer
- *The C Programming Language*, Kernighan & Ritchie: static storage duration and pointers
- [Beej's Guide to C Programming](https://beej.us/guide/bgc/): memory management and strings
- [42 Docs](https://harm-smits.github.io/42docs/): community documentation for 42 projects
- The `get_next_line` subject of the 42 curriculum

### Use of AI

AI (Claude, by Anthropic) was used only to help write and format this `README.md` from the source code.
