#pragma once

#include <vector>

#include "City.h"

// same as nearestNeighborTour, rotate the finished route so it starts at startIndex
std::vector<int> greedyEdgeTour(const std::vector<City>& cities, int startIndex);
