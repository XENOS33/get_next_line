*This project has been created as part of the 42 curriculum by clbranas.*

# Get Next Line

## Description

**Get Next Line** is a C project whose goal is to implement a function
that reads from a file descriptor and returns its content one line at a
time.

The function must preserve the reading state between successive calls.
Each call returns the next available line, including the terminating
`\n` when one is present. If the end of the file is reached and the last
line does not end with `\n`, that final line is returned without adding
a newline. The function returns `NULL` when there is nothing left to
read or when an error occurs.

The project introduces the use of **static variables** and requires
careful management of dynamically allocated memory.

Two versions are provided:

-   **Mandatory part:** handles one file descriptor at a time, using one
    static pointer to retain unread data between calls.
-   **Bonus part:** handles several file descriptors independently,
    allowing calls to be interleaved without mixing their reading
    states.

## Instructions

### Requirements

-   A C compiler (`cc`).
-   The standard C library and POSIX system calls used by the project.
-   No external library is required.
-   `BUFFER_SIZE` can be defined at compilation time. If it is not
    specified, its default value is `42`.

### Mandatory part

The mandatory source files are:

-   `get_next_line.c`
-   `get_next_line.h`
-   `get_next_line_utils.c`

Compile the mandatory version with:

``` bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
    get_next_line.c get_next_line_utils.c -o get_next_line
```

Run the resulting program with a file path:

``` bash
./get_next_line path/to/file
```

Change the buffer size by modifying the value passed to
`-D BUFFER_SIZE`. For example:

``` bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 \
    get_next_line.c get_next_line_utils.c -o get_next_line
```

The project must also compile without explicitly defining `BUFFER_SIZE`,
using the default value declared in the header.

### Bonus part

The bonus source files are:

-   `get_next_line_bonus.c`
-   `get_next_line_bonus.h`
-   `get_next_line_utils_bonus.c`

Compile the bonus source files into object files with:

``` bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
    -c get_next_line_bonus.c get_next_line_utils_bonus.c
```

Link these object files with a test program containing a `main()`
function to run your tests.

### Function prototype

``` c
char *get_next_line(int fd);
```

The function takes a file descriptor as its parameter and returns:

-   A pointer to the next line read from the descriptor.
-   `NULL` when the end of the input is reached or an error occurs.

The returned line is dynamically allocated. The caller is responsible
for freeing it after use.

### Example

``` c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("example.txt", O_RDONLY);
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

## Algorithm

The implementation uses a **static storage buffer (stash)** to preserve
data read from the file descriptor but not yet returned to the caller.

The reading process is split into three main steps.

### 1. Reading and storing data --- `read_to_save()`

The function allocates a temporary buffer of `BUFFER_SIZE + 1` bytes and
reads from the file descriptor using `read()`.

The data read is appended to the existing stash with
`ft_strjoin_free()`. Reading continues while:

-   `read()` has not reached the end of the input;
-   no newline character has been found in the stash.

As soon as a newline is found, or the end of the input is reached, the
temporary buffer is freed and the accumulated stash is returned.

This approach avoids reading the entire file when the next line is
already available.

### 2. Extracting the line --- `extract_line()`

Once enough data has been accumulated, `extract_line()` determines the
length of the next line.

It copies the characters up to and including the first newline, if one
exists, into a newly allocated string. If the input ends without a
newline, it copies the remaining characters.

The extracted line is independent from the stash and can be returned to
the caller.

### 3. Preserving the remaining data --- `del_save()`

After extracting a line, `del_save()` removes the returned portion from
the stash.

If unread characters remain after the newline, they are copied into a
new allocation and kept for the next call. If there is no remaining
data, the stash is freed and reset to `NULL`.

This ensures that the next call resumes reading from the correct
position without losing data.

### Helper functions

The utility file contains three helper functions:

-   `ft_strlen()`: calculates the length of a string and safely returns
    `0` when given `NULL`.
-   `ft_strchr()`: searches for a character in a string and returns its
    position when found.
-   `ft_strjoin_free()`: concatenates the stash and the newly read
    buffer, then frees the previous stash.

### Why this algorithm?

The stash-based approach is suited to the requirements of Get Next Line:

-   It preserves unread data between calls through static storage.
-   It stops reading as soon as a newline is available, instead of
    loading the entire file.
-   It supports lines longer than `BUFFER_SIZE`, because multiple reads
    can be concatenated.
-   It separates reading, extraction and cleanup into distinct
    operations.
-   It allows the caller to retrieve one line at a time while keeping
    the remaining data for subsequent calls.

### Bonus: multiple file descriptors

The bonus implementation uses a static array of stash pointers:

``` c
static char *save[1024];
```

Each file descriptor has its own stash. Consequently, data read from one
descriptor remains separate from data read from another descriptor.

This makes it possible to alternate calls between several file
descriptors while preserving the reading state of each one.

## Resources

### Documentation

-   [42 --- Get Next Line
    subject](https://cdn.intra.42.fr/pdf/pdf/XXXXX/en.subject.pdf)
-   [Linux man-pages ---
    read(2)](https://man7.org/linux/man-pages/man2/read.2.html)
-   [Linux man-pages ---
    malloc(3)](https://man7.org/linux/man-pages/man3/malloc.3.html)
-   [Linux man-pages ---
    free(3)](https://man7.org/linux/man-pages/man3/free.3.html)
-   [Linux man-pages ---
    open(2)](https://man7.org/linux/man-pages/man2/open.2.html)
-   [Linux man-pages ---
    close(2)](https://man7.org/linux/man-pages/man2/close.2.html)
-   [C static storage duration ---
    cppreference](https://en.cppreference.com/w/c/language/storage_duration.html)

### AI usage

AI assistance was used to help structure and write this README, explain
the documented algorithm, and organize the project documentation.