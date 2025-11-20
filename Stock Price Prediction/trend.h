#ifndef TREND_ANALYSIS_H
#define TREND_ANALYSIS_H

// Calculate simple moving average of last 'window' prices
float moving_average(float prices[], int size, int window);

// Calculate volatility (standard deviation) of last 'window' prices
float volatility(float prices[], int size, int window);

#endif
