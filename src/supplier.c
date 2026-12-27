#include <stdio.h>
#include <string.h>
#include "../include/supplier.h"
#include "../include/product.h"

Supplier suppliers[MAX_RECORDS];
int supplier_count = 0;

int find_supplier_by_id(int id)
{
    int i;
    for (i = 0; i < supplier_count; ++i)
        if (suppliers[i].id == id) return i;
    return -1;
}

static int valid_text(const char *text)
{
    size_t i;
    if (text == NULL || text[0] == '\0') return 0;
    for (i = 0; text[i] != '\0'; ++i)
        if (text[i] == ',' || text[i] == '\n' || text[i] == '\r') return 0;
    return 1;
}

void add_supplier(void)
{
    Supplier s;
    char text[ADDRESS_LENGTH];
    if (supplier_count >= MAX_RECORDS) {
        printf("Cannot add more suppliers: the maximum is reached.\n");
        return;
    }
    for (;;) {
        s.id = read_positive_int("Supplier ID: ");
        if (find_supplier_by_id(s.id) == -1) break;
        printf("A supplier with ID %d already exists.\n", s.id);
    }
    for (;;) {
        printf("Supplier name: ");
        if (read_line(text, sizeof text) && valid_text(text)) break;
        printf("Invalid name.\n");
    }
    strncpy(s.name, text, SUPPLIER_NAME_LENGTH - 1);
    s.name[SUPPLIER_NAME_LENGTH - 1] = '\0';
    for (;;) {
        printf("Contact number: ");
        if (read_line(text, sizeof text) && valid_text(text)) break;
        printf("Invalid contact number.\n");
    }
    strncpy(s.contact, text, CONTACT_LENGTH - 1);
    s.contact[CONTACT_LENGTH - 1] = '\0';
    for (;;) {
        printf("Email: ");
        if (read_line(text, sizeof text) && valid_text(text)) break;
        printf("Invalid email.\n");
    }
    strncpy(s.email, text, EMAIL_LENGTH - 1);
    s.email[EMAIL_LENGTH - 1] = '\0';
    for (;;) {
        printf("Address: ");
        if (read_line(text, sizeof text) && valid_text(text)) break;
        printf("Invalid address.\n");
    }
    strncpy(s.address, text, ADDRESS_LENGTH - 1);
    s.address[ADDRESS_LENGTH - 1] = '\0';
    suppliers[supplier_count++] = s;
    printf("Supplier %d added successfully.\n", s.id);
}

void view_suppliers(void)
{
    int i;
    if (supplier_count == 0) {
        printf("No suppliers registered.\n");
        return;
    }
    printf("\n%-8s %-20s %-16s %-25s %-30s\n",
           "ID", "Name", "Contact", "Email", "Address");
    printf("------------------------------------------------------------------------------------------\n");
    for (i = 0; i < supplier_count; ++i)
        printf("%-8d %-20.20s %-16.16s %-25.25s %-30.30s\n",
               suppliers[i].id, suppliers[i].name, suppliers[i].contact,
               suppliers[i].email, suppliers[i].address);
}

int search_supplier(void)
{
    int choice, id, i;
    char name[SUPPLIER_NAME_LENGTH];
    printf("1. Search by ID\n2. Search by name\nChoose: ");
    if (scanf("%d", &choice) != 1) {
        clear_input_buffer();
        printf("Invalid choice.\n");
        return -1;
    }
    clear_input_buffer();
    if (choice == 1) {
        id = read_positive_int("Supplier ID: ");
        i = find_supplier_by_id(id);
        if (i == -1) {
            printf("Supplier not found.\n");
            return -1;
        }
        printf("ID: %d\nName: %s\nContact: %s\nEmail: %s\nAddress: %s\n",
               suppliers[i].id, suppliers[i].name, suppliers[i].contact,
               suppliers[i].email, suppliers[i].address);
        return i;
    }
    if (choice == 2) {
        printf("Supplier name (partial match): ");
        read_line(name, sizeof name);
        for (i = 0; i < supplier_count; ++i)
            if (strstr(suppliers[i].name, name) != NULL)
                printf("ID: %d | %s | Contact: %s | Email: %s | Address: %s\n",
                       suppliers[i].id, suppliers[i].name, suppliers[i].contact,
                       suppliers[i].email, suppliers[i].address);
        return -1;
    }
    printf("Invalid choice.\n");
    return -1;
}

void update_supplier(void)
{
    int id = read_positive_int("Supplier ID to update: ");
    int i = find_supplier_by_id(id);
    char text[ADDRESS_LENGTH];
    if (i == -1) {
        printf("Supplier not found.\n");
        return;
    }
    printf("New name (press Enter to keep %s): ", suppliers[i].name);
    if (read_line(text, sizeof text) && valid_text(text)) {
        strncpy(suppliers[i].name, text, SUPPLIER_NAME_LENGTH - 1);
        suppliers[i].name[SUPPLIER_NAME_LENGTH - 1] = '\0';
    }
    printf("New contact (press Enter to keep %s): ", suppliers[i].contact);
    if (read_line(text, sizeof text) && valid_text(text)) {
        strncpy(suppliers[i].contact, text, CONTACT_LENGTH - 1);
        suppliers[i].contact[CONTACT_LENGTH - 1] = '\0';
    }
    printf("New email (press Enter to keep %s): ", suppliers[i].email);
    if (read_line(text, sizeof text) && valid_text(text)) {
        strncpy(suppliers[i].email, text, EMAIL_LENGTH - 1);
        suppliers[i].email[EMAIL_LENGTH - 1] = '\0';
    }
    printf("New address (press Enter to keep %s): ", suppliers[i].address);
    if (read_line(text, sizeof text) && valid_text(text)) {
        strncpy(suppliers[i].address, text, ADDRESS_LENGTH - 1);
        suppliers[i].address[ADDRESS_LENGTH - 1] = '\0';
    }
    printf("Supplier updated successfully.\n");
}

void delete_supplier(void)
{
    int id = read_positive_int("Supplier ID to delete: ");
    int i = find_supplier_by_id(id);
    int j;
    if (i == -1) {
        printf("Supplier not found.\n");
        return;
    }
    for (j = 0; j < product_count; ++j) {
        if (products[j].supplier_id == id) {
            printf("Cannot delete supplier: product %d is assigned to it.\n", products[j].id);
            return;
        }
    }
    for (j = i; j < supplier_count - 1; ++j) suppliers[j] = suppliers[j + 1];
    --supplier_count;
    printf("Supplier %d deleted.\n", id);
}

void supplier_menu(void)
{
    int choice;
    for (;;) {
        printf("\n=== Supplier Management ===\n");
        printf("1. Add supplier\n2. View suppliers\n3. Search supplier\n");
        printf("4. Update supplier\n5. Delete supplier\n0. Return\nChoose: ");
        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Invalid input.\n");
            continue;
        }
        clear_input_buffer();
        if (choice == 0) return;
        if (choice == 1) add_supplier();
        else if (choice == 2) view_suppliers();
        else if (choice == 3) search_supplier();
        else if (choice == 4) update_supplier();
        else if (choice == 5) delete_supplier();
        else printf("Invalid choice.\n");
    }
}
