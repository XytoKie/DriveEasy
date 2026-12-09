#include "errors.h"

/* Translates a status code into a readable message. */
const char *error_message(int code)
{
    switch (code) {
        case OK:              return "success";
        case ERR_NOT_FOUND:   return "record not found";
        case ERR_INVALID:     return "invalid input";
        case ERR_UNAVAILABLE: return "vehicle is currently rented";
        case ERR_MEMORY:      return "out of memory";
        case ERR_FILE:        return "file error";
        case ERR_CANCELLED:   return "operation cancelled";
        case ERR_NO_RENTAL:   return "no active rental for this vehicle";
        default:              return "unknown error";
    }
}