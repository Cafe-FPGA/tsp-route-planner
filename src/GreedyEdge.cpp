#include "GreedyEdge.h"
#include "Distance.h"

#include <vector>
#include <algorithm>
#include <numeric>

// union-find helper: find the group a city currently belongs to
static int findRoot(std::vector<int>& parent, int a) {
    while (parent[a] != a) {
        parent[a] = parent[parent[a]]; // path compression
        a = parent[a];
    }
    return a;
}

std::vector<int> greedyEdgeTour(const std::vector<City>& cities, int startIndex) {
    int n = static_cast<int>(cities.size());
    std::vector<int> order;
    if (n == 0) return order;
    if (n == 1) { order.push_back(startIndex); return order; }

    // build every possible edge (pair of cities) with its distance
    // NOTE: baseline uses all pairs. Next step is to only look at each
    // city's nearest neighbors so this scales to 100k cities.
    struct Edge { double d; int a; int b; };
    std::vector<Edge> edges;
    edges.reserve((size_t)n * (n - 1) / 2);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            edges.push_back({ distance(cities[i], cities[j]), i, j });
        }
    }

    // shortest edges first
    std::sort(edges.begin(), edges.end(), [](const Edge& x, const Edge& y) {
        return x.d < y.d;
    });

    std::vector<int> degree(n, 0);        // edges touching each city (max 2)
    std::vector<std::vector<int>> adj(n); // the neighbors we actually connect
    std::vector<int> parent(n);
    std::iota(parent.begin(), parent.end(), 0);

    int added = 0;
    for (const Edge& e : edges) {
        if (added == n) break;

        // rule 1: a city can only have two connections
        if (degree[e.a] >= 2 || degree[e.b] >= 2) continue;

        int ra = findRoot(parent, e.a);
        int rb = findRoot(parent, e.b);

        // rule 2: don't close a loop early. joining two cities already in the
        // same group would make a small loop, unless it's the final edge that
        // completes the full tour.
        if (ra == rb && added != n - 1) continue;

        // accept the edge
        adj[e.a].push_back(e.b);
        adj[e.b].push_back(e.a);
        degree[e.a]++;
        degree[e.b]++;
        parent[ra] = rb;
        added++;
    }

    // walk the finished loop to produce the visit order, starting at startIndex
    order.reserve(n);
    std::vector<bool> visited(n, false);
    int current = startIndex;
    int prev = -1;
    for (int step = 0; step < n; step++) {
        order.push_back(current);
        visited[current] = true;
        int next = -1;
        for (int nb : adj[current]) {
            if (nb != prev && !visited[nb]) { next = nb; break; }
        }
        if (next == -1) break;
        prev = current;
        current = next;
    }

    return order;
}
