#include <stdio.h>
#include <string.h>
#include "../include/product.h"
#include "../include/supplier.h"

Product products[MAX_RECORDS];
int product_count = 0;

void clear_input_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void trim_newline(char *text)
{
    size_t n;
    if (text == NULL) return;
    n = strlen(text);
    while (n > 0 && (text[n - 1] == '\n' || text[n - 1] == '\r'))
        text[--n] = '\0';
}

int read_line(char *buffer, size_t size)
{
    if (fgets(buffer, (int)size, stdin) == NULL) return 0;
    trim_newline(buffer);
    return 1;
}

int read_positive_int(const char *prompt)
{
    int value;
    for (;;) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) {
            clear_input_buffer();
            if (value > 0) return value;
        } else {
            clear_input_buffer();
        }
        printf("Invalid input: enter a whole number greater than zero.\n");
    }
}

int read_non_negative_int(const char *prompt)
{
    int value;
    for (;;) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) {
            clear_input_buffer();
            if (value >= 0) return value;
        } else {
            clear_input_buffer();
        }
        printf("Invalid input: enter a whole number of zero or more.\n");
    }
}

double read_non_negative_double(const char *prompt)
{
    double value;
    for (;;) {
        printf("%s", prompt);
        if (scanf("%lf", &value) == 1) {
            clear_input_buffer();
            if (value >= 0.0) return value;
        } else {
            clear_input_buffer();
        }
        printf("Invalid input: enter a price of zero or more.\n");
    }
}

int find_product_by_id(int id)
{
    int i;
    for (i = 0; i < product_count; ++i)
        if (products[i].id == id) return i;
    return -1;
}

int get_valid_product_id(const char *prompt)
{
    for (;;) {
        int id = read_positive_int(prompt);
        if (find_product_by_id(id) == -1) return id;
        printf("A product with ID %d already exists.\n", id);
    }
}

static int valid_text(const char *text)
{
    size_t i;
    if (text == NULL || text[0] == '\0') return 0;
    for (i = 0; text[i] != '\0'; ++i)
        if (text[i] == ',' || text[i] == '\n' || text[i] == '\r') return 0;
    return 1;
}

void add_product(void)
{
    Product p;
    char text[100];
    if (product_count >= MAX_RECORDS) {
        printf("Cannot add more products: the maximum is reached.\n");
        return;
    }
    p.id = get_valid_product_id("Product ID: ");
    for (;;) {
        printf("Product name: ");
        if (read_line(text, sizeof text) && valid_text(text)) break;
        printf("Invalid name: names cannot be blank or contain commas.\n");
    }
    strncpy(p.name, text, NAME_LENGTH - 1);
    p.name[NAME_LENGTH - 1] = '\0';
    for (;;) {
        printf("Category: ");
        if (read_line(text, sizeof text) && valid_text(text)) break;
        printf("Invalid category: categories cannot be blank or contain commas.\n");
    }
    strncpy(p.category, text, CATEGORY_LENGTH - 1);
    p.category[CATEGORY_LENGTH - 1] = '\0';
    p.unit_price = read_non_negative_double("Unit price: ");
    p.quantity = read_non_negative_int("Available quantity: ");
    p.reorder_level = read_non_negative_int("Reorder level: ");
    for (;;) {
        p.supplier_id = read_positive_int("Supplier ID: ");
        if (find_supplier_by_id(p.supplier_id) != -1) break;
        printf("Supplier ID %d does not exist. Add the supplier first.\n", p.supplier_id);
    }
    products[product_count++] = p;
    printf("Product %d added successfully.\n", p.id);
}

void view_products(void)
{
    int i;
    if (product_count == 0) {
        printf("No products registered.\n");
        return;
    }
    printf("\n%-8s %-20s %-16s %12s %10s %12s %12s\n",
           "ID", "Name", "Category", "Unit Price", "Quantity", "Supplier", "Reorder");
    printf("--------------------------------------------------------------------------------\n");
    for (i = 0; i < product_count; ++i)
        printf("%-8d %-20.20s %-16.16s %12.2f %10d %12d %12d\n",
               products[i].id, products[i].name, products[i].category,
               products[i].unit_price, products[i].quantity,
               products[i].supplier_id, products[i].reorder_level);
}

