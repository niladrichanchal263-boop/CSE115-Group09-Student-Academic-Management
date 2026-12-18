# Quality Assurance & Test Plan — Inventory & Sales Manager
**Course:** CSE115 | **Group:** 09 | **QA & Persistence Owner:** Gourav Saha  
**Environment:** Windows 10/11, Code::Blocks (GNU GCC Compiler)


## 1. Data Persistence Unit Tests (`support/extract_data.c` + `others/test_extract_data.c`)
| Test ID | Category | Input / Precondition | Expected Result | Status |
| :--- | :--- | :--- | :--- | :--- |
| **UT-01** | Missing File | `no_such_file_qa.txt` absent | Prints first-run info message; returns `0`; no crash | PASS |
| **UT-02** | Save Products | Save valid `Product` record | Returns `true`; writes exact CSV line | PASS |
| **UT-03** | Reload Spaces | Reload `"Mechanical Pencil"` | Name preserves space; price `65.50` & stock `12` match | PASS |
| **UT-04** | Save Sales | Save valid `Sale` record | Returns `true`; writes exact 5-field CSV line | PASS |
| **UT-05** | Reload Sales | Reload saved sales file | All 5 fields match exactly | PASS |
| **UT-06** | Malformed Line | `"101,BrokenLine,onlyThreeFields"` | `parseProductLine()` returns `false` | PASS |
| **UT-07** | Negative Stock | `"102,Pen,10.00,-5"` | Rejected safely | PASS |
| **UT-08** | Zero Price | `"103,Pen,0.00,5"` | Rejected safely | PASS |
| **UT-09** | Comma in Name | `"Pen, Blue"` | `isSafeCsvString()` returns `false` | PASS |
| **UT-10** | Unwritable Path | Save to missing folder | Prints error; returns `false`; no crash | PASS |
| **UT-11** | Duplicate ID | Two lines with ID `101` | First loads; second skipped with warning | PASS |
| **UT-12** | Empty / Blank | File with only blank lines | Returns `0` cleanly without crash | PASS |

## 2. Full System Integration Tests (Temp `support/` Harness & Standalone `main.c` Equivalents)
| Test ID | Area | Input Steps (`support/` vs. `main.c` extras) | Modular `support/` Harness Result | Standalone `main.c` Equivalent Result | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **IT-01** | Add Product | ID `106`, `Gel Pen`, `20.00`, `50` (`main.c` also takes Category `Stationery`, Threshold `5`; save via `10` or `0`) | Added and saved to `data/products.txt` | Printed `Product added.` | PASS |
| **IT-02** | Duplicate ID | Add existing ID `101` | Printed `[Error] Product ID 101 already exists.` | Printed `That product ID already exists.` | PASS |
| **IT-03** | Search Missing | Search ID `999` | Printed `[Error] Product ID 999 not found.` | Printed `Product not found.` | PASS |
| **IT-04** | Restock | Restock ID `103` by `+5` | Stock updated `10` to `15` and saved | Printed `Restocked. New quantity: 15` | PASS |
| **IT-05** | Valid Sale | Sell ID `102`, Qty `3` at `85.00` (`main.c` also takes optional Date `2026-12-19`) | Sale #1 recorded; total `255.00`; stock `22`; revenue `255.00`; both files saved | Sale #1 recorded; total `255.00`; stock `22` | PASS |
| **IT-06** | Boundary Sale | Sell ID `105`, Qty `8` of `8` (`main.c` also takes optional Date) | Sale #2 recorded; total `10000.00`; stock `0` | Sale #2 recorded; total `10000.00`; stock `0` | PASS |
| **IT-07** | Oversell | Sell `105` at stock `0`; sell `41` vs `40` on `101` | Rejected immediately at stock `0` and rejected `41` (exceeds `40`) | Prompts qty, then cancels (`Not enough stock. Sale cancelled; stock unchanged.`) | PASS |
| **IT-08** | Invalid Qty | Sell Qty `0` and Qty `-4` on `101` | Both rejected once and returned to menu | Re-prompted (`whole number from 1 to 1000000000`) until valid qty entered | PASS |
| **IT-09** | Price Snapshot | Update ID `102` price to `100.00` after Sale #1 | Sale #1 kept original `85.00` (`255.00` total) | Sale #1 kept original `85.00` (`255.00` total) | PASS |
| **IT-10** | Restart Reload | Exit and restart program | Reloaded `6` products, `2` sales, revenue `10255.00` | Reloaded `6` products and `3` sales identically (includes valid retry from `IT-08`) | PASS |
| **IT-11** | Bad Menu Input | Enter `abc` at menu | Rejected in main menu, `inventoryMenu()`, and `salesMenu()` | Printed `Please enter a whole number from 0 to 10.` | PASS |
| **IT-12** | Max Capacity | Exceed `MAX_PRODUCTS` (`100` in `support/`, `500` in `main.c`) | Rejected 101st product (`maximum capacity (100 items)`) | Rejected 501st product (`Product capacity reached.`) | PASS |
| **IT-09** | Price Snapshot | Update ID `102` price after Sale #1 | Sale #1 keeps original `85.00` unit price | Pending |
| **IT-10** | Restart Reload | Exit and restart program | Updated stock and sales history reload identically | Pending |
| **IT-11** | Bad Menu Input | Enter `abc` at menu | Error printed; no infinite loop | Pending |
| **IT-12** | Max Capacity | Add 101st product | Rejected safely; no crash | Pending |
