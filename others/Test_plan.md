# Quality Assurance & Test Plan — Inventory & Sales Manager
**Course:** CSE115 | **Group:** 09 | **QA & Persistence Owner:** Gourav Saha  
**Environment:** Windows 10/11, Code::Blocks (GNU GCC Compiler)

> **Integrity Rule:** Integration tests remain `Pending` until all modules are merged into `main.c` and executed.

## 1. Data Persistence Unit Tests (`support/extract_data.c` + `support/test_extract_data.c`)
| Test ID | Category | Input / Precondition | Expected Result | Status |
| :--- | :--- | :--- | :--- | :--- |
| **UT-01** | Missing File | `data/nonexistent_test.txt` absent | Prints first-run info message; returns `0`; no crash | PASS |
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

## 2. Full System Integration Tests (Run After Merge)
| Test ID | Area | Input Steps | Expected Result | Status |
| :--- | :--- | :--- | :--- | :--- |
| **IT-01** | Add Product | Add ID `106`, `Gel Pen`, `20.00`, `50` | Added and saved to `data/products.txt` | Pending |
| **IT-02** | Duplicate ID | Add existing ID `101` | Rejected; original record unchanged | Pending |
| **IT-03** | Search Missing | Search ID `999` | Displays "not found"; no crash | Pending |
| **IT-04** | Restock | Restock ID `103` by `+5` | Stock updates from `10` to `15` and saves | Pending |
| **IT-05** | Valid Sale | Sell ID `102`, Qty `3` (price `85.00`) | Total `255.00`; stock `22`; revenue `+255.00`; both files saved | Pending |
| **IT-06** | Boundary Sale | Sell exact remaining stock (`8` of `8`) | Succeeds; stock becomes `0` | Pending |
| **IT-07** | Oversell | Sell `1` unit when stock is `0` | Rejected; stock & revenue unchanged | Pending |
| **IT-08** | Invalid Qty | Sell Qty `0` and Qty `-4` | Rejected; stock & revenue unchanged | Pending |
| **IT-09** | Price Snapshot | Update ID `102` price after Sale #1 | Sale #1 keeps original `85.00` unit price | Pending |
| **IT-10** | Restart Reload | Exit and restart program | Updated stock and sales history reload identically | Pending |
| **IT-11** | Bad Menu Input | Enter `abc` at menu | Error printed; no infinite loop | Pending |
| **IT-12** | Max Capacity | Add 101st product | Rejected safely; no crash | Pending |
