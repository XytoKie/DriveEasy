#ifndef INPUT_H
#define INPUT_H

/* ---------------------------------------------------------------
 * Validated console input helpers.
 * Every function prints its own prompt and returns 1 on success and
 * 0 on invalid input / end of file.  The "read_*_field" functions
 * read exactly one line; the "ask_*" functions loop until the user
 * enters something valid.
 * --------------------------------------------------------------- */

/* Reads one line (without '\n') into buf. Returns 1, or 0 on EOF. */
int read_line(char *buf, int size);

/* Parses a whole string as an int / float. Returns 1 on success. */
int parse_int(const char *s, int *out);
int parse_float(const char *s, float *out);

/* Reads one line and validates it as a single word (no spaces,
 * non-empty, shorter than size). Returns 1 on success. */
int read_word(const char *prompt, char *buf, int size);

/* Reads one line and validates it as an int / float. Returns 1. */
int read_int(const char *prompt, int *out);
int read_float(const char *prompt, float *out);

/* Loops until the user enters an int in [min, max] and returns it.
 * Returns 0 (= "back / exit") if end of file is reached. */
int read_choice(const char *prompt, int min, int max);

/* Loops until the user answers y or n. Returns 1 for yes, 0 for no. */
int read_yes_no(const char *prompt);

/* Loops until the user enters one character contained in `allowed`
 * (case insensitive). Returns the upper-case character, or '\0' on
 * end of file. */
char read_char_choice(const char *prompt, const char *allowed);

#endif /* INPUT_H */