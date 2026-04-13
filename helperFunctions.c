#include <stdio.h>
#include <stdlib.h>

int getValidatedMenuChoice(void) {
    int choice;

    while (1) {
        printf("\n");
        printf("1. Enter name\n");
        printf("2. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number (1 or 2).\n");
            scanf("%*s"); //clear invalid input
            continue;
        }

        if (choice == 1 || choice == 2) {
            return choice;
        } else {
            printf("Invalid option. Please enter 1 or 2.\n");
        }
    }
}
