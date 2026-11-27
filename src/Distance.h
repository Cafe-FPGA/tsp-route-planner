#pragma once

#include <vector>

#include "City.h"

double distance(const City& a, const City& b);

// total length including going from the last city back to the first
double tourLength(const std::vector<City>& cities, const std::vector<int>& order);
