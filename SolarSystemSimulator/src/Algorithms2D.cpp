#include "Algorithms2D.h"

#include <GL/glew.h>
#include <algorithm>
#include <cmath>

void Algorithms2D::drawLine(int x0, int y0, int x1, int y1) {
    // The accumulated integer error selects the closest raster pixel at each step.
    int dx = std::abs(x1 - x0);
    int sx = x0 < x1 ? 1 : -1;
    int dy = -std::abs(y1 - y0);
    int sy = y0 < y1 ? 1 : -1;
    int error = dx + dy;
    glBegin(GL_POINTS);
    while (true) {
        glVertex2i(x0, y0);
        if (x0 == x1 && y0 == y1) break;
        const int doubledError = 2 * error;
        if (doubledError >= dy) {
            error += dy;
            x0 += sx;
        }
        if (doubledError <= dx) {
            error += dx;
            y0 += sy;
        }
    }
    glEnd();
}

void Algorithms2D::drawCircle(int centerX, int centerY, int radius) {
    if (radius < 0) return;
    int x = radius;
    int y = 0;
    int decision = 1 - radius;
    // Eight-way symmetry reduces each midpoint step to one decision and eight plots.
    glBegin(GL_POINTS);
    while (x >= y) {
        glVertex2i(centerX + x, centerY + y);
        glVertex2i(centerX + y, centerY + x);
        glVertex2i(centerX - y, centerY + x);
        glVertex2i(centerX - x, centerY + y);
        glVertex2i(centerX - x, centerY - y);
        glVertex2i(centerX - y, centerY - x);
        glVertex2i(centerX + y, centerY - x);
        glVertex2i(centerX + x, centerY - y);
        ++y;
        if (decision <= 0) {
            decision += 2 * y + 1;
        } else {
            --x;
            decision += 2 * (y - x) + 1;
        }
    }
    glEnd();
}

void Algorithms2D::fillPolygon(const std::vector<Point2i>& vertices) {
    if (vertices.size() < 3) return;
    int minimumY = vertices.front().y;
    int maximumY = vertices.front().y;
    for (const Point2i& point : vertices) {
        minimumY = std::min(minimumY, point.y);
        maximumY = std::max(maximumY, point.y);
    }

    // Sorted edge crossings are paired into interior spans on each scan line.
    std::vector<float> intersections;
    glBegin(GL_POINTS);
    for (int y = minimumY; y <= maximumY; ++y) {
        intersections.clear();
        for (std::size_t i = 0, j = vertices.size() - 1; i < vertices.size(); j = i++) {
            const Point2i& a = vertices[j];
            const Point2i& b = vertices[i];
            if ((a.y <= y && b.y > y) || (b.y <= y && a.y > y)) {
                const float x = static_cast<float>(a.x) +
                    static_cast<float>(y - a.y) * static_cast<float>(b.x - a.x) /
                    static_cast<float>(b.y - a.y);
                intersections.push_back(x);
            }
        }
        std::sort(intersections.begin(), intersections.end());
        for (std::size_t i = 0; i + 1 < intersections.size(); i += 2) {
            const int left = static_cast<int>(std::ceil(intersections[i]));
            const int right = static_cast<int>(std::floor(intersections[i + 1]));
            for (int x = left; x <= right; ++x) glVertex2i(x, y);
        }
    }
    glEnd();
}
