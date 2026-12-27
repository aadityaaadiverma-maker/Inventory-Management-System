#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/storage.h"
#include "../include/product.h"
#include "../include/supplier.h"
#include "../include/transactions.h"

static char data_dir[260] = "data";

const char *data_directory(void)
{
    return data_dir;
}

static void make_path(char *output, size_t size, const char *filename)
{
    snprintf(output, size, "%s/%s", data_dir, filename);
}

static int file_exists(const char *path)
{
    FILE *file = fopen(path, "r");
    if (file == NULL) return 0;
    fclose(file);
    return 1;
}

static int choose_data_directory(void)
{
    char test_path[280];
    snprintf(test_path, sizeof(test_path), "data/config.csv");
    if (file_exists(test_path) || file_exists("data/products.csv")) {
        snprintf(data_dir, sizeof(data_dir), "data");
        return 1;
    }
    snprintf(test_path, sizeof(test_path), "../data/config.csv");
    if (file_exists(test_path) || file_exists("../data/products.csv")) {
        snprintf(data_dir, sizeof(data_dir), "../data");
        return 1;
    }
    snprintf(data_dir, sizeof(data_dir), "data");
    return 1;
}

static void load_products(void)
{
    char path[300], line[512];
    FILE *file;
    product_count = 0;
    make_path(path, sizeof(path), "products.csv");
    file = fopen(path, "r");
    if (file == NULL) {
        printf("No existing product file found at %s; starting with an empty product list.\n", path);
        return;
    }
    while (fgets(line, sizeof(line), file) != NULL && product_count < MAX_RECORDS) {
        Product p;
        if (strstr(line, "product_id") == line) continue;
        if (sscanf(line, "%d,%49[^,],%49[^,],%lf,%d,%d,%d",
                   &p.id, p.name, p.category, &p.unit_price,
                   &p.quantity, &p.supplier_id, &p.reorder_level) == 7) {
            trim_newline(p.name);
            trim_newline(p.category);
            products[product_count++] = p;
        } else {
            fprintf(stderr, "Warning: skipped malformed product record in %s.\n", path);
        }
    }
    if (ferror(file)) fprintf(stderr, "Error while reading %s.\n", path);
    fclose(file);
}

static void load_suppliers(void)
{
    char path[300], line[512];
    FILE *file;
    supplier_count = 0;
    make_path(path, sizeof(path), "suppliers.csv");
    file = fopen(path, "r");
    if (file == NULL) {
        printf("No existing supplier file found at %s; starting with an empty supplier list.\n", path);
        return;
    }
    while (fgets(line, sizeof(line), file) != NULL && supplier_count < MAX_RECORDS) {
        Supplier s;
        if (strstr(line, "supplier_id") == line) continue;
        if (sscanf(line, "%d,%49[^,],%24[^,],%49[^,],%99[^\r\n]",
                   &s.id, s.name, s.contact, s.email, s.address) == 5) {
            suppliers[supplier_count++] = s;
        } else {
            fprintf(stderr, "Warning: skipped malformed supplier record in %s.\n", path);
        }
    }
    if (ferror(file)) fprintf(stderr, "Error while reading %s.\n", path);
    fclose(file);
}

static void load_transactions(void)
{
    char path[300], line[300];
    FILE *file;
    transaction_count = 0;
    make_path(path, sizeof(path), "transactions.csv");
    file = fopen(path, "r");
    if (file == NULL) return;
    while (fgets(line, sizeof(line), file) != NULL && transaction_count < TRANSACTION_COUNT) {
        Transaction t;
        if (strstr(line, "transaction_id") == line) continue;
        if (sscanf(line, "%d,%d,%11[^,],%d,%19[^\r\n]",
                   &t.id, &t.product_id, t.type, &t.quantity, t.date) == 5) {
            transactions[transaction_count++] = t;
        } else {
            fprintf(stderr, "Warning: skipped malformed transaction record in %s.\n", path);
        }
    }
    if (ferror(file)) fprintf(stderr, "Error while reading %s.\n", path);
    fclose(file);
}

