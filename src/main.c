#include <stdio.h>
#include "../include/product.h"
#include "../include/supplier.h"
#include "../include/stock.h"
#include "../include/search.h"
#include "../include/reports.h"
#include "../include/transactions.h"
#include "../include/storage.h"

static void print_main_menu(void)
{
    printf("\n===================================================\n");
    printf("I N V E N T O R Y  M A N A G E M E N T  S Y S T E M\n");
    printf("===================================================\n");
    printf("1. Product Management\n");
    printf("2. Stock Management\n");
    printf("3. Supplier Management\n");
    printf("4. Search and Sorting\n");
    printf("5. Inventory Reports\n");
    printf("6. Transaction History\n");
    printf("7. Save / Backup Data\n");
    printf("0. Exit\n");
    printf("===================================================\n");
}

int main(void)
{
    int choice;

    printf("Loading inventory data...\n");
    if (!initialize_storage()) {
        fprintf(stderr, "The application could not initialize storage and will exit.\n");
        return 1;
    }
    printf("Loaded %d suppliers, %d products, and %d transactions.\n",
           supplier_count, product_count, transaction_count);
    storage_status();

    for (;;) {
        print_main_menu();
        printf("Please enter your choice (0-7): ");
        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid input. Enter a number from 0 to 7.\n");
            continue;
        }
        clear_input_buffer();

        if (choice == 0) {
            if (!save_all_data()) {
                fprintf(stderr, "Warning: data may not have been saved. The application will exit.\n");
            }
            printf("Goodbye.\n");
            break;
        }
        if (choice == 1) product_menu();
        else if (choice == 2) stock_menu();
        else if (choice == 3) supplier_menu();
        else if (choice == 4) search_menu();
        else if (choice == 5) reports_menu();
        else if (choice == 6) transactions_menu();
        else if (choice == 7) save_all_data();
        else printf("Invalid choice. Enter a number from 0 to 7.\n");
    }
    return 0;
}