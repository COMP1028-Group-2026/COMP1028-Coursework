#ifndef CONSOLE_INPUT_H
#define CONSOLE_INPUT_H

#include <stddef.h>

/* Return 1 on success, 0 on end of input, or -1 on invalid input. */
int read_console_line(char *line, size_t size);
int read_console_int(int *value);

#endif
