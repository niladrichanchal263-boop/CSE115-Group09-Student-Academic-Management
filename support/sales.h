#ifndef SALES_H
#define SALES_H

#include "shared_data.h"

/* Core Sales Functions (uses shared products[] and sales[] arrays from main.c) */
void salesMenu(void);
bool recordSale(void);
void displaySales(void);
double calculateTotalRevenue(void);
void totalRevenue(void);

#endif /* SALES_H */
