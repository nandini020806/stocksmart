#ifndef API_FETCH_H
#define API_FETCH_H

typedef struct {
    double original_price;
    double predicted_price;
    int valid;
} PredictionPayload;

PredictionPayload fetch_and_predict(const char *symbol, const char *api_key);

#endif
