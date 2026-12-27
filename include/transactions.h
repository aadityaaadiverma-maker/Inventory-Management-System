#ifndef TRANSACTIONS_H
#define TRANSACTIONS_H

#include "product.h"

#define TRANSACTION_COUNT MAX_RECORDS
#define DATE_LENGTH 20

typedef struct {
    int id;
    int product_id;
    char type[12];
    int quantity;
    char date[DATE_LENGTH];
} Transaction;

extern Transaction transactions[TRANSACTION_COUNT];
extern int transaction_count;

void record_transaction(int product_id, const char *type, int quantity);
void transactions_menu(void);
void view_transactions(void);

#endif
