#ifndef RANKING_H
#define RANKING_H

#include "stock_db.h"

typedef struct RankedStock {
    Stock *stock;
    float performance; // Could be profit %, absolute profit etc.
    int rank;
} RankedStock;

// Rank stocks array and assign ranks
void rank_stocks_by_performance(RankedStock stocks[], int count);

#endif
