#ifndef SHARED_DATA_H
#define SHARED_DATA_H

#include <stdbool.h>

#define MAX_PRODUCTS 100
#define MAX_SALES 500
#define MAX_NAME_LEN 50
#define MAX_LINE_LEN 256

#define PRODUCTS_FILE_PATH "data/products.txt"
#define SALES_FILE_PATH "data/sales.txt"

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    double price;
    int quantity;
} Product;

typedef struct {
    int saleId;
    int productId;
    int quantitySold;
    double unitPrice;
    double totalAmount;
} Sale;

/* Actual arrays live in main.c; all modules share them via extern */
extern Product products[MAX_PRODUCTS];
extern int productCount;

extern Sale sales[MAX_SALES];
extern int salesCount;

#endif /* SHARED_DATA_H */
