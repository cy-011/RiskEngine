#include <stdio.h>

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
        printf("2. Exit\n");

        InputResult result = read_int("Enter your choice: ", &choice);

        if (result == INPUT_END)
        {
            printf("\nInput ended. Existing RiskEngine.\n");
            break;
        }

        if (result == INPUT_INVALID)
        {
            printf("Invalid input. Please enter a whole number.\n");
            continue;
        }

        switch (choice)
        {
            case 1:
            {
                // Reject replacement before requesting another name.
                if (portfolio.is_created)
                {
                    printf("A portfolio already exists: %s\n",
                            portfolio.name);
                    break;
                }

                char name[PORTFOLIO_NAME_CAPACITY];
                InputResult name_result =
                    read_string("Portfolio name: ", name, sizeof(name));
                if (name_result == INPUT_END)
                {
                    printf("\nInput ended. Existing RiskEngine.\n");
                    return 0;
                }

                if (name_result == INPUT_INVALID)
                {
                    printf("Invalid name. Enter 1 to %d bytes of text.\n",
                            PORTFOLIO_NAME_CAPACITY - 1);
                    break;
                }

                PortfolioResult create_result =
                    portfolio_create(&portfolio, name);

                if (create_result == PORTFOLIO_OK)
                {
                    printf("Portfolio created: %s (USD)\n",
                            portfolio.name);
                }
                else
                {
                    printf("portfolio could not be created.\n");
                }
                break;
            }

        case 2:
            printf("Existing RiskEngine.\n");
            return 0;

        default:
            printf("Invalid choice. Please select 1 or 2.\n");
            break;
        }
    }

    return 0;
}
