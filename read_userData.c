#include "modules.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

//handles error handling of file opening
static FILE *openInputFile(const char *filename) {
    FILE *srcFile = fopen(filename, "r");
    if (srcFile == NULL) {
        perror("Error opening file.");
    }
    return srcFile;
}

//reads the first line of the file to help with dynamic allocation
static int readExpectedLines(FILE *srcFile, int *N) {
    int result = fscanf(srcFile, "%d", N);
    if (result == EOF) {
        return -1; //empty file
    }

    if (result != 1) {
        return -2; //invalid first line
    }
    return 1;
}

//validation check of amount
static int isAmountInRange(int amount) {
    if (amount >= 1 && amount <= 95){
        return 1;
    }
    return 0;
}

//searches the current record array for a matching name and currency to avoid duplicates
static int findExistingRecord(UserData records[], int recordCount, const char *name, const char *currency) {
    for (int i = 0; i < recordCount; i++) {
        if (strcmp(records[i].name, name) == 0 && strcmp(records[i].currency, currency) == 0) {
            return i;
        }
    }
    return -1;
}

//used during file reading process, only used when program comes across a customer and currency combo
//that does not exist in the array. 
static void appendRecord(UserData records[], int recordCount, const char *name, int amount, const char *currency) {
    strncpy(records[recordCount].name, name, STRING_LENGTH - 1);
    records[recordCount].name[STRING_LENGTH - 1] = '\0';
    records[recordCount].amount = amount;
    strncpy(records[recordCount].currency, currency, STRING_LENGTH - 1);
    records[recordCount].currency[STRING_LENGTH - 1] = '\0';
}

static UserData *allocateRecords(int N, FILE *srcFile) {
    if (N <= 0) {
        return NULL;
    }

    UserData *records = malloc((size_t)N * sizeof(UserData));
    
    if (records == NULL) {
        perror("Error allocating memory for records.");
        fclose(srcFile);
        return NULL;
    }
    return records;
}

//checks if data in the file is correct and can be processed
static int validateRecord(int amount, const char *currency, int currentLine) {
    if (!isAmountInRange(amount)) {
        printf("Invalid amount at line: %d\n", currentLine);
        return 0; 
    }

    if (strcmp(currency, "AU$") == 0 && (amount % 5) != 0) {
        printf("Invalid AU$ amount at line: %d\n", currentLine);
        return 0;
    }
    return 1;
}
/* checks if customer with currency combo exists, if it does: findExistingRecord returns the index number and  
adds the amount to her existing amount. if it does not: appendRecord is called; this means that it is either a new customer 
or an existing customer with a new currency */
static void processRecord(UserData records[], int *recordCount, const char *name, int amount, const char *currency) {
    int foundIndex = findExistingRecord(records, *recordCount, name, currency);

    if (foundIndex != -1) {
        records[foundIndex].amount += amount;
    } 
    else {
        appendRecord(records, *recordCount, name, amount, currency);
        (*recordCount)++;
    }
}

/*
line by line parsing of data into our data structure
uses fscanf to extract name, amount and currency (and other texts which are ignored) and runs each line through 
validation checks using prev written functions
if data valid then processRecord is called to store in array
*/
static int readRecords(FILE *srcFile, UserData records[], int N) {
    char tempName[STRING_LENGTH];
    int tempAmount;
    char tempCents[STRING_LENGTH];
    char tempIn[STRING_LENGTH];
    char tempCurrency[STRING_LENGTH];

    int recordCount = 0; //tracks how many unique customers we have (since we skip and merge)
    int linesRead = 0; //tracks how many lines have been read from the file
    int currentLine = 1;

    while (linesRead < N) {
        int scanResult = fscanf(srcFile, "%s %d %s %s %s", tempName, &tempAmount, tempCents, tempIn, tempCurrency);
        
        if (scanResult != 5) {
            break;
        }

        currentLine++;
        linesRead++;

        int isValid = validateRecord(tempAmount, tempCurrency, currentLine);
        
        if (!isValid) {
            continue;
        }

        processRecord(records, &recordCount, tempName, tempAmount, tempCurrency);
    }

    return recordCount;
}

/*
orchestrates the file reading process by opening file and dynamically allocating memory
calls readRecords to fill that memory with file data
*/
int readUserData(const char *filename, UserData **recordsOut) {
    //a double pointer is used to pass the address of the pointer so that the pointer in the main also gets updated. an address of an address.
    *recordsOut = NULL; 

    FILE *srcFile = openInputFile(filename);
    
    if (srcFile == NULL) {
        return -1;
    }

    int N = 0; //stores expected number of lines
    int status = readExpectedLines(srcFile, &N);

    //-1 is a return var for empty file, -2 for non int N value
    if (status == -1 || status == -2 || N < 0) { //-1 
        printf("Invalid file format.\n");
        fclose(srcFile);
        return -1;
    }

    //allocates memory dynamically
    UserData *records = allocateRecords(N, srcFile);
    
    if (N > 0 && records == NULL) {
        return -1; //malloc failed to allocate memory
    }

    int recordCount = readRecords(srcFile, records, N);

    fclose(srcFile);

    if (recordCount == 0) {
        free(records);
        return 0;
    }

    //if program runs okay, the local records pointer and assign it to the derefrnced double pointer, this passes the array back to main
    *recordsOut = records; 

    return recordCount; //
}