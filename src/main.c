#include <stdio.h>

#include "cli.h"
#include "input.h"
#include "portfolio.h"

int main(void)
{
    Portfolio portfolio;
    portfolio_init(&portfolio);

    printf("RiskEngine - Portfolio Risk Analysis and Management\n");
    printf("Phase 1: Core Portfolio Management\n");

    while (1)
    {
        int choice;

        printf("\nMain Menu\n");
        printf("1. Create Portfolio\n");
        printf("2. Add Holding\n");
        printf("3. Display Holdings\n");
        printf("4. Find Holding\n");
        printf("5. Update Holding\n");
        printf("6. Remove Holding\n");
        printf("7. Portfolio Valuation\n");
        printf("8. Save Portfolio\n");
        printf("9. Load Portfolio\n");
        printf("10. Exit\n");


        InputResult result = read_int("Enter your choice: ", &choice);

        if (result == INPUT_END)
        {
            printf("\nInput ended. Exiting RiskEngine.\n");
            break;
        }

        if (result == INPUT_INVALID)
        {
            printf("Invalid input. Please enter a whole number.\n");
            continue;
        }

        // CLI actions handle prompts; main handles application exits.
        switch (choice)
        {
            case 1:
                result = cli_create_portfolio(&portfolio);
                break;

            case 2:
                result = cli_add_holding(&portfolio);
                break;

            case 3:
                cli_display_holdings(&portfolio);
                break;

            case 4:
                result = cli_find_holding(&portfolio);
                break;

            case 5:
                result = cli_update_holding(&portfolio);
                break;

            case 6:
                result = cli_remove_holding(&portfolio);
                break;

            case 7:
                cli_display_valuation(&portfolio);
                break;

            case 8:
                result = cli_save_portfolio(&portfolio);
                break;

            case 9:
                result = cli_load_portfolio(&portfolio);
                break;

            case 10:
                printf("Exiting RiskEngine.\n");
                return 0;

            default:
                printf("Invalid choice. Please select 1 to 10.\n");
                break;
        }

        // An action may encounter EOF while reading its fields.
        if (result == INPUT_END)
        {
            printf("\nInput ended. Exiting RiskEnghine.\n");
            break;
        }
    }

    return 0;
}