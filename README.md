*This project has been created as part of the 42 curriculum by rghomari.*

# get_next_line

## Description

`get_next_line()` reads a file descriptor and returns **one line per call**, including the trailing `\n` when there is one. Called in a loop, it reads a whole file (or standard input) line by line without ever loading more than it needs.

```c
char *get_next_line(int fd);
```

- Returns the next line, or `NULL` when there is nothing left to read or an error occurs.
- Works with any `BUFFER_SIZE` defined at compile time (`-D BUFFER_SIZE=n`).
- Allowed functions: `read`, `malloc`, `free`.

### How it works

A **stash** (a static string) keeps whatever was read from the file but not yet returned.

1. `ft_read_stash`: reads `BUFFER_SIZE` bytes at a time and appends them to the stash until it contains a `\n` or the end of the file is reached.
2. `ft_extract_line`: copies everything up to and including the first `\n` from the stash into a new string, which is the returned line.
3. `ft_clean_stash`: removes that line from the stash, keeping the leftover for the next call.

### Bonus

The bonus version handles **several file descriptors at the same time** using a single static variable: an array of stashes indexed by file descriptor (`static char *stash[FD_MAX]`). Reading fd 3, then 4, then 3 again never mixes their data. `FD_MAX` is 1024, which matches the default per-process limit on file descriptors on Linux; a descriptor outside `0..FD_MAX-1` makes the function return `NULL`.

## Instructions

### Files

| Part      | Files                                                                              |
|-----------|------------------------------------------------------------------------------------|
| Mandatory | `get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h`                      |
| Bonus     | `get_next_line_bonus.c`, `get_next_line_utils_bonus.c`, `get_next_line_bonus.h`    |

### Compilation

Mandatory:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
```

Bonus:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line_bonus.c get_next_line_utils_bonus.c
```

If `BUFFER_SIZE` is not given, it defaults to 5.

### Usage example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	while ((line = get_next_line(fd)))
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
```

## Resources

- `man 2 read`
- Static variables : https://www.geeksforgeeks.org/c/static-variables-in-c/
- File decriptors : https://www.codequoi.com/en/handling-a-file-by-its-descriptor-in-c/


### Use of AI

AI was used to help me understand concepts like static variables, to debug my code, and to fix norminette errors.