#ifndef PERSISTENCE_H
#define PERSISTENCE_H

#include "portfolio.h"

typedef enum
{
    PERSISTENCE_OK,
    PERSISTENCE_INVALID_ARGUMENT,
    PERSISTENCE_NOT_CREATED,
    PERSISTENCE_INVALID_DATA,
    PERSISTENCE_OPEN_ERROR,
    PERSISTENCE_WRITE_ERROR,
    PERSISTENCE_READ_ERROR,
    PERSISTENCE_FORMAT_ERROR
} PersistenceResult;

// Save portfolio source data without modifying the portfolio.
// Return an explicit status for validation and file errors.
PersistenceResult portfolio_save_csv(
    const Portfolio *portfolio,
    const char *path
);

// Load and validate an entire CSV portfolio before replacing the destination.
// Leave the destination unchanged if any operation fails.
PersistenceResult portfolio_load_csv(
    Portfolio *portfolio,
    const char *path
);

#endif