int initialize_storage(void)
{
    if (!choose_data_directory()) {
        fprintf(stderr, "Error: cannot create or access the data directory.\n");
        return 0;
    }
    load_suppliers();
    load_products();
    load_transactions();
    return 1;
}

static int atomic_save_file(const char *filename, int (*write_file)(FILE *))
{
    char target[300], temporary[320];
    FILE *file;
    int ok;
    make_path(target, sizeof(target), filename);
    snprintf(temporary, sizeof(temporary), "%s.tmp", target);
    file = fopen(temporary, "w");
    if (file == NULL) {
        fprintf(stderr, "Error: cannot open %s for writing.\n", temporary);
        return 0;
    }
    ok = write_file(file);
    if (ferror(file)) {
        fprintf(stderr, "Error: write failure while saving %s.\n", target);
        ok = 0;
    }
    if (fclose(file) != 0) {
        fprintf(stderr, "Error: could not close %s after saving.\n", temporary);
        ok = 0;
    }
    if (!ok) {
        remove(temporary);
        return 0;
    }
    if (remove(target) != 0 && file_exists(target)) {
        fprintf(stderr, "Error: could not replace %s.\n", target);
        remove(temporary);
        return 0;
    }
    if (rename(temporary, target) != 0) {
        fprintf(stderr, "Error: could not finalize save of %s.\n", target);
        return 0;
    }
    return 1;
}

static int write_suppliers(FILE *file)
{
    int i;
    if (fprintf(file, "supplier_id,name,contact,email,address\n") < 0) return 0;
    for (i = 0; i < supplier_count; ++i) {
        if (fprintf(file, "%d,%s,%s,%s,%s\n",
                    suppliers[i].id, suppliers[i].name,
                    suppliers[i].contact, suppliers[i].email,
                    suppliers[i].address) < 0) return 0;
    }
    return 1;
}

static int write_products(FILE *file)
{
    int i;
    if (fprintf(file, "product_id,name,category,unit_price,quantity,supplier_id,reorder_level\n") < 0) return 0;
    for (i = 0; i < product_count; ++i) {
        if (fprintf(file, "%d,%s,%s,%.2f,%d,%d,%d\n",
                    products[i].id, products[i].name, products[i].category,
                    products[i].unit_price, products[i].quantity,
                    products[i].supplier_id, products[i].reorder_level) < 0) return 0;
    }
    return 1;
}

static int write_transactions(FILE *file)
{
    int i;
    if (fprintf(file, "transaction_id,product_id,type,quantity,date\n") < 0) return 0;
    for (i = 0; i < transaction_count; ++i) {
        if (fprintf(file, "%d,%d,%s,%d,%s\n",
                    transactions[i].id, transactions[i].product_id,
                    transactions[i].type, transactions[i].quantity,
                    transactions[i].date) < 0) return 0;
    }
    return 1;
}

static int write_config(FILE *file)
{
    int next_product = 1, next_supplier = 1, next_transaction = 1;
    int i;
    for (i = 0; i < product_count; ++i) {
        if (products[i].id >= next_product) next_product = products[i].id + 1;
    }
    for (i = 0; i < supplier_count; ++i) {
        if (suppliers[i].id >= next_supplier) next_supplier = suppliers[i].id + 1;
    }
    for (i = 0; i < transaction_count; ++i) {
        if (transactions[i].id >= next_transaction) next_transaction = transactions[i].id + 1;
    }
    return fprintf(file, "next_product_id=%d\nnext_supplier_id=%d\nnext_transaction_id=%d\n",
                   next_product, next_supplier, next_transaction) >= 0;
}

int save_all_data(void)
{
    int ok = 1;
    ok &= atomic_save_file("suppliers.csv", write_suppliers);
    ok &= atomic_save_file("products.csv", write_products);
    ok &= atomic_save_file("transactions.csv", write_transactions);
    ok &= atomic_save_file("config.csv", write_config);
    if (ok) printf("All inventory data saved successfully.\n");
    else fprintf(stderr, "One or more data files could not be saved.\n");
    return ok;
}

void storage_status(void)
{
    char path[300];
    make_path(path, sizeof(path), "config.csv");
    printf("Data directory: %s\n", data_dir);
    printf("Configuration file: %s\n", path);
}
