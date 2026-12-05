# Module Demo: Data Persistence & Quality Assurance
**Project:** Inventory & Sales Manager (CSE115 Group 09)  
**Author:** Gourav Saha (Data Persistence, Testing & QA)  
**Files:** `support/extract_data.h`, `support/extract_data.c`, `data/products.txt`, `data/sales.txt`, `data/Variables_format.txt`

---

## 1. What This Module Does
Without file persistence, all inventory and sales records vanish as soon as the program exits. This module provides standalone, reusable standard-C functions (`fopen`, `fgets`, `sscanf`, `fprintf`, `fclose`) that:
- Automatically load saved products and sales when the program starts.
- Validate every line read from disk (handling spaces in names, missing files, blank lines, duplicate IDs, and broken rows without crashing).
- Save updated inventory and sales history back to `data/` with write-error and close-error checking.

---

## 2. Module Data Flow
```text
Program Starts
   |
   v
extractProductData() & extractSalesData()
   |-- File missing?  --> Starts cleanly with 0 records (no crash)
   |-- Bad/dup line?  --> Prints [Warning], skips bad line, loads valid data
   |
   v
Inventory & Sales Modules Run in Memory
   |
   v
saveProductData() & saveSalesData()
   |
   v
Program Exits & Restarts --> Exact Stock & Revenue Reloaded
