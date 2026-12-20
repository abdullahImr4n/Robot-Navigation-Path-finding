#pragma once
#include "structures.h"
#include <SFML/Graphics.hpp>

// Shared by drawing and mouse hit tests.
namespace Layout {
constexpr int WIDTH = 1320, HEIGHT = 840;
constexpr float OX = 396, OY = 245, HALF_W = 21, HALF_H = 10;
constexpr float SIDE = 956;
enum ViewMode { Isometric, TopDown };
constexpr float FLAT_X = 120, FLAT_Y = 198, FLAT_CELL = 30;
struct Rect {
    float x, y, w, h;
    bool contains(sf::Vector2i p) const {
        return p.x >= x && p.x < x + w && p.y >= y && p.y < y + h;
    }
};
constexpr Rect tools[] = {
    {972, 170, 151, 42}, {1133, 170, 147, 42},
    {972, 220, 151, 42}, {1133, 220, 147, 42}
};
constexpr Rect run{972, 284, 308, 47};
constexpr Rect reset{972, 339, 308, 38};
constexpr Rect prev{972, 426, 45, 36};
constexpr Rect next{1235, 426, 45, 36};
constexpr Rect search{972, 470, 308, 36};
constexpr Rect views[] = {{686, 123, 109, 38}, {802, 123, 116, 38}};
constexpr Rect saveMap{370, 763, 128, 42};
constexpr Rect loadMap{508, 763, 128, 42};
constexpr Rect exportRoute{646, 763, 152, 42};
inline sf::Vector2f project(float col, float row) {
    return {OX + (col - row) * HALF_W, OY + (col + row) * HALF_H};
}
inline sf::Vector2f point(float col, float row, ViewMode mode) {
    if (mode == TopDown) return {FLAT_X + col*FLAT_CELL, FLAT_Y + row*FLAT_CELL};
    return project(col,row);
}
inline sf::Vector2f center(int cell, ViewMode mode) {
    return point(float(cell % COLS) + .5f, float(cell / COLS) + .5f, mode);
}
inline int cellAt(sf::Vector2i p, ViewMode mode) {
    if (mode == TopDown) {
        float c=(p.x-FLAT_X)/FLAT_CELL, r=(p.y-FLAT_Y)/FLAT_CELL;
        if (c<0 || r<0 || c>=COLS || r>=ROWS) return -1;
        return int(r)*COLS+int(c);
    }
    float a = (p.x - OX) / HALF_W, b = (p.y - OY) / HALF_H;
    float c = (a + b) * .5f, r = (b - a) * .5f;
    if (c < 0 || r < 0 || c >= COLS || r >= ROWS) return -1;
    return int(r) * COLS + int(c);
}
}
