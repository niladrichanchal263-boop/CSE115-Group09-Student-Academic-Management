/* Inventory & Sales Manager - CSE115 Group 09
 * Single-file integrated reference build (C11, no external libraries).
 * Build: gcc -std=c11 -Wall -Wextra -pedantic main.c -o inventory_manager
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define MAX_PRODUCTS 500
#define MAX_SALES 2000
#define NAME_LEN 80
#define CATEGORY_LEN 50
#define DATE_LEN 20
#define INVENTORY_FILE "inventory.csv"
#define SALES_FILE "sales.csv"

typedef struct {
    int id;
    char name[NAME_LEN];
    char category[CATEGORY_LEN];
    double price;
    int quantity;
    int low_stock_threshold;
} Product;

typedef struct {
    int sale_id;
    int product_id;
    char product_name[NAME_LEN];
    int quantity;
    double unit_price;
    double total;
    char date[DATE_LEN];
} Sale;

static Product products[MAX_PRODUCTS];
static Sale sales[MAX_SALES];
static int product_count;
static int sale_count;
static int next_sale_id = 1;
static int input_eof;

static void trim(char *s) {
    size_t n;
    if (!s) return;
    n = strlen(s);
    while (n && (s[n - 1] == '\n' || s[n - 1] == '\r')) s[--n] = '\0';
}

static void read_line(const char *prompt, char *out, size_t size) {
    int ch;
    size_t n;
    printf("%s", prompt);
    if (!fgets(out, (int)size, stdin)) { out[0] = '\0'; input_eof = 1; return; }
    n = strlen(out);
    if (n && out[n - 1] != '\n') while ((ch = getchar()) != '\n' && ch != EOF) { }
    trim(out);
}

static int read_int(const char *prompt, int min, int max) {
    char s[128], *end;
    long v;
    for (;;) {
        read_line(prompt, s, sizeof s);
        if (input_eof) return -1;
        errno = 0;
        v = strtol(s, &end, 10);
        while (isspace((unsigned char)*end)) end++;
        if (s[0] && *end == '\0' && errno == 0 && v >= min && v <= max) return (int)v;
        printf("Please enter a whole number from %d to %d.\n", min, max);
    }
}

static double read_double(const char *prompt, double min, double max) {
    char s[128], *end;
    double v;
    for (;;) {
        read_line(prompt, s, sizeof s);
        if (input_eof) return -1.0;
        errno = 0;
        v = strtod(s, &end);
        while (isspace((unsigned char)*end)) end++;
        if (s[0] && *end == '\0' && errno == 0 && v >= min && v <= max) return v;
        printf("Please enter a valid number from %.2f to %.2f.\n", min, max);
    }
}

static int safe_text(const char *s, size_t max_len) {
    return s && s[0] && strlen(s) < max_len && !strchr(s, ',') && !strchr(s, '\n') && !strchr(s, '\r');
}

static int find_product(int id) {
    int i;
    for (i = 0; i < product_count; i++) if (products[i].id == id) return i;
    return -1;
}

static void pause_screen(void) {
    char s[8];
    read_line("\nPress Enter to continue...", s, sizeof s);
}

static void print_product_header(void) {
    printf("\n%-8s %-24s %-16s %10s %8s %10s\n", "ID", "Product", "Category", "Price", "Stock", "Low-at");
    puts("-------------------------------------------------------------------------------");
}

static void print_product(const Product *p) {
    printf("%-8d %-24.24s %-16.16s %10.2f %8d %10d\n", p->id, p->name, p->category, p->price, p->quantity, p->low_stock_threshold);
}

static void list_products(void) {
    int i;
    if (!product_count) { puts("\nInventory is empty."); return; }
    print_product_header();
    for (i = 0; i < product_count; i++) print_product(&products[i]);
}

static void add_product(void) {
    Product p;
    char s[NAME_LEN];
    if (product_count >= MAX_PRODUCTS) { puts("Product capacity reached."); return; }
    puts("\n--- Add Product ---");
    p.id = read_int("Product ID: ", 1, 999999999);
    if (input_eof) return;
    if (find_product(p.id) >= 0) { puts("That product ID already exists."); return; }
    read_line("Product name: ", s, sizeof s);
    if (input_eof) return;
    if (!safe_text(s, sizeof p.name)) { puts("Invalid name. Do not leave it blank or use commas."); return; }
    strcpy(p.name, s);
    read_line("Category: ", s, sizeof s);
    if (input_eof) return;
    if (!safe_text(s, sizeof p.category)) { puts("Invalid category. Do not leave it blank or use commas."); return; }
    strcpy(p.category, s);
    p.price = read_double("Unit price: ", 0.0, 1000000000.0);
    if (input_eof) return;
    p.quantity = read_int("Opening stock: ", 0, 1000000000);
    if (input_eof) return;
    p.low_stock_threshold = read_int("Low-stock threshold: ", 0, 1000000000);
    if (input_eof) return;
    products[product_count++] = p;
    puts("Product added.");
}

static void search_product(void) {
    int id = read_int("Product ID to search: ", 1, 999999999);
    int i;
    if (input_eof) return;
    i = find_product(id);
    if (i < 0) { puts("Product not found."); return; }
    print_product_header();
    print_product(&products[i]);
}

static void update_product(void) {
    int id = read_int("Product ID to update: ", 1, 999999999);
    int i, choice;
    char s[NAME_LEN];
    if (input_eof) return;
    i = find_product(id);
    if (i < 0) { puts("Product not found."); return; }
    puts("1. Name  2. Category  3. Price  4. Set stock  5. Low-stock threshold");
    choice = read_int("Choose field: ", 1, 5);
    if (input_eof) return;
    if (choice == 1 || choice == 2) {
        read_line("New value: ", s, sizeof s);
        if (input_eof) return;
        if (choice == 1) {
            if (!safe_text(s, sizeof products[i].name)) { puts("Invalid name."); return; }
            strcpy(products[i].name, s);
        } else {
            if (!safe_text(s, sizeof products[i].category)) { puts("Invalid category."); return; }
            strcpy(products[i].category, s);
        }
    } else if (choice == 3) {
        double value = read_double("New price: ", 0.0, 1000000000.0);
        if (input_eof) return;
        products[i].price = value;
    } else if (choice == 4) {
        int value = read_int("New stock quantity: ", 0, 1000000000);
        if (input_eof) return;
        products[i].quantity = value;
    } else {
        int value = read_int("New threshold: ", 0, 1000000000);
        if (input_eof) return;
        products[i].low_stock_threshold = value;
    }
    puts("Product updated.");
}

static void restock_product(void) {
    int id = read_int("Product ID to restock: ", 1, 999999999);
    int i, amount;
    if (input_eof) return;
    i = find_product(id);
    if (i < 0) { puts("Product not found."); return; }
    amount = read_int("Quantity to add: ", 1, 1000000000);
    if (input_eof) return;
    if (products[i].quantity > 1000000000 - amount) { puts("Stock limit exceeded; no change made."); return; }
    products[i].quantity += amount;
    printf("Restocked. New quantity: %d\n", products[i].quantity);
}

static void record_sale(void) {
    int id, i, qty;
    double total;
    char date[DATE_LEN];
    Sale s;
    if (sale_count >= MAX_SALES) { puts("Sales history capacity reached."); return; }
    id = read_int("Product ID sold: ", 1, 999999999);
    if (input_eof) return;
    i = find_product(id);
    if (i < 0) { puts("Product not found. Sale cancelled."); return; }
    printf("%s | Price %.2f | Available %d\n", products[i].name, products[i].price, products[i].quantity);
    qty = read_int("Quantity sold: ", 1, 1000000000);
    if (input_eof) return;
    if (qty > products[i].quantity) { puts("Not enough stock. Sale cancelled; stock unchanged."); return; }
    total = products[i].price * qty;
    if (total > 1000000000000000.0) { puts("Sale total is too large. Sale cancelled."); return; }
    read_line("Date (YYYY-MM-DD; Enter for unspecified): ", date, sizeof date);
    if (input_eof) return;
    if (!date[0]) strcpy(date, "unspecified");
    if (!safe_text(date, sizeof s.date)) { puts("Invalid date text. Sale cancelled."); return; }
    s.sale_id = next_sale_id;
    s.product_id = products[i].id;
    strcpy(s.product_name, products[i].name);
    s.quantity = qty;
    s.unit_price = products[i].price;
    s.total = total;
    strcpy(s.date, date);
    /* Commit both changes only after all input has been validated. */
    sales[sale_count++] = s;
    products[i].quantity -= qty;
    next_sale_id++;
    printf("Sale #%d recorded. Total: %.2f. Remaining stock: %d\n", s.sale_id, s.total, products[i].quantity);
}

