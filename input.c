#include "input.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_BUF 256   /* internal buffer for one console line */

/* Reads one line from stdin without the trailing newline.
 * A line that is longer than the buffer is truncated and the rest of
 * it is discarded, so the next read starts on a fresh line. */
int read_line(char *buf, int size)
{
    size_t len;
    int c;

    if (buf == NULL || size <= 0) return 0;

    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return 0;                       /* end of file / read error */
    }

    len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        /* line was longer than the buffer: throw the rest away */
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    return 1;
}

/* Parses the whole string as a decimal integer.
 * Returns 1 and stores the value in *out on success, 0 otherwise. */
int parse_int(const char *s, int *out)
{
    char *end;
    long v;

    if (s == NULL || out == NULL || *s == '\0') return 0;

    v = strtol(s, &end, 10);
    if (end == s) return 0;                 /* no digits at all */

    while (*end == ' ' || *end == '\t') end++;
    if (*end != '\0') return 0;             /* trailing garbage */

    /* range check without <limits.h> */
    if (v < -2147483647L - 1L || v > 2147483647L) return 0;

    *out = (int)v;
    return 1;
}

/* Parses the whole string as a float. */
int parse_float(const char *s, float *out)
{
    char *end;
    float v;

    if (s == NULL || out == NULL || *s == '\0') return 0;

    v = strtof(s, &end);
    if (end == s) return 0;

    while (*end == ' ' || *end == '\t') end++;
    if (*end != '\0') return 0;

    *out = v;
    return 1;
}

/* Reads one line and validates it as a single word. */
int read_word(const char *prompt, char *buf, int size)
{
    char line[LINE_BUF];
    int i, j;

    printf("%s", prompt);
    if (!read_line(line, LINE_BUF)) return 0;

    i = 0;
    while (line[i] == ' ' || line[i] == '\t') i++;   /* skip leading blanks */
    if (line[i] == '\0') return 0;                   /* empty */

    if ((int)strlen(&line[i]) >= size) return 0;     /* too long */

    for (j = i; line[j] != '\0'; j++)                /* no inner spaces */
        if (line[j] == ' ' || line[j] == '\t') return 0;

    strcpy(buf, &line[i]);
    return 1;
}

int read_int(const char *prompt, int *out)
{
    char line[LINE_BUF];

    printf("%s", prompt);
    if (!read_line(line, LINE_BUF)) return 0;
    return parse_int(line, out);
}

int read_float(const char *prompt, float *out)
{
    char line[LINE_BUF];

    printf("%s", prompt);
    if (!read_line(line, LINE_BUF)) return 0;
    return parse_float(line, out);
}

int read_choice(const char *prompt, int min, int max)
{
    char line[LINE_BUF];
    int v;

    for (;;) {
        printf("%s", prompt);
        if (!read_line(line, LINE_BUF)) return 0;    /* EOF -> go back */

        if (parse_int(line, &v) && v >= min && v <= max) return v;

        printf("Invalid choice. Please enter a number between %d and %d.\n",
               min, max);
    }
}

int read_yes_no(const char *prompt)
{
    char line[LINE_BUF];

    for (;;) {
        printf("%s", prompt);
        if (!read_line(line, LINE_BUF)) return 0;

        if ((line[0] == 'y' || line[0] == 'Y') && line[1] == '\0') return 1;
        if ((line[0] == 'n' || line[0] == 'N') && line[1] == '\0') return 0;

        printf("Please answer y or n.\n");
    }
}

char read_char_choice(const char *prompt, const char *allowed)
{
    char line[LINE_BUF];
    char c;

    for (;;) {
        printf("%s", prompt);
        if (!read_line(line, LINE_BUF)) return '\0';

        c = line[0];
        if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');

        if (c != '\0' && line[1] == '\0' && strchr(allowed, c) != NULL)
            return c;

        printf("Invalid choice. Allowed values: %s\n", allowed);
    }
}
