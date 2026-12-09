#ifndef ERRORS_H
#define ERRORS_H

#include "rental_agency.h"

/* Returns a human readable text for a status code (OK, ERR_...).
 * Uses a switch and returns a pointer to a string literal. */
const char *error_message(int code);

#endif /* ERRORS_H */