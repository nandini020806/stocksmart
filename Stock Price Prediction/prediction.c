#include "prediction.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

/**
 * @brief Implements the "least squares" method to find the line of best fit.
 *
 * This function calculates the slope (m) and y-intercept (b) for the
 * equation y = mx + b, where y is the price and x is the time step.
 */
RegressionResult linear_regression(PriceData *data, int n) {
    double sum_x = 0, sum_y = 0, sum_xy = 0, sum_x_sq = 0;

    for (int i = 0; i < n; i++) {
        sum_x += data[i].time_step;
        sum_y += data[i].price;
        sum_xy += data[i].time_step * data[i].price;
        sum_x_sq += data[i].time_step * data[i].time_step;
    }

    // Formula for the slope (m)
    double denominator = (n * sum_x_sq) - (sum_x * sum_x);
    RegressionResult result;

    if (fabs(denominator) < 1e-9) { 
        // Avoid division by zero; treat as a flat line
        result.slope = 0;
        result.intercept = sum_y / n;
    } else {
        result.slope = ((n * sum_xy) - (sum_x * sum_y)) / denominator;
        result.intercept = (sum_y - (result.slope * sum_x)) / n;
    }

    return result;
}

/**
 * @brief Simple prediction using y = mx + b
 */
double predict_next_price(RegressionResult result, int next_time_step) {
    return (result.slope * next_time_step) + result.intercept;
}
