# Inventory & Sales Manager — CSE115 Group 09

A beginner-level, menu-driven inventory and sales program written in standard C (C11).

## Team Members (CSE115, Section 4 — Group 09)
- **Niladri Das Chanchal** — Project Lead & Integration Engineer
- **Eashfee Ahmed** (ID: 2631221042) — Inventory Module Developer
- **Gourav Saha** (ID: 2633650042) — Data Persistence, Sales Module & QA

## Features
- Add products with unique IDs
- Display and search inventory
- Update product name, category, price, stock, and low-stock threshold
- Restock products
- Record sales only when enough stock is available
- View sales history and revenue summary
- Low-stock report
- Save and reload data using `inventory.csv` and `sales.csv`
- Validate numeric input, reject duplicate product IDs, and handle end-of-file input safely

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

## Source layout
`main.c` is the standalone integrated build and is the only source file in the build command above. The `support/` modules in the full repository contain earlier modular work with different structures and shared-data interfaces. They are retained as project/support material and must not be compiled together with this standalone `main.c`.

## Data-format limitation
Product names, categories, and date text must not contain commas because this educational version uses simple comma-separated files rather than a full quoted-CSV parser. Do not edit the CSV files while the program is running.

## Automated smoke tests
Run from the project folder:

```bash
python tests/test_smoke.py
```

The test runner compiles `main.c` with strict warnings enabled and checks product creation, duplicate-ID rejection, searching, sales, overselling protection, restocking, summaries, low-stock reporting, save/reload persistence, comma rejection, invalid numeric input, and end-of-file handling. It uses temporary folders so it does not alter your real inventory files.

For additional manual checks, use `tests/manual_test_cases.csv`. Record manual results only after running each case in the target environment.

## Academic integrity
This is an integration/reference build prepared to help the group finish the project. Every member must review the source, understand the functions, run the program, and cite AI assistance and other sources actually used according to the course rules. Do not claim tests or individual contributions that were not performed.
