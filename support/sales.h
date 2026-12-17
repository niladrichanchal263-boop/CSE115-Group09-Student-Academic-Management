#ifndef SALES_H
#define SALES_H

#include "shared_data.h"

/* Core Sales Functions (uses shared products[] and sales[] arrays from main.c) */
void salesMenu();
bool recordSale();
void displaySales();
double calculateTotalRevenue();
void totalRevenue();

#endif /* SALES_H */
