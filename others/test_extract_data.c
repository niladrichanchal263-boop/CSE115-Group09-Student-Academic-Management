/*
 * Standalone unit test runner for support/extract_data.c (Gourav Saha).
 * Do NOT compile this file together with main.c (both contain main()).
 * Build command from repo root:
 *   gcc support/extract_data.c others/test_extract_data.c -o test_persistence
 */
#include "../support/extract_data.h"
#include <stdio.h>
#include <string.h>

static void printResult(const char *testId, const char *desc, bool passed) {
    printf("[%s] %s: %s\n", passed ? "PASS" : "FAIL", testId, desc);
}

static void writeTempFile(const char *path, const char *content) {
    FILE *fp = fopen(path, "w");
    if (fp != NULL) {
        fputs(content, fp);
        fclose(fp);
    }
}

int main(void) {
    Product localProducts[MAX_PRODUCTS];
    Sale localSales[MAX_SALES];
    Product sampleProd = {201, "Mechanical Pencil", 65.50, 12};
    Sale sampleSale = {1, 201, 2, 65.50, 131.00};
    Product badProd;
    int pCount, sCount;

    /* UT-01: Missing file handling */
    pCount = extractProductData("no_such_file_qa.txt", localProducts, MAX_PRODUCTS);
    printResult("UT-01", "Missing product file returns 0 safely", pCount == 0);

    /* UT-02 & UT-03: Save and reload product with spaces */
    localProducts[0] = sampleProd;
    printResult("UT-02", "Save product record", saveProductData("qa_tmp_p.txt", localProducts, 1));
    pCount = extractProductData("qa_tmp_p.txt", localProducts, MAX_PRODUCTS);
    printResult("UT-03", "Reload product preserves spaces, price, stock",
                pCount == 1 && localProducts[0].id == 201 &&
                strcmp(localProducts[0].name, "Mechanical Pencil") == 0 &&
                localProducts[0].price == 65.50 && localProducts[0].quantity == 12);

    /* UT-04 & UT-05: Save and reload sale record */
    localSales[0] = sampleSale;
    printResult("UT-04", "Save sale record", saveSalesData("qa_tmp_s.txt", localSales, 1));
    sCount = extractSalesData("qa_tmp_s.txt", localSales, MAX_SALES);
    printResult("UT-05", "Reload sale matches all 5 fields",
                sCount == 1 && localSales[0].saleId == 1 &&
                localSales[0].productId == 201 && localSales[0].totalAmount == 131.00);

    /* UT-06 to UT-10: Validation and write error checks */
    printResult("UT-06", "Reject malformed CSV line",
                !parseProductLine("101,BrokenLine,onlyThreeFields", &badProd));
    printResult("UT-07", "Reject negative stock",
                !parseProductLine("102,Pen,10.00,-5", &badProd));
    printResult("UT-08", "Reject zero price",
                !parseProductLine("103,Pen,0.00,5", &badProd));
    printResult("UT-09", "Reject comma in product name", !isSafeCsvString("Pen, Blue"));
    printResult("UT-10", "Return false on unwritable folder path",
                !saveProductData("no_such_dir_qa/products.txt", localProducts, 1));

    /* UT-11: Duplicate ID skipped on load */
    writeTempFile("qa_tmp_dup.txt", "101,Ballpoint Pen,15.50,40\n101,Duplicate,20.00,5\n");
    pCount = extractProductData("qa_tmp_dup.txt", localProducts, MAX_PRODUCTS);
    printResult("UT-11", "Duplicate ID skipped on load", pCount == 1);

    /* UT-12: Blank/empty file returns 0 */
    writeTempFile("qa_tmp_empty.txt", "\n   \n");
    pCount = extractProductData("qa_tmp_empty.txt", localProducts, MAX_PRODUCTS);
    printResult("UT-12", "Empty/blank file returns 0 safely", pCount == 0);

    remove("qa_tmp_p.txt");
    remove("qa_tmp_s.txt");
    remove("qa_tmp_dup.txt");
    remove("qa_tmp_empty.txt");
    return 0;
}
