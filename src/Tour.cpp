#include "Tour.h"
using namespace std;

bool isValidRoute(const vector<int>& route, int n, int start) {
    if (n == 0 || (int)route.size() != n)
        return false;
    if (route[0] != start)
        return false;

    vector<bool> seen(n, false);
    for (int city : route) {
        if (city < 0 || city >= n || seen[city])
            return false;
        seen[city] = true;
    }
    return true;
}
