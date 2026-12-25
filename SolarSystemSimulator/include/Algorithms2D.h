#pragma once

#include <vector>

struct Point2i {
    int x;
    int y;
};

class Algorithms2D {
public:
    static void drawLine(int x0, int y0, int x1, int y1);
    static void drawCircle(int centerX, int centerY, int radius);
    static void fillPolygon(const std::vector<Point2i>& vertices);
};
