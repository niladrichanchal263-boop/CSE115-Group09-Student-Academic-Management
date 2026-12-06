#ifndef EXTRACT_DATA_H
#define EXTRACT_DATA_H

#include "shared_data.h"
#include <stddef.h>

/* Core Persistence Functions */
int extractProductData(const char *filePath, Product products[], int maxProducts);
bool saveProductData(const char *filePath, const Product products[], int count);

int extractSalesData(const char *filePath, Sale sales[], int maxSales);
bool saveSalesData(const char *filePath, const Sale sales[], int count);

/* Validation & Parsing Helpers */
void trimWhitespace(char *str);
void clearStdinBuffer(void);
bool isSafeCsvString(const char *str);
bool isValidProductRecord(const Product *product);
bool isValidSaleRecord(const Sale *sale);
bool isDuplicateProductId(const Product products[], int currentCount, int id);
bool parseProductLine(const char *line, Product *outProduct);
bool parseSaleLine(const char *line, Sale *outSale);

#endif /* EXTRACT_DATA_H */
