#pragma once
#include <string>
#include <vector>

// what we keep after running one of the algorithms
struct RunResult {
    std::string name;
    std::vector<int> route;  // indexes into the cities vector
    double length = 0;
    double ms = 0;
    bool valid = false;
};

// every city shows up exactly once and the route starts at start
bool isValidRoute(const std::vector<int>& route, int n, int start);
