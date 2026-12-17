#ifndef INVENTORY_H
#define INVENTORY_H

#include "shared_data.h"

/* Inventory Submenu & Functions */
void inventoryMenu(void);
int findProductById(int targetId);
void addProduct(void);
void displayProducts(void);
void searchProduct(void);
void updateProduct(void);
void restockProduct(void);

#endif /* INVENTORY_H */

