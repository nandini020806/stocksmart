#include "profit_loss.h"
#include <stdlib.h>
#include <string.h>

ProfitLoss* analyze_profit_loss(int *count, float *total_profit_loss) {
    ProfitLoss *results = malloc(sizeof(ProfitLoss) * TABLE_SIZE);
    *count = 0;
    *total_profit_loss = 0;

    for (int i = 0; i < TABLE_SIZE; i++) {
        Stock *curr = hashTable[i];
        while (curr) {
            float pnl = (curr->curr_price - curr->buy_price) * curr->volume;
            strcpy(results[*count].symbol, curr->symbol);
            results[*count].profit_loss = pnl;
            (*count)++;
            *total_profit_loss += pnl;
            curr = curr->next;
        }
    }
    return results;
}
