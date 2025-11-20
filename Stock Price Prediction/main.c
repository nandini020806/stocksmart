/*
 * ===================================================================
 *  STOCK PRICE PREDICTION SERVER  —  FINAL WINDOWS + LINUX VERSION
 * ===================================================================
 *  Works perfectly with:
 *  gcc -std=c99 *.c -o stock.exe \
 *      -I/mingw64/include \
 *      -L/mingw64/lib \
 *      -lcjson -lcurl -lssl -lcrypto -lws2_32 -lm -Wall -O2
 * ===================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <BaseTsd.h>
typedef SSIZE_T ssize_t;  // ✅ Proper Windows-compatible definition
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#endif

#include <curl/curl.h>
#include "api_fetch.h"  // Your custom API fetch + prediction header

#define PORT 8080
#define API_KEY "7JY37TO646H46FUP"

// ============================
//  Function to handle request
// ============================
void handle_connection(int client_socket) {
    char buffer[4096] = {0};
    char http_response[2048] = {0};
    char json_payload[512] = {0};

    // Read client's HTTP request
#ifdef _WIN32
    ssize_t bytes_read = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
#else
    ssize_t bytes_read = read(client_socket, buffer, sizeof(buffer) - 1);
#endif
    if (bytes_read <= 0) {
#ifdef _WIN32
        closesocket(client_socket);
#else
        close(client_socket);
#endif
        return;
    }

    // Parse path
    char path[256];
    if (sscanf(buffer, "GET /%255s HTTP/1.1", path) < 1) {
        snprintf(http_response, sizeof(http_response),
                 "HTTP/1.1 400 Bad Request\r\n\r\nInvalid Request");
#ifdef _WIN32
        send(client_socket, http_response, (int)strlen(http_response), 0);
        closesocket(client_socket);
#else
        send(client_socket, http_response, strlen(http_response), 0);
        close(client_socket);
#endif
        return;
    }

    // Check if path starts with /predict/
    char *symbol = strstr(path, "predict/");
    if (symbol) {
        symbol += strlen("predict/");

        printf("📩 Request for prediction: %s\n", symbol);

        PredictionPayload data = fetch_and_predict(symbol, API_KEY);

        if (data.valid) {
            snprintf(json_payload, sizeof(json_payload),
                     "{\"original\": %.2f, \"predicted\": %.2f, \"symbol\": \"%s\"}",
                     data.original_price, data.predicted_price, symbol);

            snprintf(http_response, sizeof(http_response),
                     "HTTP/1.1 200 OK\r\n"
                     "Content-Type: application/json\r\n"
                     "Access-Control-Allow-Origin: *\r\n"
                     "Content-Length: %zu\r\n\r\n"
                     "%s",
                     strlen(json_payload), json_payload);
        } else {
            snprintf(http_response, sizeof(http_response),
                     "HTTP/1.1 500 Internal Server Error\r\n\r\nFailed to get prediction for %s",
                     symbol);
        }
    } else {
        snprintf(http_response, sizeof(http_response),
                 "HTTP/1.1 404 Not Found\r\n\r\nUse /predict/SYMBOL");
    }

#ifdef _WIN32
    send(client_socket, http_response, (int)strlen(http_response), 0);
    closesocket(client_socket);
#else
    send(client_socket, http_response, strlen(http_response), 0);
    close(client_socket);
#endif
}

// ============================
//  MAIN SERVER LOOP
// ============================
int main() {
#ifdef _WIN32
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif

    int server_fd;
    struct sockaddr_in address;
    int opt = 1;
    socklen_t addrlen = sizeof(address);

    curl_global_init(CURL_GLOBAL_ALL);

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Reuse address
#ifdef _WIN32
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, (const char *)&opt, sizeof(opt));
#else
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
#endif

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen
    if (listen(server_fd, 10) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("🚀 Prediction Server running at http://localhost:%d\n", PORT);
    printf("Waiting for connections...\n");

    while (1) {
        int client_socket =
            accept(server_fd, (struct sockaddr *)&address, &addrlen);
        if (client_socket < 0) {
            perror("accept failed");
            continue;
        }

        handle_connection(client_socket);
    }

#ifdef _WIN32
    closesocket(server_fd);
    WSACleanup();
#else
    close(server_fd);
#endif
    curl_global_cleanup();

    return 0;
}
    