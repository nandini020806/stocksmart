#ifndef ALERTS_H
#define ALERTS_H

#include "stock_db.h"

typedef struct Alert {
    char symbol[20];
    double threshold;
    struct Alert *next;
} Alert;

typedef struct {
    Alert *front;
    Alert *rear;
} AlertQueue;

void enqueue_alert(AlertQueue *queue, const char *symbol, double threshold);
void check_and_trigger_alerts(AlertQueue *queue, Stock *stock);

#endif
