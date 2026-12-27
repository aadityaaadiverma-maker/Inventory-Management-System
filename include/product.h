#ifndef PRODUCT_H
#define PRODUCT_H

#define MAX_RECORDS 1000
#define NAME_LENGTH 50
#define CATEGORY_LENGTH 50

typedef struct {
    int id;
    char name[NAME_LENGTH];
    char category[CATEGORY_LENGTH];
    double unit_price;
    int quantity;
    int supplier_id;
    int reorder_level;
} Product;

extern Product products[MAX_RECORDS];
extern int product_count;

int get_valid_product_id(const char *prompt);
int find_product_by_id(int id);
void clear_input_buffer(void);
void trim_newline(char *text);
int read_line(char *buffer, size_t size);
int read_positive_int(const char *prompt);
int read_non_negative_int(const char *prompt);
double read_non_negative_double(const char *prompt);

void product_menu(void);
void add_product(void);
void view_products(void);
int search_product(void);
void update_product(void);
void delete_product(void);

#endif
