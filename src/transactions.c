#include <stdio.h>
#include <time.h>
#include "../include/transactions.h"
#include "../include/product.h"

Transaction transactions[TRANSACTION_COUNT];
int transaction_count = 0;

void record_transaction(int product_id, const char *type, int quantity)
{
    time_t now;
    struct tm *local;
    int next_id = 1;
    int i;
    if (transaction_count >= TRANSACTION_COUNT) {
        printf("Warning: transaction history is full; this movement was not recorded.\n");
        return;
    }
    for (i = 0; i < transaction_count; ++i) {
        if (transactions[i].id >= next_id) next_id = transactions[i].id + 1;
    }
    now = time(NULL);
    local = localtime(&now);
    transactions[transaction_count].id = next_id;
    transactions[transaction_count].product_id = product_id;
    snprintf(transactions[transaction_count].type,
             sizeof transactions[transaction_count].type,
             "%s", type);
    transactions[transaction_count].quantity = quantity;
    if (local != NULL) {
        strftime(transactions[transaction_count].date,
                 sizeof transactions[transaction_count].date,
                 "%Y-%m-%d %H:%M:%S", local);
    } else {
        snprintf(transactions[transaction_count].date,
                 sizeof transactions[transaction_count].date,
                 "unknown");
    }
    ++transaction_count;
}

void view_transactions(void)
{
    int i;
    if (transaction_count == 0) {
        printf("No inventory transactions recorded.\n");
        return;
    }
    printf("\n%-6s %-12s %-12s %10s %-20s\n",
           "Tx ID", "Product ID", "Type", "Quantity", "Date");
    printf("----------------------------------------------------------------\n");
    for (i = 0; i < transaction_count; ++i) {
        printf("%-6d %-12d %-12s %10d %-20s\n",
               transactions[i].id, transactions[i].product_id,
               transactions[i].type, transactions[i].quantity,
               transactions[i].date);
    }
}

void transactions_menu(void)
{
    view_transactions();
}
