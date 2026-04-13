#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "modules.h"

int main(int argc, char *argv[]) {
    char searchName[STRING_LENGTH];

    if (argc != 2) {
        printf("Error. Please add the file name when running program.\n");
        return 1;
    }
    //main pointer
    UserData *records = NULL;

    //passing address of pointer so readUserData can allocate memory and attach our pointer to it
    int actualCount = readUserData(argv[1], &records);

    if (actualCount < 0) {
        free(records); //free memory if file was not read OR error while reading
        return 1;
    }

    while (1) {
        int choice = getValidatedMenuChoice();
        if (choice == 1) {
            printf("Enter name: ");
            if (scanf("%49s", searchName) == 1) { //since STRING_LENGTH macros is set at 50, it reads 49 and leaves 1 for '\0'
                searchCustomers(searchName, records, actualCount);
            }
        } 
        else if (choice == 2) {
            //triggers the export module using the data we are holding in memory
            exportCSV("change.csv", records, actualCount);
            break;
        }
    }
    //giving back the memory to the OS
    free(records);
    return 0;
}