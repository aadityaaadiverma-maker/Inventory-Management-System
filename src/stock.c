#include <stdio.h>
#include "../include/product.h"
#include "../include/stock.h"
#include "../include/transactions.h"

int stock_in(int product_id, int quantity)
{
    int i = find_product_by_id(product_id);
    if (i == -1) {
        printf("Product %d does not exist.\n", product_id);
        return 0;
    }
    if (quantity <= 0) {
        printf("Stock-in quantity must be greater than zero.\n");
        return 0;
    }
    if (quantity > 2147483647 - products[i].quantity) {
        printf("Stock quantity would exceed the supported range.\n");
        return 0;
    }
    products[i].quantity += quantity;
    record_transaction(product_id, "STOCK-IN", quantity);
    printf("Added %d units to product %d. New quantity: %d\n",
           quantity, product_id, products[i].quantity);
    return 1;
}

int stock_out(int product_id, int quantity)
{
    int i = find_product_by_id(product_id);
    if (i == -1) {
        printf("Product %d does not exist.\n", product_id);
        return 0;
    }
    if (quantity <= 0) {
        printf("Stock-out quantity must be greater than zero.\n");
        return 0;
    }
    if (quantity > products[i].quantity) {
        printf("Cannot remove %d units. Only %d units are available.\n",
               quantity, products[i].quantity);
        return 0;
    }
    products[i].quantity -= quantity;
    record_transaction(product_id, "STOCK-OUT", quantity);
    printf("Removed %d units from product %d. New quantity: %d\n",
           quantity, product_id, products[i].quantity);
    return 1;
}

void stock_menu(void)
{
    int choice;
    for (;;) {
        printf("\n=== Stock Management ===\n");
        printf("1. Stock-in\n2. Stock-out\n0. Return to main menu\nChoose: ");
        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid input.\n");
            continue;
        }
        clear_input_buffer();
        if (choice == 0) return;
        if (choice == 1 || choice == 2) {
            int id = read_positive_int("Product ID: ");
            int quantity = read_positive_int("Quantity: ");
            if (choice == 1) stock_in(id, quantity);
            else stock_out(id, quantity);
        } else {
            printf("Invalid choice.\n");
        }
    }
}