int search_product(void)
{
    int choice, id, i;
    char name[NAME_LENGTH];
    printf("1. Search by ID\n2. Search by name\nChoose: ");
    if (scanf("%d", &choice) != 1) {
        clear_input_buffer();
        printf("Invalid choice.\n");
        return -1;
    }
    clear_input_buffer();
    if (choice == 1) {
        id = read_positive_int("Product ID: ");
        i = find_product_by_id(id);
        if (i == -1) {
            printf("Product not found.\n");
            return -1;
        }
        printf("ID: %d\nName: %s\nCategory: %s\nUnit price: %.2f\n"
               "Quantity: %d\nSupplier ID: %d\nReorder level: %d\n",
               products[i].id, products[i].name, products[i].category,
               products[i].unit_price, products[i].quantity,
               products[i].supplier_id, products[i].reorder_level);
        return i;
    }
    if (choice == 2) {
        printf("Product name (partial match): ");
        read_line(name, sizeof name);
        for (i = 0; i < product_count; ++i)
            if (strstr(products[i].name, name) != NULL)
                printf("ID: %d | %s | Category: %s | Price: %.2f | Quantity: %d\n",
                       products[i].id, products[i].name, products[i].category,
                       products[i].unit_price, products[i].quantity);
        return -1;
    }
    printf("Invalid choice.\n");
    return -1;
}

void update_product(void)
{
    int id = read_positive_int("Product ID to update: ");
    int i = find_product_by_id(id);
    char text[NAME_LENGTH];
    if (i == -1) {
        printf("Product not found.\n");
        return;
    }
    printf("New name (press Enter to keep %s): ", products[i].name);
    if (read_line(text, sizeof text) && valid_text(text)) {
        strncpy(products[i].name, text, NAME_LENGTH - 1);
        products[i].name[NAME_LENGTH - 1] = '\0';
    }
    printf("New category (press Enter to keep %s): ", products[i].category);
    if (read_line(text, sizeof text) && valid_text(text)) {
        strncpy(products[i].category, text, CATEGORY_LENGTH - 1);
        products[i].category[CATEGORY_LENGTH - 1] = '\0';
    }
    printf("New unit price (current %.2f; enter -1 to keep): ", products[i].unit_price);
    {
        double price;
        if (scanf("%lf", &price) == 1) {
            clear_input_buffer();
            if (price >= 0.0) products[i].unit_price = price;
        } else clear_input_buffer();
    }
    printf("New quantity (enter -1 to keep %d): ", products[i].quantity);
    {
        int quantity;
        if (scanf("%d", &quantity) == 1) {
            clear_input_buffer();
            if (quantity >= 0) products[i].quantity = quantity;
        } else clear_input_buffer();
    }
    printf("New reorder level (enter -1 to keep %d): ", products[i].reorder_level);
    {
        int level;
        if (scanf("%d", &level) == 1) {
            clear_input_buffer();
            if (level >= 0) products[i].reorder_level = level;
        } else clear_input_buffer();
    }
    printf("New supplier ID (enter 0 to keep %d): ", products[i].supplier_id);
    {
        int supplier_id;
        if (scanf("%d", &supplier_id) == 1) {
            clear_input_buffer();
            if (supplier_id > 0 && find_supplier_by_id(supplier_id) != -1)
                products[i].supplier_id = supplier_id;
            else if (supplier_id > 0)
                printf("Supplier ID %d does not exist. Supplier not changed.\n", supplier_id);
        } else clear_input_buffer();
    }
    printf("Product updated successfully.\n");
}

void delete_product(void)
{
    int id = read_positive_int("Product ID to delete: ");
    int i = find_product_by_id(id);
    int j;
    if (i == -1) {
        printf("Product not found.\n");
        return;
    }
    for (j = i; j < product_count - 1; ++j) products[j] = products[j + 1];
    --product_count;
    printf("Product %d deleted.\n", id);
}

void product_menu(void)
{
    int choice;
    for (;;) {
        printf("\n=== Product Management ===\n");
        printf("1. Add product\n2. View products\n3. Search product\n");
        printf("4. Update product\n5. Delete product\n0. Return\nChoose: ");
        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid input.\n");
            continue;
        }
        clear_input_buffer();
        if (choice == 0) return;
        if (choice == 1) add_product();
        else if (choice == 2) view_products();
        else if (choice == 3) search_product();
        else if (choice == 4) update_product();
        else if (choice == 5) delete_product();
        else printf("Invalid choice.\n");
    }
}
