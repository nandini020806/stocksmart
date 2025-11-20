
#include <stdio.h>
#include "report_display.h"

void print_report_header() {
    printf("+-------+--------+--------------------+------------+------------+----------+\n");
    printf("| Rank  | Symbol | Company            | Current $  | Profit %%   | Volume   |\n");
    printf("+-------+--------+--------------------+------------+------------+----------+\n");
}

void print_stock_report_line(RankedStock *rStock) {
    printf("| %-5d | %-6s | %-18s | %10.2f | %10.2f | %8d |\n",
        rStock->rank,
        rStock->stock->symbol,
        rStock->stock->company,
        rStock->stock->curr_price,
        rStock->performance,
        rStock->stock->volume);
}

void print_full_report(RankedStock stocks[], int count) {
    print_report_header();
    for (int i = 0; i < count; i++) {
        print_stock_report_line(&stocks[i]);
    }
    printf("+-------+--------+--------------------+------------+------------+----------+\n");
}
