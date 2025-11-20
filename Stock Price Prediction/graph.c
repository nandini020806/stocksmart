#include <stdio.h>
#include "graph.h"

// Prints profit/loss color-coded: green for profit, red for loss
void print_profit_loss_graph() {
    printf("\nProfit/Loss Graph:\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        Stock *curr = hashTable[i];
        while (curr) {
            float profit = (curr->curr_price - curr->buy_price) * curr->volume;
            if (profit >= 0) {
                printf("\033[0;32m"); // Green text
                printf("%s: Profit = +%.2f\n", curr->symbol, profit);
            } else {
                printf("\033[0;31m"); // Red text
                printf("%s: Loss = %.2f\n", curr->symbol, profit);
            }
            printf("\033[0m"); // Reset color
            curr = curr->next;
        }
    }
}
