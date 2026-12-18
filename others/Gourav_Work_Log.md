# Work Log — Gourav Saha
**Student ID:** 2633650042  
**Course:** CSE115, Section 4 | **Group:** 09  
**Project:** Inventory & Sales Manager (C)  
**Role:** Data Persistence, Sales Module, Testing & QA

| Stage | Task Completed | Files | Status |
| :--- | :--- | :--- | :--- |
| Stage 1 | Defined modular `Product` and `Sale` structures and CSV format rules. | `data/Variables_format.txt` | Done |
| Stage 2 | Created starter inventory data (5 items) and empty sales file. | `data/products.txt`, `data/sales.txt` | Done |
| Stage 3 | Built modular file load/save functions with validation and error handling. | `support/extract_data.h`, `support/extract_data.c` | Done |
| Stage 4 | Added `requirements.txt`, created the QA test plan, and built the persistence unit-test harness (`UT-01`–`UT-12`, 12/12 passed in Code::Blocks). | `requirements.txt`, `others/Test_plan.md`, `others/test_extract_data.c` | Done |
| Stage 5 | Created `support/shared_data.h` (`extern` arrays/structs) and aligned persistence headers with the team layout. | `support/shared_data.h`, `support/extract_data.h` | Done |
| Stage 6 | Took over the Sales module after a teammate left; implemented `salesMenu`, `recordSale`, `displaySales`, `calculateTotalRevenue`, and `totalRevenue`. | `support/sales.h`, `support/sales.c` | Done |
| Stage 7 | Wrote the module demo document and recorded expected vs. actual persistence unit-test outputs. | `others/Gourav_Module_Demo.md`, `others/Gourav_Run_Output.txt` | Done |
| Stage 8 (Dec 18–19, 2026) | Verified `IT-01`–`IT-12` (temporary `support/` wrapper harness and standalone `main.c` equivalents) plus `main.c` smoke/manual/sanitizer checks (`14/14`, `T01`–`T12`, ASan/UBSan) on Linux GCC 12.2.0; performed a Windows Code::Blocks spot-check (`Add Product` ID `106`, startup reload); updated `Test_plan.md` for `main.c` extra prompts and aligned all four files in `others/`. | `others/Gourav_Work_Log.md`, `others/Test_plan.md`, `others/Gourav_Module_Demo.md`, `others/Gourav_Run_Output.txt` | Done |
