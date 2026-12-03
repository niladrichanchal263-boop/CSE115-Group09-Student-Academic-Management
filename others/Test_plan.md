# Quality Assurance & Test Plan — Inventory & Sales Manager
**Course:** CSE115 | **Group:** 09 | **QA & Persistence Owner:** Gourav Saha  
**Environment:** Windows 10/11, Code::Blocks (GNU GCC Compiler)

> **Note:** Tests remain `Pending` until executed on the compiled binary.

## 1. Data Persistence Tests (`support/extract_data.c`)
| Test ID | Category | Input / Precondition | Expected Result | Status |
| :--- | :--- | :--- | :--- | :--- |
| **UT-01** | Missing File | `data/products.txt` absent | Prints first-run info message; returns `0`; no crash | Pending |
| **UT-02** | Save Products | Save valid `Product` array | Returns `true`; writes exact CSV lines | Pending |
| **UT-03** | Reload Spaces | Reload product `"Mechanical Pencil"` | Name preserves space; price & stock match exactly | Pending |
| **UT-04** | Save Sales | Save valid `Sale` array | Returns `true`; writes exact 5-field CSV lines | Pending |
| **UT-05** | Reload Sales | Reload saved sales file | All 5 fields match exactly | Pending |
| **UT-06** | Malformed Line | `"101,BrokenLine,onlyThreeFields"` | Skipped with warning; returns `false` | Pending |
| **UT-07** | Negative Stock | `"102,Pen,10.00,-5"` | Rejected; skipped safely | Pending |
| **UT-08** | Zero Price | `"103,Pen,0.00,5"` | Rejected; skipped safely | Pending |
| **UT-09** | Comma in Name | `"Pen, Blue"` | `isSafeCsvString()` returns `false` | Pending |
| **UT-10** | Unwritable Path | Save to missing folder | Prints error; returns `false`; no crash | Pending |
| **UT-11** | Duplicate ID | Two lines with ID `101` | First loads; second skipped with warning | Pending |
| **UT-12** | Empty / Blank | Empty file or blank lines | Loads `0` or ignores blank lines cleanly | Pending |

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
