#ifndef MODULES_H
#define MODULES_H
#include <stdio.h>

//macro: a text that is substituted everywhere "STRING_LENGTH" is present before compilation. 
//this is not the same as a global variable and a macro does not allocate actual memory in the program.
#define STRING_LENGTH 50

//defining of struct for our user defined data type
typedef struct {
    char name[STRING_LENGTH];
    int amount;
    char currency[STRING_LENGTH];
} UserData;

//function headers
int readUserData(const char *filename, UserData **recordsOut);
const int *getCoins(const char *currency);
void calculateCoins(int amount, const int *coins, int *counts, int numCoins, int *totalCoins);
void searchCustomers(const char* searchName, const UserData records[], int recordCount);
void writeNewData(FILE *dstFile, const UserData *record);
void exportCSV(const char *filename, const UserData records[], int recordCount);
int getValidatedMenuChoice(void);

#endif

