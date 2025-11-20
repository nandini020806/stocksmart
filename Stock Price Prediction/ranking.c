#include "ranking.h"
#include <stdlib.h>

// Compare by performance descending
static int compare_performance(const void *a, const void *b) {
    RankedStock *r1 = (RankedStock *)a;
    RankedStock *r2 = (RankedStock *)b;
    if (r1->performance > r2->performance) return -1;
    else if (r1->performance < r2->performance) return 1;
    else return 0;
}

// Rank stocks based on performance metric
void rank_stocks_by_performance(RankedStock stocks[], int count) {
    qsort(stocks, count, sizeof(RankedStock), compare_performance);

    // Assign ranks
    for (int i = 0; i < count; i++) {
        stocks[i].rank = i + 1;
    }
}
