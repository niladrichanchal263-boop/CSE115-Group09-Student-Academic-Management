#include "inventory.h"
#include "extract_data.h"
#include <stdio.h>
#include <string.h>

/* Lookup helper by Product ID */
int findProductById(int targetId) {
    for (int i = 0; i < productCount; i++) {
        if (products[i].id == targetId) {
            return i;
        }
    }
    return -1;
}

/* Display all products */
void displayProducts(void) {
    if (productCount == 0) {
        printf("\n[Info] No products found in inventory.\n");
        return;
    }

    printf("\n=========================================================================\n");
    printf("                           CURRENT INVENTORY                             \n");
    printf("=========================================================================\n");
    printf("%-8s %-30s %-12s %-10s\n", "ID", "Name", "Price", "Quantity");
    printf("-------------------------------------------------------------------------\n");

    for (int i = 0; i < productCount; i++) {
        printf("%-8d %-30s %-12.2f %-10d\n",
               products[i].id, products[i].name, products[i].price, products[i].quantity);
    }
    printf("=========================================================================\n");
}

/* Add a new product */
void addProduct(void) {
    if (productCount >= MAX_PRODUCTS) {
        printf("\n[Error] Inventory is at maximum capacity (%d items).\n", MAX_PRODUCTS);
        return;
    }

    Product p;
    printf("\n--- Add New Product ---\n");

    printf("Enter Product ID: ");
    if (scanf("%d", &p.id) != 1 || p.id <= 0) {
        printf("[Error] Invalid Product ID. Must be a positive integer.\n");
        clearStdinBuffer();
        return;
    }
    clearStdinBuffer();

    if (findProductById(p.id) != -1) {
        printf("[Error] Product ID %d already exists.\n", p.id);
        return;
    }

    printf("Enter Product Name: ");
    if (fgets(p.name, sizeof(p.name), stdin) == NULL) {
        printf("[Error] Failed to read product name.\n");
        return;
    }
    if (strchr(p.name, '\n') == NULL) {
        clearStdinBuffer();
    }
    trimWhitespace(p.name);

    if (!isSafeCsvString(p.name)) {
        printf("[Error] Invalid name. Name cannot be empty or contain commas (',').\n");
        return;
    }

    printf("Enter Product Price: ");
    if (scanf("%lf", &p.price) != 1 || p.price <= 0.0) {
        printf("[Error] Invalid price. Must be greater than 0.\n");
        clearStdinBuffer();
        return;
    }
    clearStdinBuffer();

    printf("Enter Initial Quantity: ");
    if (scanf("%d", &p.quantity) != 1 || p.quantity < 0) {
        printf("[Error] Invalid quantity. Must be 0 or greater.\n");
        clearStdinBuffer();
        return;
    }
    clearStdinBuffer();

    products[productCount++] = p;

    if (saveProductData(PRODUCTS_FILE_PATH, products, productCount)) {
        printf("\n[Success] Product '%s' (ID %d) added and saved to disk!\n", p.name, p.id);
    } else {
        printf("\n[Warning] Product added to RAM but failed to save to disk.\n");
    }
}

/* Search for a product by ID */
void searchProduct(void) {
    int id;
    printf("\n--- Search Product ---\n");
    printf("Enter Product ID to search: ");
    if (scanf("%d", &id) != 1) {
        printf("[Error] Invalid ID input.\n");
        clearStdinBuffer();
        return;
    }
    clearStdinBuffer();

    int index = findProductById(id);
    if (index == -1) {
        printf("[Error] Product ID %d not found.\n", id);
        return;
    }

    printf("\n--- Product Found ---\n");
    printf("ID:       %d\n", products[index].id);
    printf("Name:     %s\n", products[index].name);
    printf("Price:    %.2f\n", products[index].price);
    printf("Quantity: %d\n", products[index].quantity);
}

