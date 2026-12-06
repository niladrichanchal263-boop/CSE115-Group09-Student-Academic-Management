#include "extract_data.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

void clearStdinBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard */
    }
}

void trimWhitespace(char *str) {
    size_t len;
    size_t start = 0;

    if (str == NULL) {
        return;
    }

    len = strlen(str);
    while (len > 0 && isspace((unsigned char)str[len - 1])) {
        str[len - 1] = '\0';
        len--;
    }

    while (str[start] != '\0' && isspace((unsigned char)str[start])) {
        start++;
    }

    if (start > 0) {
        memmove(str, str + start, strlen(str + start) + 1);
    }
}

bool isSafeCsvString(const char *str) {
    size_t i;

    if (str == NULL || str[0] == '\0') {
        return false;
    }

    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] == ',' || str[i] == '\n' || str[i] == '\r') {
            return false;
        }
    }
    return true;
}

bool isValidProductRecord(const Product *product) {
    if (product == NULL) {
        return false;
    }
    if (product->id <= 0 || !isSafeCsvString(product->name)) {
        return false;
    }
    if (product->price <= 0.0 || product->quantity < 0) {
        return false;
    }
    return true;
}

bool isValidSaleRecord(const Sale *sale) {
    if (sale == NULL) {
        return false;
    }
    if (sale->saleId <= 0 || sale->productId <= 0 || sale->quantitySold <= 0) {
        return false;
    }
    if (sale->unitPrice <= 0.0 || sale->totalAmount <= 0.0) {
        return false;
    }
    return true;
}

bool isDuplicateProductId(const Product products[], int currentCount, int id) {
    int i;
    for (i = 0; i < currentCount; i++) {
        if (products[i].id == id) {
            return true;
        }
    }
    return false;
}

bool parseProductLine(const char *line, Product *outProduct) {
    Product temp;
    char trailing;
    int matched;

    if (line == NULL || outProduct == NULL) {
        return false;
    }

    matched = sscanf(line, " %d , %49[^,] , %lf , %d %c",
                     &temp.id, temp.name, &temp.price, &temp.quantity, &trailing);
    if (matched != 4) {
        return false;
    }

    trimWhitespace(temp.name);
    if (!isValidProductRecord(&temp)) {
        return false;
    }

    *outProduct = temp;
    return true;
}

bool parseSaleLine(const char *line, Sale *outSale) {
    Sale temp;
    char trailing;
    int matched;

    if (line == NULL || outSale == NULL) {
        return false;
    }

    matched = sscanf(line, " %d , %d , %d , %lf , %lf %c",
                     &temp.saleId, &temp.productId, &temp.quantitySold,
                     &temp.unitPrice, &temp.totalAmount, &trailing);
    if (matched != 5) {
        return false;
    }

    if (!isValidSaleRecord(&temp)) {
        return false;
    }

    *outSale = temp;
    return true;
}

static bool writeProductLine(FILE *fp, const Product *product) {
    if (!isValidProductRecord(product)) {
        return false;
    }
    return fprintf(fp, "%d,%s,%.2f,%d\n",
                   product->id, product->name,
                   product->price, product->quantity) > 0;
}

static bool writeSaleLine(FILE *fp, const Sale *sale) {
    if (!isValidSaleRecord(sale)) {
        return false;
    }
    return fprintf(fp, "%d,%d,%d,%.2f,%.2f\n",
                   sale->saleId, sale->productId, sale->quantitySold,
                   sale->unitPrice, sale->totalAmount) > 0;
}

