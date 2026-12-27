# Inventory Management System

A menu-driven inventory management application written in standard C. It manages products, suppliers, stock movements, reports, searches, sorting and persistent CSV data.

## Features

- Product add, view, search, update and delete operations
- Supplier add, view, search, update and delete operations
- Validated stock-in and stock-out operations
- Supplier-reference and duplicate-ID validation
- Alphabetical, price and quantity sorting
- Low-stock, summary and highest/lowest-stock reports
- Timestamped inventory transaction history
- Atomic CSV save operations
- Separate modules and header files

## Project Structure

```text
Inventory-Management-System/
|-- src/
|-- include/
|-- data/
|-- tests/
|-- Makefile
|-- README.md
`-- .gitignore
```

## Build

Requirements: GCC or another C11-compatible compiler.

Windows (PowerShell or Command Prompt), from this directory:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/product.c src/supplier.c src/stock.c src/search.c src/reports.c src/transactions.c src/storage.c -o inventory.exe
```

Using Make:

```powershell
make
```

On systems without Make, use the GCC command above.

## Run

```powershell
.\inventory.exe
```

Run it from the project directory. The application reads and writes the CSV files in `data/`.

## Data Files

- `data/products.csv` contains product records.
- `data/suppliers.csv` contains supplier records.
- `data/transactions.csv` contains stock movement history.
- `data/config.csv` stores the next-ID reference values.

Data is saved when option 7 is selected or when the application exits. Text fields cannot contain commas because they are stored in CSV format.

