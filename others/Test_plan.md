# Quality Assurance & Test Plan — Inventory & Sales Manager
**Course:** CSE115 / CSE115L | **Group:** 09 | **QA & Persistence Owner:** Gourav Saha  
**Environment:** Windows 10/11, Code::Blocks (MinGW GCC, `-std=c11 -Wall -Wextra -pedantic`)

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
