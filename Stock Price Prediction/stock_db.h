#ifndef STOCK_DB_H
#define STOCK_DB_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 100  // you can adjust if needed

typedef struct Stock {
    char symbol[20];
    char company[100];
    double curr_price;
    double buy_price;
    int volume;
    struct Stock *next;   // for hash table chaining
} Stock;

// Global hash table (used by database and graph)
extern Stock* hashTable[TABLE_SIZE];

#endif
