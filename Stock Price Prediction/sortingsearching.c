#include "sorting_searching.h"
#include <string.h>

// Comparison function for qsort by price
static int compare_price(const void *a, const void *b) {
    Stock *stockA = *(Stock **)a;
    Stock *stockB = *(Stock **)b;
    if (stockA->curr_price < stockB->curr_price) return -1;
    else if (stockA->curr_price > stockB->curr_price) return 1;
    else return 0;
}

void sort_stocks_by_price(Stock* stocks[], int n) {
    qsort(stocks, n, sizeof(Stock*), compare_price);
}

// Binary search assuming array sorted by symbol
int binary_search_by_symbol(Stock* stocks[], int n, const char *symbol) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        int cmp = strcmp(stocks[mid]->symbol, symbol);
        if (cmp == 0) return mid;
        else if (cmp < 0) low = mid + 1;
        else high = mid - 1;
    }
    return -1; // not found
}
