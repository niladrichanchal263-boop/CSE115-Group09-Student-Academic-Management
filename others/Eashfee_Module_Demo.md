# Module Demo: Inventory Management
**Project:** Inventory & Sales Manager (CSE115, Section 4 — Group 09)  
**Author:** Eashfee Ahmed (ID: 2631221042) — Inventory Module Developer  
**Files:** `support/inventory.h`, `support/inventory.c`

> **Submission Note:** For final submission, the team kept the standalone `main.c` build (`inventory.csv`). The modular files documented here remain in `support/` as tested component work and must not be compiled together with `main.c`.

---

## 1. What This Module Does
The Inventory Management module handles all product catalog operations in memory using the shared `products[]` array and `productCount` defined in `support/shared_data.h`. Every change is validated before updating memory and saved immediately to `data/products.txt` via `saveProductData()` so inventory stays synced with the Sales module and persists across restarts.

Key features:
- **View All Products (`displayProducts`):** Prints a formatted table of all products with ID, Name, Price, and Quantity.
- **Add New Product (`addProduct`):** Checks capacity (`MAX_PRODUCTS`), blocks duplicate or invalid IDs, validates CSV-safe names (no commas/empty strings), checks positive price and non-negative stock, and auto-saves.
- **Search Product (`searchProduct`):** Looks up any product by ID using `findProductById()` and displays its full details.
- **Update Product (`updateProduct`):** Updates an existing product's name and unit price without altering past sales records, then saves to disk.
- **Restock Product (`restockProduct`):** Adds a positive quantity to an existing product's stock and saves to disk.
- **Input Safety:** Flushes `stdin` via `clearStdinBuffer()` after numeric inputs and long product names to prevent buffer-overflow or infinite-loop bugs.

---

## 2. Module Data Flow

    Main Menu (Modular Interface)
       |
       v
    inventoryMenu()
       |-- 1. displayProducts() --> Prints current products[] table
       |-- 2. addProduct()      --> Validates ID/Name/Price/Qty --> products[] --> saveProductData()
       |-- 3. searchProduct()   --> findProductById()           --> Prints product details
       |-- 4. updateProduct()   --> Validates Name/Price        --> products[] --> saveProductData()
       |-- 5. restockProduct()  --> Adds positive quantity      --> products[] --> saveProductData()
       |-- 0. Back to Main Menu

---

## 3. Sample Input & Output

**Adding a New Product (Option 2):**

    --- Add New Product ---
    Enter Product ID: 106
    Enter Product Name: Gel Pen
    Enter Product Price: 20.00
    Enter Initial Quantity: 50

    [Success] Product 'Gel Pen' (ID 106) added and saved to disk!

**Duplicate ID Protection:**

    Enter Product ID: 101
    [Error] Product ID 101 already exists.

**Restocking Existing Product (Option 5):**

    --- Restock Product ---
    Enter Product ID to restock: 103
    Current Quantity for 'Stapler Machine': 10
    Enter Quantity to Add: 5

    [Success] Restocked 5 units. New Quantity for 'Stapler Machine': 15 (Saved to disk).

---

## 4. Clean Integration Functions (`support/inventory.h`)
- `void inventoryMenu(void);`
- `int findProductById(int targetId);`
- `void addProduct(void);`
- `void displayProducts(void);`
- `void searchProduct(void);`
- `void updateProduct(void);`
- `void restockProduct(void);`

---

## 5. Verification Summary (`others/Eashfee_Run_Output.txt`)
- Compiles cleanly with `support/shared_data.h`, `support/extract_data.c`, and `support/sales.c` with **0 errors and 0 warnings** (`-std=c11 -Wall -Wextra -pedantic`).
- Verified all 7 inventory test cases: display, add, duplicate ID rejection, missing ID search, update, restock, and long-name / invalid-input buffer handling.
