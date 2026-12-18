# Module Demo: Data Persistence, Sales & Quality Assurance
**Project:** Inventory & Sales Manager (CSE115, Section 4 — Group 09)  
**Author:** Gourav Saha (ID: 2633650042) — Data Persistence, Sales Module, Testing & QA  
**Modular Files:** `support/shared_data.h`, `support/extract_data.h`, `support/extract_data.c`, `support/sales.h`, `support/sales.c`, `data/products.txt`, `data/sales.txt`, `data/Variables_format.txt`

> **Submission Note:** For final submission, the team kept the standalone `main.c` build (`inventory.csv` and `sales.csv`). The modular files documented here remain in `support/` as tested component work and must not be compiled together with `main.c`.

---

## 1. What These Modules Do
- **Data Persistence (`extract_data.c/.h`):** Automatically loads saved products and sales from `data/` at startup, validates every CSV line (handling spaces in names, missing files, blank lines, duplicate product IDs, and malformed rows without crashing), and saves updated records back to disk with write/close error checks.
- **Sales Module (`sales.c/.h`):** Handles recording sales (`recordSale`), viewing sales history (`displaySales`), and calculating total revenue (`totalRevenue`) using the shared arrays in `support/shared_data.h`. Blocks out-of-stock, oversell, zero, and negative quantities, preserves historical `unitPrice` snapshots, reduces inventory automatically, and saves both files.

---

## 2. Module Data Flow

    Program Starts
       |
       v
    extractProductData() & extractSalesData()
       |-- File missing?  --> Starts cleanly with 0 records (no crash)
       |-- Bad/dup line?  --> Prints [Warning], skips bad line, loads valid data
       |
       v
    Inventory (Eashfee) & Sales (Gourav) Run on Shared Arrays (shared_data.h)
       |
       v
    saveProductData() & saveSalesData()
       |
       v
    Program Exits & Restarts --> Exact Stock & Revenue Reloaded

---

## 3. Sample Input & Output

**Stored File (`data/products.txt`):**

    101, Ballpoint Pen, 15.50, 40
    102, A4 Notebook, 85.00, 25
    103, Stapler Machine, 180.00, 10
    104, Whiteboard Marker, 45.00, 30
    105, Scientific Calculator, 1250.00, 8

**Normal Startup Output:**

    [Info] Loaded 5 product(s) from 'data/products.txt'.
    [Info] Loaded 0 sale(s) from 'data/sales.txt'.

**Corrupted / Duplicate File Recovery Output:**

    [Warning] Malformed product record at line 6 skipped.
    [Warning] Duplicate product ID 101 at line 7 skipped.
    [Info] Loaded 5 product(s) from 'data/products.txt' (2 invalid/duplicate line(s) skipped).

---

## 4. Module Interfaces
- **Persistence (`support/extract_data.h`):** `extractProductData()`, `saveProductData()`, `extractSalesData()`, `saveSalesData()`
- **Sales (`support/sales.h`):** `salesMenu()`, `recordSale()`, `displaySales()`, `calculateTotalRevenue()`, `totalRevenue()`

---

## 5. Quality Assurance Summary
- **Modular Persistence Unit Tests (`UT-01`–`UT-12`):** 12/12 PASSED via `others/test_extract_data.c` in Windows Code::Blocks (GNU GCC Compiler).
- **Full System Integration Tests (`IT-01`–`IT-12`):** 12/12 PASSED on Linux GCC 12.2.0 (`-std=c11 -Wall -Wextra -pedantic`) using both a temporary `main()` wrapper around `support/` (not committed) and equivalent scenarios on standalone `main.c`. Key `main.c` differences vs. `support/`: extra `category`, `low_stock_threshold`, and optional `date` prompts; manual save via Option `10` or `0`; `MAX_PRODUCTS` is `500` instead of `100`; out-of-stock prompts quantity before cancelling; qty `0`/`-4` re-prompts in a loop (so `IT-10` reloads `6` products and `3` sales, including the valid retry from `IT-08`).
- **Submitted Standalone `main.c` Automated & Manual Checks:** Compiled with 0 errors and 0 warnings; `tests/test_smoke.py` passed 14/14 checks, `T01`–`T12` passed 12/12, and ASan/UBSan reported zero errors (Linux GCC 12.2.0).
- **Windows Code::Blocks Spot-Check:** Verified startup reload (`Loaded 1 product(s) and 1 sale(s).`) and `Add Product` (ID `106`) on standalone `main.c`.
