#ifndef INPUT_H
#define INPUT_H

typedef enum
{
    INPUT_OK,
    INPUT_INVALID,
    INPUT_END
} InputResult;

InputResult read_int(const char *prompt, int *value);

// Read a finite decimal value, preserving the output on invalid input.
InputResult read_double(const char *prompt, double *value);

#endif