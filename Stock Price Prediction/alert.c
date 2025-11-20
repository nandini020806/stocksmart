#include "alerts.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void init_alert_queue(AlertQueue *queue) {
    queue->front = queue->rear = NULL;
}

void enqueue_alert(AlertQueue *queue, const char *symbol, double threshold) {
    Alert *newAlert = malloc(sizeof(Alert));
    strcpy(newAlert->symbol, symbol);
    newAlert->threshold = threshold;
    newAlert->next = NULL;
    if (!queue->rear) {
        queue->front = queue->rear = newAlert;
    } else {
        queue->rear->next = newAlert;
        queue->rear = newAlert;
    }
}

Alert *dequeue_alert(AlertQueue *queue) {
    if (!queue->front) return NULL;
    Alert *temp = queue->front;
    queue->front = queue->front->next;
    if (!queue->front) queue->rear = NULL;
    return temp;
}

void check_and_trigger_alerts(AlertQueue *queue, Stock *stock) {
    Alert *prev = NULL;
    Alert *curr = queue->front;
    while (curr) {
        if (strcmp(curr->symbol, stock->symbol) == 0) {
            if (stock->curr_price <= curr->threshold) {
                printf("Alert: %s dropped below %.2f, current price: %.2f\n", stock->symbol, curr->threshold, stock->curr_price);
                // Remove alert
                Alert *toRemove = curr;
                if (prev) prev->next = curr->next;
                else queue->front = curr->next;
                if (curr == queue->rear) queue->rear = prev;
                curr = curr->next;
                free(toRemove);
                continue;
            }
        }
        prev = curr;
        curr = curr->next;
    }
}
