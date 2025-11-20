#ifndef PREDICTION_H
#define PREDICTION_H

// Holds parsed price data for the model
// We use time_step (1, 2, 3...) as our 'x' axis
typedef struct {
    double price;
    int time_step;
} PriceData;

// Holds the result of the regression (y = mx + b)
// m = slope, b = intercept
typedef struct {
    double slope;
    double intercept;
} RegressionResult;

/**
 * @brief Performs a simple linear regression on a set of price data.
 * @param data An array of PriceData points.
 * @param n The number of points in the array.
 * @return A RegressionResult struct containing the slope and intercept.
 */
RegressionResult linear_regression(PriceData *data, int n);

/**
 * @brief Predicts the next price using the regression model.
 * @param result The regression model (slope and intercept).
 * @param next_time_step The next 'x' value (e.g., if n=20, this is 21).
 * @return The predicted 'y' value (price).
 */
double predict_next_price(RegressionResult result, int next_time_step);

#endif // PREDICTION_H
