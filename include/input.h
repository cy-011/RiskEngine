#ifndef INPUT_H
#define INPUT_H

#include <stddef.h>
#include <stdint.h>

typedef enum
{
    INPUT_OK,
    INPUT_INVALID,
    INPUT_END
} InputResult;

/* Input-reader conventions:
   - prompt may be NULL to suppress the prompt.
   - INPUT_END covers EOF and stream read failure.
   - Rejected input and INPUT_END preserve the destination.
   - read_int and read_double require valid output pointers.
   - read_string requires capacity to match the available array storage.
   - Input is text; embedded null bytes are not supported. */

// Read a whole number within the int range.

InputResult read_int(const char *prompt, int *value);

// Read a finite decimal value, preserving the output on invalid input.
InputResult read_double(const char *prompt, double *value);

// Read non-empty text, trim surrounding whitespace and preserve output on failure.
InputResult read_string(const char *prompt, char *value, size_t capacity);

// Read a non-negative monetary amount as cents without floating-point conversion.
// Preserve the caller's value if input is invalid or ends.
InputResult read_money(const char *prompt, int64_t *value);

#endif