*This project has been created as part of the 42 curriculum by ilbouani.*

# Get Next Line

## Description

**Get Next Line (GNL)** is a project that aims to develop a function capable of reading and returning a line from a file descriptor, one line at a time.

The main objective is to understand how file reading works in C, particularly through the `read()` system call, memory allocation, static variables, and file descriptors.

The function reads from a file descriptor and returns one line at each call, including the newline character (`\n`) when it exists. It preserves the remaining content between calls so that the next call can continue reading from where the previous one stopped.

This project introduces important concepts such as:

- File descriptors and file reading.
- Static variables and persistent data.
- Dynamic memory allocation and free.
- String manipulation and memory management.
- handling end-of-file conditions.

## Bonus Part – Multiple File Descriptors

The bonus part extends the functionality of Get Next Line by allowing the function to handle multiple file descriptors simultaneously.

Unlike the mandatory part, which uses a single static stash, the bonus implementation uses an array of static pointers:

```c
static char *stash[1048576];
```

Each index of the array corresponds to a file descriptor. This allows every file descriptor to maintain its own stash independently my bonus.

This means the implementation can handle file descriptors whose values are within the array's valid index range (0–1048575).

This implementation is designed to work file descriptors with values greater than or equal to 1048576.

### How It Works

1. **Separate storage:** Each file descriptor has its own stash, identified by its index in the array.
2. **Independent reading:** Reading from one file descriptor does not modify the stash associated with another file descriptor.
3. **Persistent data:** Each stash preserves unread characters between successive calls.
4. **Interleaved calls:** The function can switch between different file descriptors and continue reading from where it stopped for each one.

### Example

Suppose two files are opened:

- `fd1` points to `file1.txt`.
- `fd2` points to `file2.txt`.

Calls can be made in the following order:

```c
get_next_line(fd1);
get_next_line(fd2);
get_next_line(fd1);
get_next_line(fd2);
```

Each call continues reading its corresponding file independently, without losing the remaining data stored in the other file's stash.

### Why This Approach?

Using an array of static pointers provides a simple way to maintain independent reading states for multiple file descriptors.

It demonstrates a deeper understanding of static storage, arrays of pointers, and the behavior of file descriptors.

## Instructions

### Compilation

Compile the source files with your desired buffer size:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE get_next_line.c get_next_line_utils.c get_next_line.h
```

You can change `BUFFER_SIZE` to any positive value to test different reading behaviors.

For example:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c get_next_line.h
```

### Usage

Include the header in your C file:

```c
#include "get_next_line.h"
```

Use the function with a file descriptor:

```c
int fd;
char *line;

fd = open("example.txt", O_RDONLY);
if (fd < 0)
    return (1);

while ((line = get_next_line(fd)) != NULL)
{
    printf("%s", line);
    free(line);
}
close(fd);
```

## Algorithm

### General Approach

The project uses a **static stash-based algorithm** combined with a temporary reading buffer.

The main idea is to keep the characters already read but not yet returned, allowing the function to preserve information between successive calls.

The algorithm follows these steps:

1. **Initialize the buffer:** Allocate memory for a temporary buffer used to read data from the file descriptor.

2. **Read data:** Use `read()` to read up to `BUFFER_SIZE` bytes from the file descriptor.

3. **Store the data:** Append the newly read characters to the static stash. The stash preserves previously read data between function calls.

4. **Search for a newline:** Check whether the stash contains a newline character (`\n`).

   - If no newline is found, continue reading and appending data.
   - If a newline is found, stop reading.

5. **Extract the line:** Create a new string containing the characters up to and including the first newline. If the file reaches EOF before a newline is found, return the remaining characters as the final line.

6. **Update the stash:** Extract and preserve everything after the returned line for the next function call.

7. **Return the line:** Return the allocated string to the caller, who is responsible for freeing it.

### Important Cases Handled

- Reading files containing multiple lines.
- Reading lines longer than `BUFFER_SIZE`.
- Reading files with different buffer sizes.
- Handling empty files.
- Handling files that do not end with a newline.
- Handling end-of-file (EOF).
- Handling invalid file descriptors and read errors.

## Technical Choices

| Component         | Purpose                                           |
| ----------------- | ------------------------------------------------- |
| `read()`          | Reads data from a file descriptor.                |
| `malloc()`        | Allocates memory dynamically.                     |
| `free()`          | Releases allocated memory.                        |
| `static` variable | Preserves the stash between function calls.       |
| `BUFFER_SIZE`     | Determines how many bytes are read per operation. |
| `ft_strjoin()`    | Combines the existing stash with newly read data. |
| `ft_substr()`     | Extracts the returned line and remaining content. |
| `ft_strlen()`     | Calculates string lengths.                        |
| `ft_strchr()`     | Searches for a newline character.                 |

## Resources

[https://www.geeksforgeeks.org/c/static-variables-in-c/](https://www.geeksforgeeks.org/c/static-variables-in-c/)
[https://www.youtube.com/watch?v=udfbq4M2Kfc](https://www.youtube.com/watch?v=udfbq4M2Kfc)

### AI Usage

AI tools were used as learning and support resources throughout the development of this project.

They were used for:

- Understanding the behavior of file descriptors and the `read()` system call.
- Learning about static variables and memory management.
- Analyzing understanding errors reported by Valgrind.
- This README was written with the assistance of AI tools
AI was used as an educational assistant to clarify concepts, and support the debugging process.
