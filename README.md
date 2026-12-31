*This project has been created as part of the 42 curriculum by mghanmiy.*

# get_next_line

## Description

`get_next_line` is a function that reads a text stream one line at a time. It accepts a file descriptor, reads from it as needed, and returns the next line including its newline character when one exists.

The function keeps unread data between calls by using a static stash. This allows the project to read files, standard input, and other readable file descriptors reliably, even when `BUFFER_SIZE` is different from the number of characters in a line.

The public declaration is available in [`get_next_line.h`](./get_next_line.h).

## Features

- Reads and returns one line per call
- Supports regular files and standard input
- Preserves remaining data after a newline
- Supports configurable read sizes through `BUFFER_SIZE`
- Handles final lines that do not end with a newline
- Returns `NULL` on end of file, invalid descriptors, or read errors

## Instructions

### Build

Compile the implementation and helper files for use in a C program:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
    get_next_line.c get_next_line_utils.c -o gnl
```

If `BUFFER_SIZE` is omitted, the default value is `42`.

Test the implementation with the provided example:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
    get_next_line.c get_next_line_utils.c main.c -o gnl
./gnl
```

The example program reads from `test.txt` and prints each returned line.

### Usage

Include the header in a C program:

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    int fd;
    char *line;

    fd = open("test.txt", O_RDONLY);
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

Compile and run:

```bash
cc -Wall -Wextra -Werror main.c get_next_line.c get_next_line_utils.c -o app
./app
```

To read from standard input, pass `STDIN_FILENO`:

```c
char *line = get_next_line(STDIN_FILENO);
```

## Function prototype

```c
char *get_next_line(int fd);
```

Each successful call returns a newly allocated string containing the next line. The caller must free the returned string.

## Return value

`get_next_line` returns:

- The next line, including `\n` when present, on success
- `NULL` when the end of the file is reached
- `NULL` when the file descriptor is invalid
- `NULL` when a read or memory allocation error occurs

## `BUFFER_SIZE`

`BUFFER_SIZE` determines how many bytes are read in each `read` call.

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 \
    get_next_line.c get_next_line_utils.c main.c -o gnl
```

The implementation should work with small and large buffer sizes. Test the function with values such as `1`, `42`, and `9999`.

## Project structure

```text
get_next_line.c       Reads data and extracts each line
get_next_line.h       Public function declaration and configuration
get_next_line_utils.c String and memory helper functions
main.c                Example program that reads test.txt
test.txt              Example input file
README.md             Project documentation
```

## Resources

- The 42 `get_next_line` subject and evaluation materials
- C documentation for `read`, file descriptors, and static variables
- C documentation for `malloc`, `free`, and dynamic memory
- `man 2 read`
- `man 3 malloc`
- GCC documentation: <https://gcc.gnu.org/onlinedocs/>

### AI usage

AI assistance was used to inspect the project and draft this README, including project behavior, usage examples, and build instructions. No project source code was generated or modified as part of this README update.
