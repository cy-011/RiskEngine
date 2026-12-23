#!/bin/sh
set -eu

# Exercise the application using a known portfolio and holding.
output=$(
    printf '1\nReport Test\n2\nAAPL\nApple\n1\n10\n150.05\n165\n7\n10\n' |
        ./build/riskengine
)

# Require each expected line to appear in the report.
check_line()
{
    if ! printf '%s\n' "$output" | grep -Fqx -- "$1"
    then
        printf 'Report test failed: missing line: %s\n' "$1" >&2
        exit 1
    fi
}

check_line "Portfolio Valuation: Report Test (USD)"
check_line "Holdings: 1"
check_line "Category: Equity"
check_line "Quantity: 10"
check_line "Average purchase price: USD 150.05"
check_line "Current price: USD 165.00"
check_line "Market value: USD 1650.00"
check_line "Cost basis: USD 1500.50"
check_line "Unrealised P&L: USD 149.50"
check_line "Unrealised return: 9.96%"
check_line "Allocation: 100.00%"
check_line "Portfolio Totals"

printf 'CLI report test passed.\n'