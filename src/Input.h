#pragma once
#include <string>

std::string trim(const std::string& s);

// true if the whole string is a number (so "12abc" fails), commas are ok
bool parseInt(const std::string& input, long long& result);

// these keep asking until they get a valid answer
std::string readLine(const std::string& prompt);
int readInt(const std::string& prompt, int lo, int hi);
