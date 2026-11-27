#include "Output.h"
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
using namespace std;

string addCommas(double value, int decimals) {
    stringstream ss;
    ss << fixed << setprecision(decimals) << fabs(value);
    string num = ss.str();

    string whole = num;
    string decimalPart = "";
    size_t dot = num.find('.');
    if (dot != string::npos) {
        whole = num.substr(0, dot);
        decimalPart = num.substr(dot);
    }

    // go from the right and put a comma every 3 digits
    string result = "";
    int count = 0;
    for (int i = (int)whole.size() - 1; i >= 0; i--) {
        result = whole[i] + result;
        count++;
        if (count % 3 == 0 && i != 0)
            result = "," + result;
    }

    // check for actual digits so we dont print -0.00
    if (value < 0 && num.find_first_not_of("0.") != string::npos)
        result = "-" + result;
    return result + decimalPart;
}

string formatTime(double ms) {
    stringstream ss;
    ss << fixed;
    if (ms < 1)
        ss << setprecision(3) << ms << " ms";
    else if (ms < 1000)
        ss << setprecision(1) << ms << " ms";
    else if (ms < 60000)
        ss << setprecision(2) << ms / 1000 << " s";
    else {
        int minutes = (int)(ms / 60000);
        double seconds = (ms - minutes * 60000) / 1000;
        ss << minutes << " min " << setprecision(1) << seconds << " s";
    }
    return ss.str();
}

double percentDiff(double a, double b) {
    if (b == 0)
        return 0;
    return (a - b) / b * 100;
}

string routePreview(const vector<City>& cities, const vector<int>& route, int showEachEnd) {
    if (route.empty())
        return "(empty)";

    int n = route.size();
    string s = "";
    if (n <= showEachEnd * 2) {
        for (int i = 0; i < n; i++)
            s += to_string(cities[route[i]].id) + " -> ";
    } else {
        for (int i = 0; i < showEachEnd; i++)
            s += to_string(cities[route[i]].id) + " -> ";
        s += "... (" + addCommas(n - showEachEnd * 2, 0) + " more) ... -> ";
        for (int i = n - showEachEnd; i < n; i++)
            s += to_string(cities[route[i]].id) + " -> ";
    }
    s += to_string(cities[route[0]].id);  // back to the start
    return s;
}

void printResult(const vector<City>& cities, const RunResult& r) {
    cout << endl << r.name << endl;
    cout << "  Route:    " << routePreview(cities, r.route) << endl;
    cout << "  Distance: " << addCommas(r.length) << endl;
    cout << "  Time:     " << formatTime(r.ms) << endl;
    cout << "  Valid:    " << (r.valid ? "yes" : "NO") << endl;
}

void printComparison(const RunResult& nn, const RunResult& greedy) {
    cout << endl;
    cout << left << setw(18) << "Method" << right << setw(20) << "Distance" << setw(14) << "Time" << endl;
    cout << string(52, '-') << endl;
    cout << left << setw(18) << nn.name << right << setw(20) << addCommas(nn.length) << setw(14) << formatTime(nn.ms) << endl;
    cout << left << setw(18) << greedy.name << right << setw(20) << addCommas(greedy.length) << setw(14) << formatTime(greedy.ms) << endl;
    cout << string(52, '-') << endl;

    double diff = percentDiff(nn.length, greedy.length);
    cout << fixed << setprecision(2);
    if (fabs(diff) < 0.005)
        cout << "Both routes are the same length." << endl;
    else if (diff > 0)
        cout << "Greedy Edge route is " << diff << "% shorter than Nearest Neighbor." << endl;
    else
        cout << "Nearest Neighbor route is " << -diff << "% shorter than Greedy Edge." << endl;

    if (nn.ms > 0 && greedy.ms > 0) {
        if (nn.ms < greedy.ms)
            cout << "Nearest Neighbor was " << greedy.ms / nn.ms << "x faster." << endl;
        else
            cout << "Greedy Edge was " << nn.ms / greedy.ms << "x faster." << endl;
    }
    cout.unsetf(ios::fixed);
    cout << setprecision(6);

    if (!nn.valid || !greedy.valid)
        cout << "WARNING: one of the routes isn't valid so these numbers are wrong" << endl;
}

bool saveResultToCsv(const string& file, int cityCount, int startId, const RunResult& r) {
    // only write the header if the file is new
    bool newFile;
    {
        ifstream check(file);
        newFile = !check.good() || check.peek() == EOF;
    }

    ofstream out(file, ios::app);
    if (!out)
        return false;
    if (newFile)
        out << "method,cities,start_id,length,ms,valid" << endl;
    out << r.name << "," << cityCount << "," << startId << "," << fixed << setprecision(3) << r.length << ","
        << r.ms << "," << (r.valid ? 1 : 0) << endl;
    return true;
}
