#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include "ImageExport.h"
#include "Input.h"
#include "Output.h"
#include "Tour.h"
using namespace std;

// ---------- input ----------

TEST_CASE("trim", "[input]") {
    REQUIRE(trim("  hi  ") == "hi");
    REQUIRE(trim("\t5\r\n") == "5");
    REQUIRE(trim("") == "");
    REQUIRE(trim("    ") == "");
}

TEST_CASE("parseInt accepts whole numbers", "[input]") {
    long long x;
    REQUIRE(parseInt("42", x));
    REQUIRE(x == 42);
    REQUIRE(parseInt("  -7 ", x));
    REQUIRE(x == -7);
    REQUIRE(parseInt("10,000", x));
    REQUIRE(x == 10000);
}

TEST_CASE("parseInt rejects junk", "[input]") {
    long long x;
    REQUIRE_FALSE(parseInt("", x));
    REQUIRE_FALSE(parseInt("abc", x));
    REQUIRE_FALSE(parseInt("12abc", x));
    REQUIRE_FALSE(parseInt("3.5", x));
    REQUIRE_FALSE(parseInt("99999999999999999999999", x));
}

// ---------- output ----------

TEST_CASE("addCommas", "[output]") {
    REQUIRE(addCommas(0) == "0.00");
    REQUIRE(addCommas(999.5) == "999.50");
    REQUIRE(addCommas(1000) == "1,000.00");
    REQUIRE(addCommas(1234567.891) == "1,234,567.89");
    REQUIRE(addCommas(100000, 0) == "100,000");
    REQUIRE(addCommas(-2500.1, 1) == "-2,500.1");
    REQUIRE(addCommas(-0.001) == "0.00");
}

TEST_CASE("formatTime", "[output]") {
    REQUIRE(formatTime(0.25) == "0.250 ms");
    REQUIRE(formatTime(12.34) == "12.3 ms");
    REQUIRE(formatTime(1500) == "1.50 s");
    REQUIRE(formatTime(90500) == "1 min 30.5 s");
}

TEST_CASE("percentDiff", "[output]") {
    REQUIRE(percentDiff(125, 100) == Catch::Approx(25.0));
    REQUIRE(percentDiff(75, 100) == Catch::Approx(-25.0));
    REQUIRE(percentDiff(5, 0) == 0);
}

TEST_CASE("routePreview", "[output]") {
    vector<City> cities;
    for (int i = 1; i <= 20; i++)
        cities.push_back({i * 10, (double)i, (double)i * 2});

    REQUIRE(routePreview(cities, {0, 1, 2}) == "10 -> 20 -> 30 -> 10");

    vector<int> all;
    for (int i = 0; i < 20; i++)
        all.push_back(i);
    REQUIRE(routePreview(cities, all, 2) == "10 -> 20 -> ... (16 more) ... -> 190 -> 200 -> 10");
}

TEST_CASE("csv only writes the header once", "[output]") {
    string file = "test_runs.csv";
    remove(file.c_str());

    RunResult r;
    r.name = "Greedy Edge";
    r.length = 1234.5;
    r.ms = 6.5;
    r.valid = true;
    REQUIRE(saveResultToCsv(file, 1000, 7, r));
    REQUIRE(saveResultToCsv(file, 1000, 7, r));

    ifstream in(file);
    vector<string> lines;
    string line;
    while (getline(in, line))
        lines.push_back(line);
    in.close();
    remove(file.c_str());

    REQUIRE(lines.size() == 3);
    REQUIRE(lines[0] == "method,cities,start_id,length,ms,valid");
    REQUIRE(lines[1] == "Greedy Edge,1000,7,1234.500,6.500,1");
}

// ---------- route check ----------

TEST_CASE("valid route passes", "[tour]") {
    REQUIRE(isValidRoute({2, 0, 3, 1}, 4, 2));
}

TEST_CASE("bad routes fail", "[tour]") {
    REQUIRE_FALSE(isValidRoute({0, 1, 2, 3}, 4, 2));     // wrong start
    REQUIRE_FALSE(isValidRoute({0, 1, 2}, 4, 0));        // missing a city
    REQUIRE_FALSE(isValidRoute({0, 1, 2, 3, 0}, 4, 0));  // start repeated at the end
    REQUIRE_FALSE(isValidRoute({0, 1, 1, 3}, 4, 0));     // duplicate
    REQUIRE_FALSE(isValidRoute({0, 1, 9, 3}, 4, 0));     // out of range
    REQUIRE_FALSE(isValidRoute({}, 0, 0));
}

// ---------- image ----------

static unsigned int read4(const vector<unsigned char>& b, int at) {
    return b[at] | (b[at + 1] << 8) | (b[at + 2] << 16) | ((unsigned int)b[at + 3] << 24);
}

static vector<unsigned char> readFile(const string& file) {
    ifstream in(file, ios::binary);
    return vector<unsigned char>(istreambuf_iterator<char>(in), istreambuf_iterator<char>());
}

TEST_CASE("drawLine hits both ends", "[image]") {
    Image img(20, 20);
    img.drawLine(2, 3, 15, 11, {255, 0, 0});
    REQUIRE(img.getPixel(2, 3).g == 0);
    REQUIRE(img.getPixel(15, 11).g == 0);
    REQUIRE(img.getPixel(0, 19).g == 255);  // still white
}

TEST_CASE("drawing off the edge doesn't crash", "[image]") {
    Image img(10, 10);
    img.drawLine(-50, -50, 60, 60, {1, 2, 3});
    img.drawDot(0, 0, 5, {1, 2, 3});
    REQUIRE(img.getPixel(5, 5).b == 3);
}

TEST_CASE("bmp header is right", "[image]") {
    string file = "test_image.bmp";
    Image img(13, 7);  // odd width so the rows need padding
    REQUIRE(img.saveBMP(file));

    vector<unsigned char> bytes = readFile(file);
    remove(file.c_str());

    int rowSize = 40;  // 13 * 3 = 39, padded to 40
    REQUIRE(bytes.size() == 54 + rowSize * 7);
    REQUIRE(bytes[0] == 'B');
    REQUIRE(bytes[1] == 'M');
    REQUIRE(read4(bytes, 2) == bytes.size());
    REQUIRE(read4(bytes, 18) == 13);
    REQUIRE(read4(bytes, 22) == 7);
}

TEST_CASE("exportRoute makes an image", "[image]") {
    vector<City> cities = {{1, 30, 90}, {2, 30, 80}, {3, 40, 80}, {4, 40, 90}};
    string file = "test_route.bmp";
    REQUIRE(exportRoute(file, cities, {0, 1, 2, 3}, 400));

    vector<unsigned char> bytes = readFile(file);
    remove(file.c_str());
    REQUIRE(bytes[0] == 'B');
    REQUIRE(read4(bytes, 18) == 400);
}

TEST_CASE("exportRoute with no route", "[image]") {
    REQUIRE_FALSE(exportRoute("nope.bmp", {}, {}));
}
