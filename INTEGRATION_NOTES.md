# Integration notes for Group 09

## Why this build is single-file
The active branches currently have separate interfaces and data layouts. Gourav's persistence branch uses `Product(id, name[50], price, quantity)` and `Sale(saleId, productId, quantitySold, unitPrice, totalAmount)`. Eashfee's inventory module includes `shared_data.h` and references shared globals. Your menu branch still contains placeholder calls. A separate sales module was not present in the active branches reviewed.

The older complete package has a richer `Product` and `Sale` model and already groups the inventory, sales, reports, and persistence behavior in one `main.c`. This new build follows that richer model and keeps the program in one file to avoid unresolved header/linking dependencies for an introductory C project.

## Shared model in this build

- `Product`: `id`, `name`, `category`, `price`, `quantity`, `low_stock_threshold`
- `Sale`: `sale_id`, `product_id`, `product_name`, `quantity`, `unit_price`, `total`, `date`

All features use the same `products[]` and `sales[]` arrays. A sale is recorded only after the product and stock have been validated. An oversell does not change stock or sales history.

## What this build does not do

- It does not merge or alter any GitHub branch or pull request.
- It does not claim to be the exact code authored by any individual group member.
- It does not include a finished sales module from Jawad; the sales workflow here is an integrated reference implementation.
- It does not include a final report PDF, final presentation, or recorded demo video.
- It uses simple CSV parsing, so commas in product names, categories, and date text are rejected.

## Recommended team integration decision

For the fastest low-risk submission, use this single-file program as the integration candidate after every member reviews and understands it. Do not merge the current modular PRs into it without a deliberate refactor. If the instructor specifically requires modular source files, agree on one shared header first, then split this verified behavior into modules and rerun all tests.
