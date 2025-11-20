/*
 * ===================================================================
 * Windows + Linux Compatible API Fetch and Prediction Module
 * ===================================================================
 *
 * This file connects to the Alpha Vantage API, downloads stock data,
 * parses JSON using cJSON, and performs a basic price prediction
 * (a simple moving average model for demonstration).
 *
 * Dependencies:
 *   - libcurl  (for HTTP)
 *   - cJSON    (for JSON parsing)
 * Compile with:
 *   gcc *.c -o stock.exe -I"C:\msys64\mingw64\include" \
 *     -L"C:\msys64\mingw64\lib" -lcjson -lcurl -lssl -lcrypto -lws2_32 -lm -O2
 * ===================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <cjson/cJSON.h>
#include "api_fetch.h"   // defines PredictionPayload struct

// -------------------------------------------------------------------
// A simple structure used by libcurl to store downloaded data
// -------------------------------------------------------------------
struct MemoryStruct {
    char *memory;
    size_t size;
};

// -------------------------------------------------------------------
// Callback function to write HTTP data into a buffer
// -------------------------------------------------------------------
static size_t WriteMemoryCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    struct MemoryStruct *mem = (struct MemoryStruct *)userp;

    char *ptr = realloc(mem->memory, mem->size + realsize + 1);
    if (ptr == NULL) {
        fprintf(stderr, "❌ Out of memory during curl write!\n");
        return 0;
    }

    mem->memory = ptr;
    memcpy(&(mem->memory[mem->size]), contents, realsize);
    mem->size += realsize;
    mem->memory[mem->size] = 0;

    return realsize;
}

// -------------------------------------------------------------------
// Core function: Fetch and predict stock price using Alpha Vantage
// -------------------------------------------------------------------
PredictionPayload fetch_and_predict(const char *symbol, const char *api_key) {
    PredictionPayload result = {0};
    result.valid = 0;

    // Initialize libcurl
    CURL *curl_handle;
    CURLcode res;

    struct MemoryStruct chunk;
    chunk.memory = malloc(1);  // initial empty buffer
    chunk.size = 0;

    curl_handle = curl_easy_init();
    if (!curl_handle) {
        fprintf(stderr, "❌ curl_easy_init() failed\n");
        free(chunk.memory);
        return result;
    }

    // Construct the API URL
    char url[512];
    snprintf(url, sizeof(url),
             "https://www.alphavantage.co/query?function=TIME_SERIES_DAILY&symbol=%s&apikey=%s",
             symbol, api_key);

    // Configure curl
    curl_easy_setopt(curl_handle, CURLOPT_URL, url);
    curl_easy_setopt(curl_handle, CURLOPT_WRITEFUNCTION, WriteMemoryCallback);
    curl_easy_setopt(curl_handle, CURLOPT_WRITEDATA, (void *)&chunk);
    curl_easy_setopt(curl_handle, CURLOPT_USERAGENT, "stock-predictor/1.0");
    curl_easy_setopt(curl_handle, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYPEER, 0L);  // optional
    curl_easy_setopt(curl_handle, CURLOPT_SSL_VERIFYHOST, 0L);

    // Perform the request
    res = curl_easy_perform(curl_handle);
    if (res != CURLE_OK) {
        fprintf(stderr, "❌ curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl_handle);
        free(chunk.memory);
        return result;
    }

    // Parse JSON
    cJSON *root = cJSON_Parse(chunk.memory);
    if (!root) {
        fprintf(stderr, "❌ Failed to parse JSON.\n");
        curl_easy_cleanup(curl_handle);
        free(chunk.memory);
        return result;
    }

    // Navigate to the time series object
    cJSON *time_series = cJSON_GetObjectItemCaseSensitive(root, "Time Series (Daily)");
    if (!cJSON_IsObject(time_series)) {
        fprintf(stderr, "⚠️ API response missing 'Time Series (Daily)' for %s\n", symbol);
        cJSON_Delete(root);
        curl_easy_cleanup(curl_handle);
        free(chunk.memory);
        return result;
    }

    // Loop through the last few data points to compute a simple prediction
    double prices[5] = {0};
    int count = 0;

    cJSON *day = NULL;
    cJSON_ArrayForEach(day, time_series) {
        if (count >= 5) break;

        cJSON *day_data = cJSON_GetObjectItemCaseSensitive(time_series, day->string);
        if (cJSON_IsObject(day_data)) {
            cJSON *close_val = cJSON_GetObjectItemCaseSensitive(day_data, "4. close");
            if (cJSON_IsString(close_val) && close_val->valuestring) {
                prices[count++] = atof(close_val->valuestring);
            }
        }
    }

    if (count == 0) {
        fprintf(stderr, "⚠️ No price data found for %s\n", symbol);
        cJSON_Delete(root);
        curl_easy_cleanup(curl_handle);
        free(chunk.memory);
        return result;
    }

    // Basic moving average prediction
    double sum = 0.0;
    for (int i = 0; i < count; i++) sum += prices[i];
    double avg = sum / count;

    result.original_price = prices[0];
    result.predicted_price = avg * 1.02;  // +2% growth assumption
    result.valid = 1;

    // Clean up
    cJSON_Delete(root);
    curl_easy_cleanup(curl_handle);
    free(chunk.memory);

    return result;
}
