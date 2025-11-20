#include "trend_analysis.h"
#include <math.h>

// Calculate simple moving average
float moving_average(float prices[], int size, int window) {
    if (window > size) return -1; // not enough data
    float sum = 0;
    for (int i = size - window; i < size; i++) {
        sum += prices[i];
    }
    return sum / window;
}

// Calculate volatility (standard deviation)
float volatility(float prices[], int size, int window) {
    if (window > size) return -1; // not enough data
    float avg = moving_average(prices, size, window);
    float variance = 0;
    for (int i = size - window; i < size; i++) {
        float diff = prices[i] - avg;
        variance += diff * diff;
    }
    variance /= window;
    return sqrt(variance);
}
