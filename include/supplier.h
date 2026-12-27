#ifndef SUPPLIER_H
#define SUPPLIER_H

#include "product.h"

#define SUPPLIER_NAME_LENGTH 50
#define CONTACT_LENGTH 25
#define EMAIL_LENGTH 50
#define ADDRESS_LENGTH 100

typedef struct {
    int id;
    char name[SUPPLIER_NAME_LENGTH];
    char contact[CONTACT_LENGTH];
    char email[EMAIL_LENGTH];
    char address[ADDRESS_LENGTH];
} Supplier;

extern Supplier suppliers[MAX_RECORDS];
extern int supplier_count;

int find_supplier_by_id(int id);
void supplier_menu(void);
void add_supplier(void);
void view_suppliers(void);
int search_supplier(void);
void update_supplier(void);
void delete_supplier(void);

#endif
