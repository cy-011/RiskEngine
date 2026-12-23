#!/bin/sh
set -eu

# Keep all generated files inside an isolated temporary directory.
test_dir=$(mktemp -d)
trap 'rm -f "$test_dir/portfolio.csv"; rmdir "$test_dir"' EXIT

csv_path="$test_dir/portfolio.csv"

# Check literal output text without treating it as a regular expression.
check_text()
{
    if ! printf '%s\n' "$output" | grep -Fq -- "$1"
    then
        printf 'CLI persistence test failed: missing text: %s\n' "$1" >&2
        exit 1
    fi
}

# Create and save a portfolio, then attempt to overwrite the same file.
output=$(
    {
        printf '1\nSaved Portfolio\n'
        printf '2\nAAPL\nApple\n1\n10\n150.05\n165\n'
        printf '8\n%s\n' "$csv_path"
        printf '8\n%s\n' "$csv_path"
        printf '10\n'
    } | ./build/riskengine
)

check_text "Portfolio saved to: $csv_path"
check_text "Could not create the file."

# Confirm the rejected overwrite left the expected holding record intact.
grep -Fxq '"AAPL","Apple",EQUITY,10,15005,16500' "$csv_path"

# Load in a new process, proving the data survives application exit.
output=$(
    {
        printf '9\n%s\n' "$csv_path"
        printf '3\n7\n10\n'
    } | ./build/riskengine
)

check_text "Portfolio loaded successfully: Saved Portfolio"
check_text "Portfolio: Saved Portfolio (USD)"
check_text "Ticker: AAPL"
check_text "Quantity: 10"
check_text "Market value: USD 1650.00"
check_text "Cost basis: USD 1500.50"

# Cancel replacement and inspect the still-active portfolio.
output=$(
    {
        printf '1\nKeep Me\n'
        printf '9\n%s\n0\n' "$csv_path"
        printf '3\n10\n'
    } | ./build/riskengine
)

check_text "Loading cancelled. Current portfolio was preserved."
check_text "Portfolio: Keep Me (USD)"
check_text "No holdings in this portfolio."

# Confirm replacement and inspect the imported portfolio.
output=$(
    {
        printf '1\nReplace Me\n'
        printf '9\n%s\n1\n' "$csv_path"
        printf '3\n10\n'
    } | ./build/riskengine
)

check_text "Portfolio loaded successfully: Saved Portfolio"
check_text "Portfolio: Saved Portfolio (USD)"
check_text "Ticker: AAPL"

printf 'CLI persistence tests passed.\n'