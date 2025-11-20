#ifndef TREND_ANALYSIS_H
#define TREND_ANALYSIS_H

#include "stock_db.h"

typedef struct AVLNode {
    Stock *stock;
    int height;
    struct AVLNode *left;
    struct AVLNode *right;
} AVLNode;

int height(AVLNode *N);
AVLNode* rightRotate(AVLNode *y);
AVLNode* leftRotate(AVLNode *x);
int getBalance(AVLNode *N);
AVLNode* insertAVL(AVLNode *node, Stock *stock);
void inorderAVL(AVLNode *root);

#endif
