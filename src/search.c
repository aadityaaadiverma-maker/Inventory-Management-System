#include <stdio.h>
#include <string.h>
#include "../include/search.h"
#include "../include/product.h"
#include "../include/supplier.h"

void search_product_by_name(void)
{
    char name[NAME_LENGTH];
    int i, found = 0;
    printf("Product name (partial match): ");
    read_line(name, sizeof(name));
    for (i = 0; i < product_count; ++i) {
        if (strstr(products[i].name, name) != NULL) {
            printf("ID: %d | %s | Category: %s | Price: %.2f | Quantity: %d\n",
                   products[i].id, products[i].name, products[i].category,
                   products[i].unit_price, products[i].quantity);
            found = 1;
        }
    }
    if (!found) printf("No matching products found.\n");
}

static void swap_products(Product *a, Product *b)
{
    Product temp = *a;
    *a = *b;
    *b = temp;
}

void sort_products_by_name(void)
{
    int i, j;
    for (i = 0; i < product_count - 1; ++i) {
        for (j = i + 1; j < product_count; ++j) {
            if (strcmp(products[i].name, products[j].name) > 0) {
                swap_products(&products[i], &products[j]);
            }
        }
    }
    printf("Products sorted alphabetically by name.\n");
    view_products();
}

void sort_products_by_price(void)
{
    int i, j;
    for (i = 0; i < product_count - 1; ++i) {
        for (j = i + 1; j < product_count; ++j) {
            if (products[i].unit_price > products[j].unit_price) {
                swap_products(&products[i], &products[j]);
            }
        }
    }
    printf("Products sorted by unit price (ascending).\n");
    view_products();
}

void sort_products_by_quantity(void)
{
    int i, j;
    for (i = 0; i < product_count - 1; ++i) {
        for (j = i + 1; j < product_count; ++j) {
            if (products[i].quantity > products[j].quantity) {
                swap_products(&products[i], &products[j]);
            }
        }
    }
    printf("Products sorted by available quantity (ascending).\n");
    view_products();
}

void search_supplier_by_name(void)
{
    char name[SUPPLIER_NAME_LENGTH];
    int i, found = 0;
    printf("Supplier name (partial match): ");
    read_line(name, sizeof(name));
    for (i = 0; i < supplier_count; ++i) {
        if (strstr(suppliers[i].name, name) != NULL) {
            printf("ID: %d | %s | Contact: %s | Email: %s | Address: %s\n",
                   suppliers[i].id, suppliers[i].name, suppliers[i].contact,
                   suppliers[i].email, suppliers[i].address);
            found = 1;
        }
    }
    if (!found) printf("No matching suppliers found.\n");
}

void search_menu(void)
{
    int choice;
    for (;;) {
        printf("\n=== Search and Sorting ===\n");
        printf("1. Search product by ID or name\n");
        printf("2. Search supplier by ID or name\n");
        printf("3. Sort products by name\n");
        printf("4. Sort products by price\n");
        printf("5. Sort products by quantity\n");
        printf("0. Return to main menu\nChoose: ");
        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid input.\n");
            continue;
        }
        clear_input_buffer();
        if (choice == 0) return;
        if (choice == 1) search_product();
        else if (choice == 2) search_supplier();
        else if (choice == 3) sort_products_by_name();
        else if (choice == 4) sort_products_by_price();
        else if (choice == 5) sort_products_by_quantity();
        else printf("Invalid choice.\n");
    }
}
