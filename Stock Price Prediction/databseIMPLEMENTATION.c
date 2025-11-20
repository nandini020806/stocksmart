#include "trend_analysis.h"
#include "stock_db.h"

unsigned int hash(char *symbol) {
    unsigned int h = 0;
    while (*symbol) h = (h << 5) + *symbol++;
    return h % TABLE_SIZE;
}

void insert_stock(char *symbol, char *company, float curr_price, float buy_price, int volume) {
    unsigned int idx = hash(symbol);
    Stock *newStock = malloc(sizeof(Stock));
    strcpy(newStock->symbol, symbol);
    strcpy(newStock->company, company);
    newStock->curr_price = curr_price;
    newStock->buy_price = buy_price;
    newStock->volume = volume;
    newStock->next = hashTable[idx];
    hashTable[idx] = newStock;
}

Stock *search_stock(char *symbol) {
    unsigned int idx = hash(symbol);
    Stock *curr = hashTable[idx];
    while (curr) {
        if (strcmp(curr->symbol, symbol) == 0) return curr;
        curr = curr->next;
    }
    return NULL;
}

// AVL helper functions for height, rotation omitted for brevity (include standard AVL rotation logic)

int max(int a, int b) { return a > b ? a : b; }
int height(AVLNode *N) { return N ? N->height : 0; }

AVLNode* rightRotate(AVLNode *y) {
    AVLNode *x = y->left;
    AVLNode *T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;
    return x;
}

AVLNode* leftRotate(AVLNode *x) {
    AVLNode *y = x->right;
    AVLNode *T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;
    return y;
}

int getBalance(AVLNode *N) {
    return N ? height(N->left) - height(N->right) : 0;
}

AVLNode* insertAVL(AVLNode *node, Stock *stock) {
    if (!node) {
        AVLNode *newNode = malloc(sizeof(AVLNode));
        newNode->stock = stock;
        newNode->left = newNode->right = NULL;
        newNode->height = 1;
        return newNode;
    }
    if (stock->curr_price < node->stock->curr_price)
        node->left = insertAVL(node->left, stock);
    else if (stock->curr_price > node->stock->curr_price)
        node->right = insertAVL(node->right, stock);
    else
        return node; // duplicate

    node->height = 1 + max(height(node->left), height(node->right));
    int balance = getBalance(node);

    if (balance > 1 && stock->curr_price < node->left->stock->curr_price)
        return rightRotate(node);
    if (balance < -1 && stock->curr_price > node->right->stock->curr_price)
        return leftRotate(node);
    if (balance > 1 && stock->curr_price > node->left->stock->curr_price) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && stock->curr_price < node->right->stock->curr_price) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

void inorderAVL(AVLNode *root) {
    if (root) {
        inorderAVL(root->left);
        printf("%s: %.2f\n", root->stock->symbol, root->stock->curr_price);
        inorderAVL(root->right);
    }
}