/* Update an existing product's name and price */
void updateProduct(void) {
    int id;
    printf("\n--- Update Product Details ---\n");
    printf("Enter Product ID to update: ");
    if (scanf("%d", &id) != 1) {
        printf("[Error] Invalid ID input.\n");
        clearStdinBuffer();
        return;
    }
    clearStdinBuffer();

    int index = findProductById(id);
    if (index == -1) {
        printf("[Error] Product ID %d not found.\n", id);
        return;
    }

    char newName[MAX_NAME_LEN];
    double newPrice;

    printf("Current Name: %s\nEnter New Name: ", products[index].name);
    if (fgets(newName, sizeof(newName), stdin) == NULL) {
        printf("[Error] Failed to read name.\n");
        return;
    }
    if (strchr(newName, '\n') == NULL) {
        clearStdinBuffer();
    }
    trimWhitespace(newName);

    if (!isSafeCsvString(newName)) {
        printf("[Error] Invalid name. Name cannot be empty or contain commas.\n");
        return;
    }

    printf("Current Price: %.2f\nEnter New Price: ", products[index].price);
    if (scanf("%lf", &newPrice) != 1 || newPrice <= 0.0) {
        printf("[Error] Invalid price. Price must be greater than 0.\n");
        clearStdinBuffer();
        return;
    }
    clearStdinBuffer();

    strcpy(products[index].name, newName);
    products[index].price = newPrice;

    if (saveProductData(PRODUCTS_FILE_PATH, products, productCount)) {
        printf("\n[Success] Product ID %d updated and saved to disk!\n", id);
    } else {
        printf("\n[Warning] Product updated in RAM but failed to save to disk.\n");
    }
}

/* Restock existing product quantity */
void restockProduct(void) {
    int id, addQty;
    printf("\n--- Restock Product ---\n");
    printf("Enter Product ID to restock: ");
    if (scanf("%d", &id) != 1) {
        printf("[Error] Invalid ID input.\n");
        clearStdinBuffer();
        return;
    }
    clearStdinBuffer();

    int index = findProductById(id);
    if (index == -1) {
        printf("[Error] Product ID %d not found.\n", id);
        return;
    }

    printf("Current Quantity for '%s': %d\n", products[index].name, products[index].quantity);
    printf("Enter Quantity to Add: ");
    if (scanf("%d", &addQty) != 1 || addQty <= 0) {
        printf("[Error] Restock quantity must be a positive integer.\n");
        clearStdinBuffer();
        return;
    }
    clearStdinBuffer();

    products[index].quantity += addQty;

    if (saveProductData(PRODUCTS_FILE_PATH, products, productCount)) {
        printf("\n[Success] Restocked %d units. New Quantity for '%s': %d (Saved to disk).\n",
               addQty, products[index].name, products[index].quantity);
    } else {
        printf("\n[Warning] Restocked in RAM but failed to save to disk.\n");
    }
}

/* Inventory Submenu */
void inventoryMenu(void) {
    int choice;
    do {
        printf("\n=========================================\n");
        printf("           INVENTORY MANAGEMENT          \n");
        printf("=========================================\n");
        printf("1. View All Products\n");
        printf("2. Add New Product\n");
        printf("3. Search Product by ID\n");
        printf("4. Update Product Details\n");
        printf("5. Restock Product Quantity\n");
        printf("0. Back to Main Menu\n");
        printf("-----------------------------------------\n");
        printf("Select an option (0-5): ");

        if (scanf("%d", &choice) != 1) {
            printf("[Error] Invalid choice. Please enter a number.\n");
            clearStdinBuffer();
            choice = -1;
            continue;
        }
        clearStdinBuffer();

        switch (choice) {
            case 1: displayProducts(); break;
            case 2: addProduct(); break;
            case 3: searchProduct(); break;
            case 4: updateProduct(); break;
            case 5: restockProduct(); break;
            case 0: printf("Returning to Main Menu...\n"); break;
            default: printf("[Error] Choice out of range (0-5).\n"); break;
        }
    } while (choice != 0);
}
  

