#include <stdio.h>
#include <string.h>
#include "modules.h"

//formats array data and writes it to the destination file
static void writeChangeLine(FILE *dstFile, const UserData *record, const int counts[]) {
    fprintf(dstFile, "%s, the change for %d cents in %s is %d,%d,%d,%d\n",
            record->name, record->amount, record->currency,
            counts[0], counts[1], counts[2], counts[3]); //we use arrows instead of "." since record is a pointer to a struct not the struct itself
}
//opens file for write and prints error if it fails
static FILE *openOutputFile(const char *filename) {
    FILE *dstFile = fopen(filename, "w");
    if (dstFile == NULL) {
        perror("Error creating file.");
    }
    return dstFile;
}
//runs the coin calculation and writing process for a new record. this bridges both the coin calculationa and write new line
void writeNewData(FILE *dstFile, const UserData *record) {
    int counts[4] = {0};
    int totalCoins = 0;
    const int *currentCoins = getCoins(record->currency);

    if (currentCoins != NULL) {
        calculateCoins(record->amount, currentCoins, counts, 4, &totalCoins);//record is a pointer hence the use of ->
        writeChangeLine(dstFile, record, counts);
    }
}

void exportCSV(const char *filename, const UserData records[], int recordCount){
    FILE *dstFile = openOutputFile(filename);
    if (dstFile == NULL) {
        return;
    }

    for (int i = 0; i < recordCount; i++) {
        //the address of the struct is passed so the function receives a pointer rather than making a copy of the struct
        writeNewData(dstFile, &records[i]);
    }

    fclose(dstFile);
}