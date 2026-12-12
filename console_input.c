#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "console_input.h"

int read_console_line(char *line, size_t size)
{
    if (fgets(line, (int)size, stdin) == NULL)
        return 0;
    if (strchr(line, '\n') != NULL)
        return 1;

    int ch = getchar();
    if (ch == '\n' || ch == EOF)
        return 1;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
    return -1;
}

int read_console_int(int *value)
{
    char line[64];
    int status = read_console_line(line, sizeof(line));
    if (status != 1)
        return status;

    const char *text = line;
    while (isspace((unsigned char)*text))
        text++;
    if (*text == '\0')
        return -2;

    char *end;
    errno = 0;
    long number = strtol(line, &end, 10);
    if (end == line || errno == ERANGE || number < INT_MIN || number > INT_MAX)
        return -1;
    while (isspace((unsigned char)*end))
        end++;
    if (*end != '\0')
        return -1;

    *value = (int)number;
    return 1;
}
