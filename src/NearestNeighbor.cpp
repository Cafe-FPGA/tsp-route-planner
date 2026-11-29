#include "NearestNeighbor.h"
#include "Distance.h"

#include <vector>

std::vector<int> nearestNeighborTour(const std::vector<City>& cities, int startIndex) {
    int n = static_cast<int>(cities.size());
    std::vector<int> order;
    if (n == 0) return order;
    order.reserve(n);

    std::vector<bool> visited(n, false);

    int current = startIndex;
    order.push_back(current)  ;
    visited[current] = true;

    // visit the rest, each step hopping to the closest city not visited yet
    for (int step = 1; step < n; step++) {
        int nearest = -1;
         double best = 0.0;
        for (int i = 0; i < n; i++) {
            if (visited[i]) continue;
             double d = distance(cities[current], cities[i]);
              if (nearest == -1 || d < best) {
                best = d;
                nearest = i;
              }
        }
        order.push_back(nearest);
        visited[nearest] = true;
        current = nearest;
    }

    return order;
}
