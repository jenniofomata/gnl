*This project has been created as part of the 42 curriculum by jenofoma.*

# get_next_line

## Description

`get_next_line` is a C function that reads a file descriptor **one line at a
time**:

```c
char	*get_next_line(int fd);
```

Each call returns the next line from `fd`, including its terminating `\n`. The
last line of a file that does not end with `\n` is returned without one. When
there is nothing left to read, or when an error occurs, the function returns
`NULL`.

It works on regular files and on standard input (fd `0`), including pipes, where
data can arrive in small pieces.

The main idea of the project is the **static variable**: a variable that keeps
its value between calls. `read()` has no notion of lines, so it often returns
more than one line at once. The characters that belong to the next line have to
be kept somewhere until the next call, and a static variable is where they are
kept.

Each returned line is allocated with `malloc`. The caller must `free` it.

## Instructions

### Files

| File | Contents |
|---|---|
| `get_next_line.c` | `get_next_line()` and its three internal steps |
| `get_next_line_utils.c` | string helpers (`ft_strlen`, `ft_strchr`, `ft_strjoin`, `ft_substr`) |
| `get_next_line.h` | prototypes and the default `BUFFER_SIZE` |

### Compilation

There is no Makefile; the files are compiled together with your own `main`:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
```

`BUFFER_SIZE` is the number of bytes asked from `read()` each time. It can be
any positive value (`1`, `42`, `10000000`, ...). If the `-D BUFFER_SIZE` flag is
left out, the header sets a default of `42`:

```c
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif
```

### Usage

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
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

To read from standard input, pass `0` as the file descriptor.

## Algorithm

### The two buffers

| Name | Lifetime | Role |
|---|---|---|
| `temp_hold` | one call | receives the bytes from a single `read()` |
| `holding_area` | between calls (`static`) | characters already read but not yet returned |

### What one call does

`get_next_line()` runs three steps:

1. **`read_until_line`** — as long as `holding_area` contains no `\n`, read
   `BUFFER_SIZE` bytes into `temp_hold`, close them with `'\0'` (because
   `read()` does not), and append them to `holding_area`. Stop when a `\n`
   appears, or when `read()` returns `0` (end of file) or `-1` (error).
   If `holding_area` already contains a `\n` from a previous call, nothing is
   read at all.
2. **`extract_line`** — copy everything from the start of `holding_area` up to
   and including the first `\n` into a new string. That string is the returned
   line. If there is no `\n` (end of file), the whole of `holding_area` is the
   last line.
3. **`keep_rest`** — keep only what comes after the `\n`, in a new, smaller
   string, and free the old one. If nothing comes after it, `holding_area`
   becomes `NULL`.

### Example

File `"ab\ncd\nef"` read with `BUFFER_SIZE = 4`:

| Call | `holding_area` at start | `read()` gives | Returned | `holding_area` after |
|---|---|---|---|---|
| 1 | `NULL` | `"ab\nc"` | `"ab\n"` | `"c"` |
| 2 | `"c"` | `"d\nef"` | `"cd\n"` | `"ef"` |
| 3 | `"ef"` | `0` (end of file) | `"ef"` | `NULL` |
| 4 | `NULL` | `0` | `NULL` | `NULL` |

With `BUFFER_SIZE = 1` the returned lines are the same, but each call needs
several reads. With `BUFFER_SIZE = 100` the first read gets the whole file and
the second call needs no read at all. The buffer size changes *how* the lines
are collected, never *which* lines are returned.

### Growing and shrinking `holding_area`

A block from `malloc` cannot grow or be partly freed, so both changes build a
new block:

- **growing** (`ft_strjoin`): allocate a block big enough for `holding_area` +
  `temp_hold` + `'\0'`, copy both into it, free the old `holding_area`;
- **shrinking** (`keep_rest`): allocate a block for the characters after the
  `\n`, copy them, free the old `holding_area`.

`ft_strlen`, `ft_strchr` and `ft_strjoin` treat a `NULL` `holding_area` as an
empty string, so the first call needs no special case.

### Error handling and memory

- `fd < 0` or `BUFFER_SIZE <= 0` → return `NULL` immediately.
- `read()` returns `-1` → free `holding_area`, return `NULL`.
- A `malloc` fails while reading or cutting the line → free `holding_area`,
  return `NULL`. If it fails in `keep_rest`, the line is still returned but
  the leftover characters are dropped. Nothing leaks and nothing crashes in
  either case.
- When `holding_area` is freed it is also set to `NULL`, so the next call never
  uses freed memory.
- `temp_hold` is allocated with `malloc` instead of being a local array: a local
  array lives on the stack (about 8 MB), so `BUFFER_SIZE = 10000000` would
  overflow it.

### Why this algorithm

- **It reads as little as possible**, as the subject asks: reading stops as soon
  as a full line is available, and never reads the whole file in advance.
- **It needs only one static variable** (`holding_area`), and no global
  variables, which are forbidden.
- **It works for every `BUFFER_SIZE`** and for every kind of file descriptor,
  because it never assumes how many bytes `read()` returns.
- **It is simple to follow and to verify**: each of the three steps has one job,
  and every allocation has a clear owner.

**Trade-off.** Each time new bytes arrive, the whole of `holding_area` is copied
into a new block. For a very long line read with a very small `BUFFER_SIZE`, or a
large file read with a very large `BUFFER_SIZE`, this copying grows with the
square of the length, so those cases are correct but slow. A faster design keeps
spare room at the end of `holding_area` (doubling it when full) and remembers
its length, which needs a `struct`. I kept the simpler version because it is
correct for every case and much easier to reason about.

### Testing

- `cmp` between the output of a test `main` and the original file, for
  `BUFFER_SIZE` 1, 2, 42, 9999 and 10000000, on files with empty lines, no final
  `\n`, very long lines, and on standard input through a pipe.
- Invalid file descriptors (`42`, `-1`), a closed file descriptor, and a
  directory (where `read()` fails): all return `NULL`.
- `valgrind --leak-check=full` and `-fsanitize=address` for leaks.
- [Tripouille's gnlTester](https://github.com/Tripouille/gnlTester).

## Resources

- [`read(2)` manual page](https://man7.org/linux/man-pages/man2/read.2.html)
- [`open(2)` manual page](https://man7.org/linux/man-pages/man2/open.2.html)
- [`malloc(3)` manual page](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [Storage duration and `static` in C (cppreference)](https://en.cppreference.com/w/c/language/storage_duration)
- [Valgrind quick start](https://valgrind.org/docs/manual/quick-start.html)
- [Understanding Linuxs File Descriptors, A Deep Dive](https://dev.to/sebastianmarines/understanding-linuxs-file-descriptors-a-deep-dive-into-21-and-redirection-4g5h)
- [File Handling in C](https://www.freecodecamp.org/news/file-handling-in-c-how-to-open-close-and-write-to-files/)
- [File Descriptors](https://42-cursus.gitbook.io/guide/useful-tools/file-descriptors-fd)
- [Input Output System Calls in C](https://www.geeksforgeeks.org/c/input-output-system-calls-c-create-open-close-read-write/)

### How AI was used
AI was used in this project as a tutor and reviewer:
	- Explaining concepts
	- Reviewing my code
	- Finding an running testers (gnlTester, valgrind)
	- Drafting this README
