#include "ImageExport.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
using namespace std;

Image::Image(int w, int h) {
    width = w;
    height = h;
    pixels.resize(w * h, Color{255, 255, 255});
}

void Image::setPixel(int x, int y, Color c) {
    if (x < 0 || y < 0 || x >= width || y >= height)
        return;
    pixels[y * width + x] = c;
}

Color Image::getPixel(int x, int y) {
    return pixels[y * width + x];
}

// bresenham's line algorithm (the version on wikipedia that works for every direction)
void Image::drawLine(int x0, int y0, int x1, int y1, Color c) {
    int dx = abs(x1 - x0);
    int dy = -abs(y1 - y0);
    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;

    while (true) {
        setPixel(x0, y0, c);
        if (x0 == x1 && y0 == y1)
            break;
        int e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y0 += sy;
        }
    }
}

void Image::drawDot(int cx, int cy, int radius, Color c) {
    for (int y = -radius; y <= radius; y++)
        for (int x = -radius; x <= radius; x++)
            if (x * x + y * y <= radius * radius)
                setPixel(cx + x, cy + y, c);
}

// bmp stores numbers little endian, lowest byte first
static void writeBytes(ofstream& out, unsigned int value, int numBytes) {
    for (int i = 0; i < numBytes; i++)
        out.put((char)((value >> (8 * i)) & 0xFF));
}

bool Image::saveBMP(const string& filename) {
    ofstream out(filename, ios::binary);
    if (!out)
        return false;

    int rowSize = (width * 3 + 3) / 4 * 4;  // each row has to be a multiple of 4 bytes
    int dataSize = rowSize * height;

    // file header (14 bytes)
    out << "BM";
    writeBytes(out, 54 + dataSize, 4);  // whole file size
    writeBytes(out, 0, 4);
    writeBytes(out, 54, 4);  // where the pixels start

    // info header (40 bytes)
    writeBytes(out, 40, 4);
    writeBytes(out, width, 4);
    writeBytes(out, height, 4);
    writeBytes(out, 1, 2);   // planes
    writeBytes(out, 24, 2);  // bits per pixel
    writeBytes(out, 0, 4);   // no compression
    writeBytes(out, dataSize, 4);
    writeBytes(out, 2835, 4);  // 72 dpi
    writeBytes(out, 2835, 4);
    writeBytes(out, 0, 4);
    writeBytes(out, 0, 4);

    // bmp goes bottom row first and colors are in BGR order
    vector<char> row(rowSize, 0);
    for (int y = height - 1; y >= 0; y--) {
        for (int x = 0; x < width; x++) {
            Color p = pixels[y * width + x];
            row[x * 3] = p.b;
            row[x * 3 + 1] = p.g;
            row[x * 3 + 2] = p.r;
        }
        out.write(row.data(), rowSize);
    }
    return true;
}

bool exportRoute(const string& filename, const vector<City>& cities, const vector<int>& route, int imageWidth) {
    if (route.empty())
        return false;

    // the usa file is (latitude, longitude west) so latitude goes up and down,
    // and longitude is negative so west ends up on the left.
    // 0.79 is about cos(38 degrees), without it the map looks too wide
    int n = route.size();
    vector<double> px(n), py(n);
    for (int i = 0; i < n; i++) {
        const City& c = cities[route[i]];
        px[i] = -c.y * 0.79;
        py[i] = c.x;
    }

    double minX = *min_element(px.begin(), px.end());
    double maxX = *max_element(px.begin(), px.end());
    double minY = *min_element(py.begin(), py.end());
    double maxY = *max_element(py.begin(), py.end());
    double spanX = max(maxX - minX, 0.000001);
    double spanY = max(maxY - minY, 0.000001);

    // fit it in the image but keep the shape, pick the height from the data
    int margin = 20;
    int drawW = imageWidth - 2 * margin;
    int drawH = (int)(drawW * spanY / spanX);
    drawH = min(max(drawH, 100), 8000);
    double scale = min(drawW / spanX, drawH / spanY);
    double offsetX = margin + (drawW - spanX * scale) / 2;
    double offsetY = margin + (drawH - spanY * scale) / 2;

    Image img(imageWidth, drawH + 2 * margin);

    vector<int> sx(n), sy(n);
    for (int i = 0; i < n; i++) {
        sx[i] = (int)round(offsetX + (px[i] - minX) * scale);
        sy[i] = img.height - 1 - (int)round(offsetY + (py[i] - minY) * scale);  // flip so north is up
    }

    Color blue = {30, 90, 200};
    Color red = {220, 30, 30};
    for (int i = 0; i + 1 < n; i++)
        img.drawLine(sx[i], sy[i], sx[i + 1], sy[i + 1], blue);
    img.drawLine(sx[n - 1], sy[n - 1], sx[0], sy[0], blue);  // back to the start

    img.drawDot(sx[0], sy[0], max(3, imageWidth / 300), red);  // mark the starting city

    return img.saveBMP(filename);
}
