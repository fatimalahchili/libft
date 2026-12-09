*This project has been created as part of the 42 curriculum by flahchil.*

# Libft

## Description

Libft is a small C library built from scratch as part of the 42 curriculum. Its goal is to practise the fundamentals of C while creating reusable functions for later projects. It covers character checks, strings, memory, conversion, output, and linked lists. a little toolbox for the road ahead.

## The library

- **Characters and conversion:** check character types, change case, and convert between numbers and strings (`ft_isalpha`, `ft_tolower`, `ft_atoi`, `ft_itoa`).
- **Strings:** measure, compare, search, copy, join, trim, split, and transform strings (`ft_strlen`, `ft_strncmp`, `ft_strchr`, `ft_strjoin`, `ft_split`, `ft_strmapi`).
- **Memory:** fill, copy, move, compare, search, and allocate memory (`ft_memset`, `ft_memcpy`, `ft_memmove`, `ft_memcmp`, `ft_calloc`).
- **File descriptor output:** write characters, strings, and numbers to a chosen file descriptor (`ft_putchar_fd`, `ft_putstr_fd`, `ft_putnbr_fd`).
- **Linked lists:** create nodes; add them at the front or back; count, find, visit, and delete nodes (`ft_lstnew`, `ft_lstadd_back`, `ft_lstsize`, `ft_lstlast`, `ft_lstiter`, `ft_lstclear`). List nodes hold a `void *content` pointer, so callers decide what data they contain and how to free it.

Public declarations and the `t_list` definition are in `libft.h`. The Makefile builds the C sources into the static library `libft.a`.

## Instructions

Run `make` at the repository root to build `libft.a`. Use `make clean` to remove object files, `make fclean` to remove objects and the library, or `make re` to rebuild from scratch.

To use the library in another C program, include `libft.h` and link against `libft.a`, for example:

```sh
cc -Wall -Wextra -Werror main.c -I. -L. -lft -o program
```

## Testing

I tested the functions with my own small test programs and with [Tripouille's libftTester](https://github.com/Tripouille/libftTester), which checks individual Libft functions and common edge cases.

## Resources

- The 42 **Libft** project subject for the required function specifications.
- C manual pages such as `man 3 malloc`, `man 3 strlen`, and `man 3 memcpy` for standard-library behavior.
- [Neso Academy](https://www.youtube.com/@nesoacademy) for its C and linked-list lessons.
- [cppreference's C reference](https://en.cppreference.com/c) for clear details on C and its standard library.
- [Beej's Guide to C Programming](https://beej.us/guide/bgc/html/) for approachable explanations and examples.

**AI use:** Minimal. I used AI to understand new concepts, particularly linked lists and pointer traversal, and to help polish this README as you might have guessed :).
