#ifndef INPUT_H
#define INPUT_H

#include <stddef.h>

typedef enum
{
    INPUT_OK,
    INPUT_INVALID,
    INPUT_END
} InputResult;

InputResult read_int(const char *prompt, int *value);

// Read a finite decimal value, preserving the output on invalid input.
InputResult read_double(const char *prompt, double *value);

// Read non-empty text, trim surrounding whitespace and preserve output on failure.
InputResult read_string(const char *prompt, char *value, size_t capacity);

#endif