static void show_sales(void) {
    int i;
    if (!sale_count) { puts("\nNo sales recorded."); return; }
    printf("\n%-8s %-8s %-22s %8s %12s %12s %-16s\n", "Sale ID", "Prod ID", "Product", "Qty", "Unit Price", "Total", "Date");
    puts("---------------------------------------------------------------------------------------------");
    for (i = 0; i < sale_count; i++) printf("%-8d %-8d %-22.22s %8d %12.2f %12.2f %-16.16s\n", sales[i].sale_id, sales[i].product_id, sales[i].product_name, sales[i].quantity, sales[i].unit_price, sales[i].total, sales[i].date);
}

static void sales_summary(void) {
    int i;
    long long units = 0;
    double revenue = 0.0;
    for (i = 0; i < sale_count; i++) { units += sales[i].quantity; revenue += sales[i].total; }
    printf("\nTransactions: %d\nUnits sold: %lld\nRecorded revenue: %.2f\n", sale_count, units, revenue);
}

static void low_stock_report(void) {
    int i, found = 0;
    for (i = 0; i < product_count; i++) if (products[i].quantity <= products[i].low_stock_threshold) {
        if (!found) print_product_header();
        print_product(&products[i]); found = 1;
    }
    if (!found) puts("No low-stock products.");
}

