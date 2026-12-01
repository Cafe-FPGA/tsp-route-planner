#include "GreedyEdge.h"
#include "Distance.h"

#include <vector>
#include <algorithm>

// cities:     the full list of cities loaded from the data file
// startIndex: which city the route should start at
// returns:    the visit order as a list of city positions, starting at startIndex.
//             the menu and output code use this to print the route and draw the image.

// how many close neighbors each city looks at
const int NEIGHBORS = 10;

// a connection between two cities and its length
struct Connection {
    double length;
    int a;
    int b;
};

static bool compareConnections(Connection first, Connection second) {
    return first.length < second.length;
}

// union-find: which group a city belongs to
static int findGroup(std::vector<int>& group, int a) {
    while (group[a] != a) {
        group[a] = group[group[a]];
        a = group[a];
    }
    return a;
}

// start at an end city and follow the chain to the city at the other end
static int otherEnd(std::vector<std::vector<int>>& adj, int start) {
    int previous = -1;
    int current = start;
    while (true) {
        int next = -1;
        for (int k = 0; k < (int)adj[current].size(); k++) {
            if (adj[current][k] != previous) {
                next = adj[current][k];
                break;
            }
        }
        if (next == -1) {
            return current;
        }
        previous = current;
        current = next;
    }
}

std::vector<int> greedyEdgeTour(const std::vector<City>& cities, int startIndex) {
    int n = cities.size();
    std::vector<int> order;
    if (n == 0) {
        return order;
    }
    if (n == 1) {
        order.push_back(startIndex);
        return order;
    }

    // step 1: find each city's closest neighbors.
    // sort the cities left to right, then for each city search outward
    // and stop once the cities are too far away left/right to be closer.
    std::vector<int> byX(n);
    for (int i = 0; i < n; i++) {
        byX[i] = i;
    }
    std::sort(byX.begin(), byX.end(), [&](int p, int q) {
        return cities[p].x < cities[q].x;
    });

    int k = NEIGHBORS;
    if (k > n - 1) {
        k = n - 1;
    }

    std::vector<Connection> connections;
    for (int pos = 0; pos < n; pos++) {
        int i = byX[pos];
        std::vector<Connection> best; // this city's closest so far, shortest first

        for (int dir = -1; dir <= 1; dir += 2) {
            int p = pos + dir;
            while (p >= 0 && p < n) {
                int j = byX[p];
                double dx = cities[j].x - cities[i].x;
                if (dx < 0) {
                    dx = -dx;
                }
                // everything further out is at least this far away, so stop
                if ((int)best.size() == k && dx >= best.back().length) {
                    break;
                }
                Connection c;
                c.length = distance(cities[i], cities[j]);
                c.a = i;
                c.b = j;
                if ((int)best.size() < k || c.length < best.back().length) {
                    // insert in order, drop the farthest if we have too many
                    int spot = best.size();
                    while (spot > 0 && best[spot - 1].length > c.length) {
                        spot--;
                    }
                    best.insert(best.begin() + spot, c);
                    if ((int)best.size() > k) {
                        best.pop_back();
                    }
                }
                p += dir;
            }
        }

        for (int t = 0; t < (int)best.size(); t++) {
            connections.push_back(best[t]);
        }
    }

    // step 2: shortest first
    std::sort(connections.begin(), connections.end(), compareConnections);

    // step 3: keep the good connections (max two per city, no loops yet)
    std::vector<int> degree(n, 0);
    std::vector<std::vector<int>> adj(n);
    std::vector<int> group(n);
    for (int i = 0; i < n; i++) {
        group[i] = i;
    }

    for (int i = 0; i < (int)connections.size(); i++) {
        int a = connections[i].a;
        int b = connections[i].b;
        if (degree[a] >= 2 || degree[b] >= 2) {
            continue;
        }
        int ga = findGroup(group, a);
        int gb = findGroup(group, b);
        if (ga == gb) {
            continue; // would close a loop early
        }
        adj[a].push_back(b);
        adj[b].push_back(a);
        degree[a]++;
        degree[b]++;
        group[ga] = gb;
    }

    // step 4: only looking at close neighbors can leave a few separate chains.
    // join them: from the end of one chain, hop to the closest end of another.
    std::vector<int> ends;
    for (int i = 0; i < n; i++) {
        if (degree[i] < 2) {
            ends.push_back(i);
        }
    }

    int firstEnd = ends[0];
    int tail = otherEnd(adj, firstEnd);
    while (true) {
        int closest = -1;
        double bestLength = 0.0;
        int tailGroup = findGroup(group, tail);
        for (int e = 0; e < (int)ends.size(); e++) {
            int c = ends[e];
            if (degree[c] >= 2 || findGroup(group, c) == tailGroup) {
                continue;
            }
            double d = distance(cities[tail], cities[c]);
            if (closest == -1 || d < bestLength) {
                bestLength = d;
                closest = c;
            }
        }
        if (closest == -1) {
            break; // everything is one chain now
        }
        int nextTail = otherEnd(adj, closest);
        adj[tail].push_back(closest);
        adj[closest].push_back(tail);
        degree[tail]++;
        degree[closest]++;
        group[tailGroup] = findGroup(group, closest);
        tail = nextTail;
    }

    // close the loop
    adj[tail].push_back(firstEnd);
    adj[firstEnd].push_back(tail);

    // step 5: walk the loop from the start city
    std::vector<bool> visited(n, false);
    int current = startIndex;
    int previous = -1;
    for (int step = 0; step < n; step++) {
        order.push_back(current);
        visited[current] = true;
        int next = -1;
        for (int t = 0; t < (int)adj[current].size(); t++) {
            int neighbor = adj[current][t];
            if (neighbor != previous && visited[neighbor] == false) {
                next = neighbor;
                break;
            }
        }
        if (next == -1) {
            break;
        }
        previous = current;
        current = next;
    }

    return order;
}
