#include "NearestNeighbor.h"

// TODO Nahu: temporary, just goes in file order so the menu has a route to show

std::vector<int> nearestNeighborTour(const std::vector<City>& cities, int startIndex) {
    int n = static_cast<int>(cities.size());
    std::vector<int> order;
    order.reserve(n);
    for (int i = 0; i < n; i++) {
        order.push_back((startIndex + i) % n);
    }
    return order;
}
