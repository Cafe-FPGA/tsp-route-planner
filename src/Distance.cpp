#include "Distance.h"

#include <cmath>

// TODO Adam: temporary. the tsp file says EUC_2D which rounds each distance,
// not sure if we want that or not

/*
   I think we should round the final tsp tour distance, but not the individual
   distances between cities. To how many decimal places the final tour distance
   should be rounded to is up to you. Check in with other group memeber to see
   if this is fine or not.
*/

double distance(const City& a, const City& b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

double tourLength(const std::vector<City>& cities, const std::vector<int>& order) {
    if (order.size() < 2) return 0.0;

    double total = 0.0;
    for (std::size_t i = 0; i + 1 < order.size(); i++) {
        total += distance(cities[order[i]], cities[order[i + 1]]);
    }
    total += distance(cities[order.back()], cities[order.front()]);
    return total;
}
