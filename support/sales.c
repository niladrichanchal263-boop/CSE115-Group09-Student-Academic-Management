#include "sales.h"
#include "extract_data.h"
#include <stdio.h>

/* Local helper: safely reads an integer and clears leftover input */
static bool readInt(const char *prompt, int *outValue)
{
    int status;

    if (prompt != NULL)
    {
        printf("%s", prompt);
    }

    status = scanf("%d", outValue);
    clearStdinBuffer();

    return status == 1;
}

/* Local helper: finds product index in shared products[] array, or -1 if missing */
static int findProductIndex(int productId)
{
    int i;
    for (i = 0; i < productCount; i++)
    {
        if (products[i].id == productId)
        {
            return i;
        }
    }
    return -1;
}

/* Local helper: generates the next unique sale ID */
static int getNextSaleId()
{
    int i;
    int maxId = 0;
    for (i = 0; i < salesCount; i++)
    {
        if (sales[i].saleId > maxId)
        {
            maxId = sales[i].saleId;
        }
    }
    return maxId + 1;
}

/* Record a new sale, update shared stock & sales arrays, and save to files */
bool recordSale()
{
    int productId;
    int qtyToSell;
    int idx;
    Sale newSale;

    if (productCount <= 0)
    {
        printf("[Info] No products available in inventory.\n");
        return false;
    }

    if (salesCount >= MAX_SALES)
    {
        printf("[Error] Sales history is full (%d records max).\n", MAX_SALES);
        return false;
    }

    if (!readInt("Enter Product ID to sell: ", &productId) || productId <= 0)
    {
        printf("[Error] Invalid Product ID.\n");
        return false;
    }

    idx = findProductIndex(productId);
    if (idx == -1)
    {
        printf("[Error] Product ID %d not found.\n", productId);
        return false;
    }

    printf("Selected: %s | Unit Price: %.2f | Available Stock: %d\n",
           products[idx].name, products[idx].price, products[idx].quantity);

    if (products[idx].quantity == 0)
    {
        printf("[Error] Product is out of stock. Sale rejected.\n");
        return false;
    }

    if (!readInt("Enter quantity to sell: ", &qtyToSell))
    {
        printf("[Error] Invalid quantity input. Sale rejected.\n");
        return false;
    }

    if (qtyToSell <= 0)
    {
        printf("[Error] Quantity must be greater than 0. Sale rejected.\n");
        return false;
    }

    if (qtyToSell > products[idx].quantity)
    {
        printf("[Error] Insufficient stock (available: %d). Sale rejected.\n",
               products[idx].quantity);
        return false;
    }

    /* Build sale record (keeps unitPrice snapshot at time of sale) */
    newSale.saleId = getNextSaleId();
    newSale.productId = products[idx].id;
    newSale.quantitySold = qtyToSell;
    newSale.unitPrice = products[idx].price;
    newSale.totalAmount = newSale.unitPrice * qtyToSell;

    /* Update shared stock and sales history */
    products[idx].quantity -= qtyToSell;
    sales[salesCount++] = newSale;

    /* Save updated products and sales to data/ files */
    if (!saveProductData(PRODUCTS_FILE_PATH, products, productCount))
    {
        printf("[Warning] Sale recorded in memory, but failed saving products file.\n");
    }
    if (!saveSalesData(SALES_FILE_PATH, sales, salesCount))
    {
        printf("[Warning] Sale recorded in memory, but failed saving sales file.\n");
    }

    printf("\n[Success] Sale #%d recorded!\n", newSale.saleId);
    printf("Product: %s | Qty: %d | Total: %.2f | Remaining Stock: %d\n",
           products[idx].name, qtyToSell, newSale.totalAmount, products[idx].quantity);
    return true;
}

/* Display all recorded sales */
void displaySales()
{
    int i;

    printf("\n==================== SALES HISTORY ====================\n");
    if (salesCount <= 0)
    {
        printf("No sales recorded yet.\n");
        printf("=======================================================\n");
        return;
    }

    printf("%-8s %-10s %-8s %-12s %-12s\n",
           "SaleID", "ProdID", "Qty", "UnitPrice", "Total");
    printf("-------------------------------------------------------\n");
    for (i = 0; i < salesCount; i++)
    {
        printf("%-8d %-10d %-8d %-12.2f %-12.2f\n",
               sales[i].saleId,
               sales[i].productId,
               sales[i].quantitySold,
               sales[i].unitPrice,
               sales[i].totalAmount);
    }
    printf("=======================================================\n");
}

/* Calculate total revenue across all sales */
double calculateTotalRevenue()
{
    int i;
    double sum = 0.0;

    for (i = 0; i < salesCount; i++)
    {
        sum += sales[i].totalAmount;
    }
    return sum;
}

/* Print revenue summary */
void totalRevenue()
{
    printf("\n==================== REVENUE SUMMARY ==================\n");
    printf("Total Sales Transactions : %d\n", salesCount);
    printf("Total Revenue            : %.2f\n", calculateTotalRevenue());
    printf("=======================================================\n");
}

/* Sales submenu called from main.c */
void salesMenu()
{
    int choice;

    while (1)
    {
        printf("\n--- SALES MANAGEMENT ---\n");
        printf("1. Record a Sale\n");
        printf("2. View Sales History\n");
        printf("3. View Total Revenue\n");
        printf("4. Back to Main Menu\n");

        if (!readInt("Enter your choice: ", &choice))
        {
            printf("[Error] Invalid input. Enter a number from 1 to 4.\n");
            continue;
        }

        switch (choice)
        {
            case 1:
                recordSale();
                break;
            case 2:
                displaySales();
                break;
            case 3:
                totalRevenue();
                break;
            case 4:
                return;
            default:
                printf("[Error] Invalid choice. Try again.\n");
        }
    }
}