int extractProductData(const char *filePath, Product products[], int maxProducts) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    int loadedCount = 0;
    int lineNumber = 0;
    int skippedCount = 0;

    if (filePath == NULL || products == NULL || maxProducts <= 0) {
        return 0;
    }

    fp = fopen(filePath, "r");
    if (fp == NULL) {
        printf("[Info] '%s' not found. Starting with 0 products.\n", filePath);
        return 0;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        Product parsed;
        lineNumber++;

        if (strchr(line, '\n') == NULL && !feof(fp)) {
            int ch;
            while ((ch = fgetc(fp)) != '\n' && ch != EOF) {
                /* discard */
            }
            printf("[Warning] Line %d in '%s' exceeded max length and was skipped.\n",
                   lineNumber, filePath);
            skippedCount++;
            continue;
        }

        trimWhitespace(line);
        if (line[0] == '\0') {
            continue;
        }

        if (loadedCount >= maxProducts) {
            printf("[Warning] Product capacity (%d) reached; remaining lines ignored.\n",
                   maxProducts);
            break;
        }

        if (!parseProductLine(line, &parsed)) {
            printf("[Warning] Malformed product record at line %d skipped.\n", lineNumber);
            skippedCount++;
            continue;
        }

        if (isDuplicateProductId(products, loadedCount, parsed.id)) {
            printf("[Warning] Duplicate product ID %d at line %d skipped.\n",
                   parsed.id, lineNumber);
            skippedCount++;
            continue;
        }

        products[loadedCount++] = parsed;
    }

    fclose(fp);
    printf("[Info] Loaded %d product(s) from '%s'", loadedCount, filePath);
    if (skippedCount > 0) {
        printf(" (%d invalid/duplicate line(s) skipped)", skippedCount);
    }
    printf(".\n");

    return loadedCount;
}

bool saveProductData(const char *filePath, const Product products[], int count) {
    FILE *fp;
    int i;

    if (filePath == NULL || products == NULL || count < 0) {
        return false;
    }

    fp = fopen(filePath, "w");
    if (fp == NULL) {
        printf("[Error] Cannot open '%s' for writing. Ensure the 'data' folder exists.\n",
               filePath);
        return false;
    }

    for (i = 0; i < count; i++) {
        if (!writeProductLine(fp, &products[i])) {
            printf("[Error] Failed writing product ID %d to '%s'.\n",
                   products[i].id, filePath);
            fclose(fp);
            return false;
        }
    }

    if (fclose(fp) != 0) {
        printf("[Error] Failed closing '%s' after save.\n", filePath);
        return false;
    }

    return true;
}

int extractSalesData(const char *filePath, Sale sales[], int maxSales) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    int loadedCount = 0;
    int lineNumber = 0;
    int skippedCount = 0;

    if (filePath == NULL || sales == NULL || maxSales <= 0) {
        return 0;
    }

    fp = fopen(filePath, "r");
    if (fp == NULL) {
        printf("[Info] '%s' not found. Starting with 0 sales.\n", filePath);
        return 0;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        Sale parsed;
        lineNumber++;

        if (strchr(line, '\n') == NULL && !feof(fp)) {
            int ch;
            while ((ch = fgetc(fp)) != '\n' && ch != EOF) {
                /* discard */
            }
            printf("[Warning] Line %d in '%s' exceeded max length and was skipped.\n",
                   lineNumber, filePath);
            skippedCount++;
            continue;
        }

        trimWhitespace(line);
        if (line[0] == '\0') {
            continue;
        }

        if (loadedCount >= maxSales) {
            printf("[Warning] Sales capacity (%d) reached; remaining lines ignored.\n",
                   maxSales);
            break;
        }

        if (!parseSaleLine(line, &parsed)) {
            printf("[Warning] Malformed sale record at line %d skipped.\n", lineNumber);
            skippedCount++;
            continue;
        }

        sales[loadedCount++] = parsed;
    }

    fclose(fp);
    printf("[Info] Loaded %d sale(s) from '%s'", loadedCount, filePath);
    if (skippedCount > 0) {
        printf(" (%d invalid line(s) skipped)", skippedCount);
    }
    printf(".\n");

    return loadedCount;
}

bool saveSalesData(const char *filePath, const Sale sales[], int count) {
    FILE *fp;
    int i;

    if (filePath == NULL || sales == NULL || count < 0) {
        return false;
    }

    fp = fopen(filePath, "w");
    if (fp == NULL) {
        printf("[Error] Cannot open '%s' for writing. Ensure the 'data' folder exists.\n",
               filePath);
        return false;
    }

    for (i = 0; i < count; i++) {
        if (!writeSaleLine(fp, &sales[i])) {
            printf("[Error] Failed writing sale ID %d to '%s'.\n",
                   sales[i].saleId, filePath);
            fclose(fp);
            return false;
        }
    }

    if (fclose(fp) != 0) {
        printf("[Error] Failed closing '%s' after save.\n", filePath);
        return false;
    }

    return true;
}
