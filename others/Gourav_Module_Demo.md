# Module Demo: Data Persistence & Quality Assurance
**Project:** Inventory & Sales Manager (CSE115 Group 09)  
**Author:** Gourav Saha (Data Persistence, Testing & QA)  
**Files:** `support/shared_data.h`, `support/extract_data.h`, `support/extract_data.c`, `data/products.txt`, `data/sales.txt`, `data/Variables_format.txt`

---

## 1. What This Module Does
Without file persistence, all inventory and sales records vanish as soon as the program exits. This module provides standalone, reusable standard-C functions (`fopen`, `fgets`, `sscanf`, `fprintf`, `fclose`) that:
- Automatically load saved products and sales when the program starts.
- Validate every line read from disk (handling spaces in names, missing files, blank lines, duplicate IDs, and broken rows without crashing).
- Save updated inventory and sales history back to `data/` with write-error and close-error checking.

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
    Inventory & Sales Modules Run in Memory (via shared_data.h)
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

## 4. Clean Integration Functions (`support/extract_data.h`)
- `int extractProductData(const char *filePath, Product products[], int maxProducts);`
- `bool saveProductData(const char *filePath, const Product products[], int count);`
- `int extractSalesData(const char *filePath, Sale sales[], int maxSales);`
- `bool saveSalesData(const char *filePath, const Sale sales[], int count);`

---

## 5. Quality Assurance Summary (`others/Test_plan.md`)
- **12 Persistence Unit Tests (`UT-01`–`UT-12`):** Executed and passed via `others/test_extract_data.c` (missing files, spaces in names, malformed lines, negative stock, zero price, commas, duplicate IDs, blank lines, and unwritable paths).
- **12 Integration Tests (`IT-01`–`IT-12`):** Ready to execute once `main.c` merges inventory, sales, and persistence modules.
