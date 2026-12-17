# Module Demo: Data Persistence, Sales & Quality Assurance
**Project:** Inventory & Sales Manager (CSE115 Group 09)  
**Author:** Gourav Saha (Data Persistence, Sales Module, Testing & QA)  
**Files:** `support/shared_data.h`, `support/extract_data.h`, `support/extract_data.c`, `support/sales.h`, `support/sales.c`, `data/products.txt`, `data/sales.txt`, `data/Variables_format.txt`

---

## 1. What These Modules Do
- **Data Persistence (`extract_data.c/.h`):** Automatically loads saved products and sales from `data/` at startup, validates every CSV line (handling spaces in names, missing files, blank lines, duplicate IDs, and malformed rows without crashing), and saves updated records back to disk with write/close error checks.
- **Sales Module (`sales.c/.h`):** Handles recording sales (`recordSale`), viewing sales history (`displaySales`), and calculating total revenue (`totalRevenue`) using the shared arrays in `support/shared_data.h`. Blocks out-of-stock, oversell, zero, and negative quantities, preserves historical `unitPrice` snapshots, reduces inventory automatically, and saves both files immediately.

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

## 4. Clean Integration Functions
- **Persistence (`support/extract_data.h`):** `extractProductData()`, `saveProductData()`, `extractSalesData()`, `saveSalesData()`
- **Sales (`support/sales.h`):** `salesMenu()`, `recordSale()`, `displaySales()`, `calculateTotalRevenue()`, `totalRevenue()`

---

## 5. Quality Assurance Summary (`others/Test_plan.md` & `others/Gourav_Run_Output.txt`)
- **12 Persistence Unit Tests (`UT-01`–`UT-12`):** Executed and passed via `others/test_extract_data.c`.
- **Sales Module Checks:** Verified valid sale, exact-stock boundary sale, oversell rejection, zero/negative quantity rejection, revenue total, and restart persistence.
- **12 Integration Tests (`IT-01`–`IT-12`):** Ready to finalize once `main.c` merges all modules on `main`.
