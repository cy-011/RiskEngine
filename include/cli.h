#ifndef CLI_H
#define CLI_H

#include "input.h"
#include "portfolio.h"

// Prompt for a portfolio name, attempt creation and display the result.
// Return INPUT_END if input ends during entry.
InputResult cli_create_portfolio(Portfolio *portfolio);

// Prompt for a holding, attempt addition and display the result.
// Return INPUT_END if input ends during entry.
InputResult cli_add_holding(Portfolio *portfolio);

// Display every holding, handling uncreated and empty portfolios.
void cli_display_holdings(const Portfolio *portfolio);

// Prompt for a ticker and display its matching holding, if found.
InputResult cli_find_holding(const Portfolio *portfolio);

// Find a holding and collect replacement quantity and prices.
InputResult cli_update_holding(Portfolio *portfolio);

// Find a holding and request confirmation before removal
InputResult cli_remove_holding(Portfolio *portfolio);

// Display calculated holding values, allocation and portfolio totals.
void cli_display_valuation(const Portfolio *portfolio);

// Prompt for a new CSV destination and display the save result.
InputResult cli_save_portfolio(const Portfolio *portfolio);

// Load CSV into temp storage and confirm before replacing active data.
InputResult cli_load_portfolio(Portfolio *portfolio);

#endif