static int save_inventory(void) {
    FILE *fp = fopen(INVENTORY_FILE, "w");
    int i;
    if (!fp) { perror("inventory.csv"); return 0; }
    fprintf(fp, "id,name,category,price,quantity,low_stock_threshold\n");
    for (i = 0; i < product_count; i++) fprintf(fp, "%d,%s,%s,%.2f,%d,%d\n", products[i].id, products[i].name, products[i].category, products[i].price, products[i].quantity, products[i].low_stock_threshold);
    if (fclose(fp) != 0) { perror("inventory.csv close"); return 0; }
    return 1;
}

static int save_sales(void) {
    FILE *fp = fopen(SALES_FILE, "w");
    int i;
    if (!fp) { perror("sales.csv"); return 0; }
    fprintf(fp, "sale_id,product_id,product_name,quantity,unit_price,total,date\n");
    for (i = 0; i < sale_count; i++) fprintf(fp, "%d,%d,%s,%d,%.2f,%.2f,%s\n", sales[i].sale_id, sales[i].product_id, sales[i].product_name, sales[i].quantity, sales[i].unit_price, sales[i].total, sales[i].date);
    if (fclose(fp) != 0) { perror("sales.csv close"); return 0; }
    return 1;
}

static void save_all(void) {
    int a = save_inventory(), b = save_sales();
    if (a && b) puts("Data saved successfully.");
    else puts("Warning: one or more files could not be saved.");
}

static void load_inventory(void) {
    FILE *fp = fopen(INVENTORY_FILE, "r");
    char line[512];
    if (!fp) return;
    if (!fgets(line, sizeof line, fp)) { fclose(fp); return; }
    while (fgets(line, sizeof line, fp) && product_count < MAX_PRODUCTS) {
        Product p; char *t;
        trim(line);
        t = strtok(line, ","); if (!t) continue; p.id = atoi(t);
        t = strtok(NULL, ","); if (!t || strlen(t) >= sizeof p.name) continue; strcpy(p.name, t);
        t = strtok(NULL, ","); if (!t || strlen(t) >= sizeof p.category) continue; strcpy(p.category, t);
        t = strtok(NULL, ","); if (!t) continue; p.price = atof(t);
        t = strtok(NULL, ","); if (!t) continue; p.quantity = atoi(t);
        t = strtok(NULL, ","); if (!t) continue; p.low_stock_threshold = atoi(t);
        if (p.id > 0 && p.price >= 0 && p.quantity >= 0 && p.low_stock_threshold >= 0 && safe_text(p.name, sizeof p.name) && safe_text(p.category, sizeof p.category) && find_product(p.id) < 0) products[product_count++] = p;
    }
    fclose(fp);
}

static void load_sales(void) {
    FILE *fp = fopen(SALES_FILE, "r");
    char line[512];
    if (!fp) return;
    if (!fgets(line, sizeof line, fp)) { fclose(fp); return; }
    while (fgets(line, sizeof line, fp) && sale_count < MAX_SALES) {
        Sale s; char *t;
        trim(line);
        t = strtok(line, ","); if (!t) continue; s.sale_id = atoi(t);
        t = strtok(NULL, ","); if (!t) continue; s.product_id = atoi(t);
        t = strtok(NULL, ","); if (!t || strlen(t) >= sizeof s.product_name) continue; strcpy(s.product_name, t);
        t = strtok(NULL, ","); if (!t) continue; s.quantity = atoi(t);
        t = strtok(NULL, ","); if (!t) continue; s.unit_price = atof(t);
        t = strtok(NULL, ","); if (!t) continue; s.total = atof(t);
        t = strtok(NULL, ","); if (!t || strlen(t) >= sizeof s.date) continue; strcpy(s.date, t);
        if (s.sale_id > 0 && s.product_id > 0 && s.quantity > 0 && s.unit_price >= 0 && s.total >= 0) {
            sales[sale_count++] = s;
            if (s.sale_id >= next_sale_id) next_sale_id = s.sale_id + 1;
        }
    }
    fclose(fp);
}

static void menu(void) {
    puts("\n========================================");
    puts("       INVENTORY & SALES MANAGER");
    puts("              CSE115 | Group 09");
    puts("========================================");
    puts("1. Add product\n2. Display inventory\n3. Search product\n4. Update product\n5. Restock product\n6. Record sale\n7. Sales history\n8. Sales summary\n9. Low-stock report\n10. Save data\n0. Save and exit");
}

int main(void) {
    int choice;
    load_inventory();
    load_sales();
    printf("Loaded %d product(s) and %d sale(s).\n", product_count, sale_count);
    for (;;) {
        menu();
        choice = read_int("Select option: ", 0, 10);
        if (input_eof) { puts("\nInput closed. Saving before exit."); save_all(); puts("Goodbye."); return 0; }
        switch (choice) {
            case 1: add_product(); break;
            case 2: list_products(); break;
            case 3: search_product(); break;
            case 4: update_product(); break;
            case 5: restock_product(); break;
            case 6: record_sale(); break;
            case 7: show_sales(); break;
            case 8: sales_summary(); break;
            case 9: low_stock_report(); break;
            case 10: save_all(); break;
            case 0: save_all(); puts("Goodbye."); return 0;
        }
        pause_screen();
    }
}
