# Inventory & Sales Manager — CSE115 Group 09

A beginner-level, menu-driven inventory and sales program written in standard C (C11).

## Features
- Add products with unique IDs
- Display and search inventory
- Update product name, category, price, stock, and low-stock threshold
- Restock products
- Record sales only when enough stock is available
- View sales history and revenue summary
- Low-stock report
- Save and reload data using `inventory.csv` and `sales.csv`
- Validate numeric input and reject duplicate product IDs / comma-containing CSV fields

## Build and run
From the project folder:

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c -o inventory_manager
./inventory_manager
```

Windows (MinGW):

```powershell
gcc -std=c11 -Wall -Wextra -pedantic main.c -o inventory_manager.exe
.\inventory_manager.exe
```

No third-party libraries are required. The CSV files are created in the current working directory when you save or exit. On the first run, the program starts with an empty inventory.

## Important data-format limitation
Product names, categories, and date text must not contain commas because this educational version uses simple comma-separated files rather than a full quoted-CSV parser. Do not edit the CSV files while the program is running.

## Test procedure
Run the automated end-to-end smoke tests from the project folder:

```bash
python tests/test_smoke.py
```

The tests compile `main.c` with strict warnings enabled, then check product creation, duplicate-ID rejection, searching, sales, overselling protection, restocking, sales summaries, save/reload persistence, and clean handling of closed input. The test runner uses temporary folders so it does not alter your real inventory files.

For additional manual checks, use `tests/manual_test_cases.csv`. Record manual results only after running each case in the target environment.

## Academic integrity
This is an integration/reference build prepared to help the group finish the project. Every member must review the source, understand the functions, run the program, correct any issues, and cite AI assistance and other sources actually used according to the course rules. Do not claim tests or individual contributions that were not performed.
