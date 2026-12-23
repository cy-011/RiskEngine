#!/bin/sh
set -eu

# Keep all generated files inside an isolated temporary directory.
test_dir=$(mktemp -d)
trap 'rm -f "$test_dir/portfolio.csv" "$test_dir/invalid.csv" "$test_dir/preserved.csv"; rmdir "$test_dir"' EXIT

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

# A missing file must preserve a populated active portfolio.
output=$(
    {
        printf '1\nKeep Me\n'
        printf '2\nMSFT\nMicrosoft\n1\n5\n200\n220\n'
        printf '9\n%s\n' "$test_dir/missing.csv"
        printf '3\n10\n'
    } | ./build/riskengine
)

check_text "Could not open the file."
check_text "Portfolio: Keep Me (USD)"
check_text "Ticker: MSFT"
check_text "Quantity: 5"
check_text "Current price: USD 220.00"

# Failed loading must not ask whether to replace active data.
if printf '%s\n' "$output" | grep -Fq 'Replace current portfolio?'
then
    printf 'CLI persistence test failed: confirmation after open failure.\n' >&2
    exit 1
fi

# Use an unsupported format version to exercise malformed-file handling.
printf 'RiskEngine,999\n' > "$test_dir/invalid.csv"

output=$(
    {
        printf '1\nKeep Me\n'
        printf '2\nMSFT\nMicrosoft\n1\n5\n200\n220\n'
        printf '9\n%s\n' "$test_dir/invalid.csv"
        printf '3\n10\n'
    } | ./build/riskengine
)

check_text "Invalid CSV format, version or headers."
check_text "Portfolio: Keep Me (USD)"
check_text "Ticker: MSFT"
check_text "Quantity: 5"
check_text "Current price: USD 220.00"

if printf '%s\n' "$output" | grep -Fq 'Replace current portfolio?'
then
    printf 'CLI persistence test failed: confirmation after format failure.\n' >&2
    exit 1
fi

# Invalid replacement confirmation must also preserve existing holdings.
output=$(
    {
        printf '1\nKeep Me\n'
        printf '2\nMSFT\nMicrosoft\n1\n5\n200\n220\n'
        printf '9\n%s\nabc\n' "$csv_path"
        printf '3\n'
        printf '8\n%s\n' "$test_dir/preserved.csv"
        printf '10\n'
    } | ./build/riskengine
)

check_text "Invalid confirmation. Current portfolio was preserved."
check_text "Portfolio: Keep Me (USD)"
check_text "Ticker: MSFT"
check_text "Quantity: 5"
check_text "Current price: USD 220.00"

# Verify preserved data in a newly saved snapshot.
grep -Fxq 'portfolio,"Keep Me",USD' "$test_dir/preserved.csv"
grep -Fxq '"MSFT","Microsoft",EQUITY,5,20000,22000' \
    "$test_dir/preserved.csv"

if grep -Fq '"AAPL"' "$test_dir/preserved.csv"
then
    printf 'CLI persistence test failed: cancelled import changed holdings.\n' >&2
    exit 1
fi

# End input at replacement confirmation without supplying an answer.
output=$(
    {
        printf '1\nKeep Me\n'
        printf '2\nMSFT\nMicrosoft\n1\n5\n200\n220\n'
        printf '9\n%s\n' "$csv_path"
    } | ./build/riskengine
)

check_text "Replace current portfolio?"
check_text "Input ended. Exiting RiskEngine."

# Reaching confirmation must not count as successful replacement.
if printf '%s\n' "$output" |
    grep -Fq 'Portfolio loaded successfully: Saved Portfolio'
then
    printf 'CLI persistence test failed: replacement occurred after EOF.\n' >&2
    exit 1
fi

printf 'CLI persistence tests passed.\n'