#ifndef REPORT_DISPLAY_H
#define REPORT_DISPLAY_H

#include "ranking.h"

// Display header for stock report
void print_report_header();

// Display a stock's performance report line
void print_stock_report_line(RankedStock *rStock);

void print_full_report(RankedStock stocks[], int count);

#endif
