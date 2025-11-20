#ifndef SORTING_SEARCHING_H
#define SORTING_SEARCHING_H

#include "stock_db.h"

// Sort stocks array by price (ascending)
void sort_stocks_by_price(Stock* stocks[], int n);

// Binary search stocks array by symbol (returns index or -1)
int binary_search_by_symbol(Stock* stocks[], int n, const char *symbol);

#endif
