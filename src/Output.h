#pragma once
#include <string>
#include <vector>
#include "City.h"
#include "Tour.h"

std::string addCommas(double value, int decimals = 2);  // 1234567.8 -> 1,234,567.80
std::string formatTime(double ms);
double percentDiff(double a, double b);  // how much bigger a is than b, in %

// shows the first and last few city ids instead of all 100k
std::string routePreview(const std::vector<City>& cities, const std::vector<int>& route, int showEachEnd = 5);

void printResult(const std::vector<City>& cities, const RunResult& r);
void printComparison(const RunResult& nn, const RunResult& greedy);

// adds one line to the csv we use for the charts
bool saveResultToCsv(const std::string& file, int cityCount, int startId, const RunResult& r);
