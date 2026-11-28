#pragma once
#include <string>
#include <vector>
#include "City.h"

// saves as .bmp since it doesn't need any libraries and windows/mac can open it

struct Color {
    unsigned char r, g, b;
};

class Image {
public:
    Image(int w, int h);

    void setPixel(int x, int y, Color c);  // does nothing if it's off the image
    Color getPixel(int x, int y);
    void drawLine(int x0, int y0, int x1, int y1, Color c);
    void drawDot(int cx, int cy, int radius, Color c);
    bool saveBMP(const std::string& filename);

    int width;
    int height;

private:
    std::vector<Color> pixels;  // row 0 is the top
};

// draws the whole route (and the line back to the start) on a white background
bool exportRoute(const std::string& filename, const std::vector<City>& cities, const std::vector<int>& route,
                 int imageWidth = 1600);
