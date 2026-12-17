# Inventory & Sales Manager
## CSE115 — Group 09

> **Draft for the group to review.** Confirm the active member list, section/instructor details, contribution descriptions, and required formatting before submission. The team must replace all placeholders and record only tests actually performed.

## Abstract
Inventory & Sales Manager is a menu-driven console application written in the C programming language. It is designed to demonstrate basic inventory control and sales tracking using structures, arrays, functions, input validation, calculations, and file handling. The program supports product creation, searching, updating, restocking, sale recording, sales history, revenue summaries, low-stock reporting, and CSV-based data persistence. The main consistency rule is that a sale is recorded only after confirming that the product exists and sufficient stock is available.

## 1. Introduction
Small retail operations need to know which products are available, how much stock remains, and how sales affect inventory. Manual tracking can lead to duplicate records or incorrect stock totals. This project demonstrates a small C-based solution to these basic problems. It is an educational console application rather than a production inventory platform.

### 1.1 Objectives
- Maintain a list of products with unique numeric IDs.
- Add, display, search, and update product records.
- Restock products and maintain stock quantities.
- Record sales only when sufficient stock is available.
- Display sales history and calculate basic revenue totals.
- Identify products at or below a low-stock threshold.
- Save and reload product and sales data using CSV files.

### 1.2 Scope
The application is a single-user, menu-driven C program. It does not include user accounts, a graphical interface, online payments, database-server access, tax/discount calculations, or concurrent multi-user access.

## 2. Requirements

### 2.1 Functional requirements
1. Add a product with an ID, name, category, price, quantity, and low-stock threshold.
2. Reject a duplicate product ID.
3. Display all stored products and search for a product by ID.
4. Update a product's name, category, price, quantity, or low-stock threshold.
5. Increase stock through the restock operation.
6. Record a sale after validating the product and requested quantity.
7. Reject a sale when the requested quantity exceeds available stock.
8. Display sales history and calculate transaction count, units sold, and recorded revenue.
9. Display products whose stock is less than or equal to the configured threshold.
10. Save and reload inventory and sales records.

### 2.2 Non-functional requirements
- Use standard C without third-party runtime libraries.
- Compile with a C11-compatible compiler.
- Provide a clear text-based menu.
- Validate numeric input and common invalid entries.
- Keep one shared in-memory product array and one shared sales array.

## 3. Design

### 3.1 Data structures
The `Product` structure stores `id`, `name`, `category`, `price`, `quantity`, and `low_stock_threshold`. The `Sale` structure stores `sale_id`, `product_id`, `product_name`, `quantity`, `unit_price`, `total`, and `date`. Fixed-size arrays hold up to 500 products and 2,000 sales records.

### 3.2 Program flow
At startup, the program attempts to load `inventory.csv` and `sales.csv`. It then repeatedly displays the main menu and runs the selected operation. After an operation, the user returns to the menu. The save option writes both data sets, and the exit option saves before terminating.

### 3.3 Sales consistency
The sales operation first checks that the product exists and that the requested quantity is positive and no greater than available stock. It collects the sale date and prepares the record before changing the arrays. Only after validation does it append the sale record and reduce product stock. An invalid or oversized sale leaves the stock and sales history unchanged.

## 4. Implementation

### 4.1 Inventory functions
The inventory functions add products, list all products, search by ID, update selected fields, and restock existing products. Product IDs must be unique. Product names and categories must be non-empty and cannot contain commas because the current file format uses simple comma-separated records.

### 4.2 Sales functions
The sales function finds the selected product, checks available stock, calculates the transaction total, records the product name and unit price at the time of sale, and deducts the sold quantity. The stored unit price ensures that an earlier sale retains its original recorded value if the product price is changed later.

### 4.3 Reports
The sales history displays each transaction. The sales summary calculates the number of transactions, total units sold, and sum of recorded sale totals. The low-stock report lists products whose current quantity is less than or equal to their warning threshold.

### 4.4 File handling
The application stores product records in `inventory.csv` and sale records in `sales.csv`, in the current working directory. It creates these files when the user saves or exits. If the files do not exist on the first run, the application starts with empty arrays. The current CSV format does not support commas inside text fields.

## 5. Testing
The repository includes `tests/manual_test_cases.csv` with cases for product creation, duplicate IDs, search, sales, overselling, restocking, summary calculations, low-stock reporting, invalid input, and persistence.

**Local verification performed while preparing this draft:** the source compiled with `gcc -std=c11 -Wall -Wextra -pedantic`. A scripted smoke test added a product, recorded a valid sale, rejected an oversell, saved the files, restarted the program, and confirmed that the reduced stock and sale record reloaded. The team must independently run the full manual test list on the submission machine and record actual results, tester names, and dates. This smoke test is not a substitute for the complete test plan.

## 6. Limitations and Future Improvements
The program uses fixed-size arrays and simple CSV parsing. Text fields cannot contain commas, date strings are not checked for calendar validity, and there is no authentication or multi-user protection. Future improvements could include a quoted-CSV parser, stronger file validation, product deletion, date validation, automated tests, and a modular multi-file design after the interfaces are agreed.

## 7. Team Contributions

> **Complete this section with the actual active members and their real work. Do not list a member who left as an active presenter or claim that someone completed code they did not complete.**

| Member | Actual contribution to confirm with the group |
|---|---|
| [Full name] | [Specific code, testing, documentation, or presentation work actually completed] |
| [Full name] | [Specific code, testing, documentation, or presentation work actually completed] |
| [Full name] | [Specific code, testing, documentation, or presentation work actually completed] |

## 8. Conclusion
Inventory & Sales Manager demonstrates how C structures and arrays can be used to maintain product and sales records. It connects stock management with sales validation, reporting, and file persistence. Its central correctness requirement is that unsuccessful sales must not change inventory. The group should submit the source together with completed test evidence, accurate references, and a demonstration recorded from the exact submitted build.

## References
Complete `REFERENCES.md` with the exact course materials, external sources, videos, and AI tools actually used. Follow the instructor's citation and AI-disclosure requirements. Do not invent references.
