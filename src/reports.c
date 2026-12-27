#include <stdio.h>
#include "../include/reports.h"
#include "../include/product.h"

void inventory_summary(void)
{
    int i, total_quantity = 0;
    double valuation = 0.0;
    for (i = 0; i < product_count; ++i) {
        total_quantity += products[i].quantity;
        valuation += products[i].unit_price * products[i].quantity;
    }
    printf("\n=== Inventory Summary ===\n");
    printf("Registered products: %d\n", product_count);
    printf("Total available quantity: %d\n", total_quantity);
    printf("Total inventory valuation: %.2f\n", valuation);
}

void low_stock_report(void)
{
    int i, found = 0;
    printf("\n=== Low Stock Products ===\n");
    for (i = 0; i < product_count; ++i) {
        if (products[i].quantity <= products[i].reorder_level) {
            printf("ID: %d | %s | Quantity: %d | Reorder level: %d\n",
                   products[i].id, products[i].name,
                   products[i].quantity, products[i].reorder_level);
            found = 1;
        }
    }
    if (!found) printf("No products are at or below their reorder level.\n");
}

void highest_lowest_stock_report(void)
{
    int i, highest, lowest;
    if (product_count == 0) {
        printf("No products registered.\n");
        return;
    }
    highest = lowest = 0;
    for (i = 1; i < product_count; ++i) {
        if (products[i].quantity > products[highest].quantity) highest = i;
        if (products[i].quantity < products[lowest].quantity) lowest = i;
    }
    printf("\nHighest stock: ID %d | %s | Quantity %d\n",
           products[highest].id, products[highest].name, products[highest].quantity);
    printf("Lowest stock: ID %d | %s | Quantity %d\n",
           products[lowest].id, products[lowest].name, products[lowest].quantity);
}

void reports_menu(void)
{
    int choice;
    for (;;) {
        printf("\n=== Inventory Reports ===\n");
        printf("1. Inventory summary\n");
        printf("2. Low-stock report\n");
        printf("3. Highest and lowest stock\n");
        printf("0. Return to main menu\nChoose: ");
        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid input.\n");
            continue;
        }
        clear_input_buffer();
        if (choice == 0) return;
        if (choice == 1) inventory_summary();
        else if (choice == 2) low_stock_report();
        else if (choice == 3) highest_lowest_stock_report();
        else printf("Invalid choice.\n");
    }
}
