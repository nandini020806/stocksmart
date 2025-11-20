#ifndef PROFIT_LOSS_H
#define PROFIT_LOSS_H

#include "stock_db.h"

typedef struct {
    char symbol[10];
    float profit_loss;
} ProfitLoss;

ProfitLoss* analyze_profit_loss(int *count, float *total_profit_loss);

#endif
