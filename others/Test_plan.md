# Quality Assurance & Test Plan - Inventory & Sales Manager 
**Course:** CSE115 | **Group:** 09 | **QA & Persistence Owner:** Gourav Saha
**Environment:** Windows 11, Code::Blocks (MinGW GCC, ' -std=c11 -Wall -Wextra -pedantic')

> **Note:** Tests remain 'Pending' until executed on the compiled binary.

## 1. Data Persistence Tests ('support/extract_data.c')
| Test ID | Category | Input/Precondition | Expected Result | Status |
| :--- | :--- | :--- | :--- | :--- |
| **UT-01** | Missing File | 'data/products.txt' absent | Prints first-run info message; returns '0'; no crash | Pending |
| **UT-02** | Save Products | Save valid 'Product' array | Returns 'true'; writes exact CSV lines | Pending |
| **UT-03** | Reload Spaces | Reload product '"Mechanical Pencil"' | Name preserves space; price & stock match exactly | Pending |

