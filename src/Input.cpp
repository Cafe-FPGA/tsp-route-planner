#include "Input.h"
#include <cctype>
#include <cstdlib>
#include <iostream>
using namespace std;

string trim(const string& s) {
    int start = 0;
    int end = (int)s.size() - 1;
    while (start <= end && isspace((unsigned char)s[start]))
        start++;
    while (end >= start && isspace((unsigned char)s[end]))
        end--;
    return s.substr(start, end - start + 1);
}

bool parseInt(const string& input, long long& result) {
    // take out commas so people can type 10,000
    string s;
    for (char c : trim(input)) {
        if (c != ',')
            s += c;
    }
    if (s.empty())
        return false;

    try {
        size_t pos;
        result = stoll(s, &pos);
        return pos == s.size();  // stoll stops early on stuff like "12abc" or "3.5"
    } catch (...) {
        return false;  // not a number or too big
    }
}

string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        // input got closed (ctrl+z or piped file ran out), nothing else to do
        cout << "\nNo more input, exiting." << endl;
        exit(0);
    }
    if (!line.empty() && line.back() == '\r')
        line.pop_back();
    return line;
}

int readInt(const string& prompt, int lo, int hi) {
    while (true) {
        long long value;
        if (parseInt(readLine(prompt), value) && value >= lo && value <= hi)
            return (int)value;
        cout << "Enter a number from " << lo << " to " << hi << "." << endl;
    }
}
