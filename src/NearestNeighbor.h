#pragma once

#include <vector>

#include "City.h"

// returns every index once starting with startIndex (don't repeat the start at the end)
std::vector<int> nearestNeighborTour(const std::vector<City>& cities, int startIndex);
