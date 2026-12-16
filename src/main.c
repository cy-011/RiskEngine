#include <stdio.h>

#include "input.h"

int main(void) {
    printf("RiskEngine - Portfolio Risk Analysis and Management\n");
    printf("Phase 1: Core Portfolio Management\n");

    while(1) {
        int choice;

        printf("\nMain Menu\n");
        printf("1. Exit\n");

        InputResult result = read_int("Enter your choice: ", &choice);

        if (result == INPUT_END) {
            printf("\nInput ended. Existing RiskEngine.\n");
            break;
        }

         if (result == INPUT_INVALID) {
            printf("\nInvalid Input. Please enter a whole number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                printf("Exiting RiskEngine.\n");
                return 0;

            default:
                printf("Invalid choice. Please select 1.\n");
                break;
        }
    }

    return 0;
}