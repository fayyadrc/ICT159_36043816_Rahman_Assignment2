#include <stdio.h>
#include <string.h>
#include "modules.h"

//returns array of the required currency
const int *getCoins(const char *currency) {
    static const int coinsUS[] = {50, 25, 10, 1};
    static const int coinsAU[] = {50, 20, 10, 5};
    static const int coinsEUR[] = {20, 10, 5, 1};

    if (strcmp(currency, "US$") == 0) {
        return coinsUS;
    }
    if (strcmp(currency, "AU$") == 0) {
        return coinsAU;
    }
    if (strcmp(currency, "EUR") == 0) {
        return coinsEUR;
    }

    return NULL;
}

//integer division to find 
void calculateCoins(int amount, const int *coins, int *counts, int numCoins, int *totalCoins) {
    int tempAmount = amount;
    *totalCoins = 0; 
    
    for (int i = 0; i < numCoins; i++) {
        counts[i] = tempAmount / coins[i];  //integer division to find how many of the largest current coin (i) can fit into the amount
        tempAmount = tempAmount % coins[i];   //calculates remainder and passes it down to the next iteration of loop (i+1)
        *totalCoins += counts[i];             
    }

}

void searchCustomers(const char* searchName, const UserData records[], int recordCount){
    int counts[4] = {0};
    int totalCoins = 0;
    int found = 0;

    for (int i=0;i<recordCount;i++){
        if (strcmp(records[i].name, searchName)== 0){ //uses string compare to find target, 0 is FOUND
            if (found == 0){
                printf("Customer:\n");
            }
            found = 1;// this flag avoids printing of "Customer: " again and again
            printf(" %s %d cents in %s.  Change:   ", records[i].name, records[i].amount, records[i].currency);

            const int *coins = getCoins(records[i].currency); //customer currency gets sent to retrieve all instances of the user and thier currency
            if (coins != NULL) {
                calculateCoins(records[i].amount, coins, counts, 4, &totalCoins);
                for (int j = 0; j < 4; j++) {
                    if (counts[j] > 0) { //assignment asked to skip values of 0
                        printf("%d cents: %d   ", coins[j], counts[j]);
                    }
                }
            }
            printf("\n");
        }
    }

    if (found == 0){
        printf("%s is not found in the records.", searchName);
    }
}