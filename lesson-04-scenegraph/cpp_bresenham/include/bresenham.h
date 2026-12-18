#pragma once

#include <utility>
#include <vector>

// Returns every integer pixel coordinate on the line from (x0, y0) to
// (x1, y1), INCLUSIVE of both endpoints, ordered starting at (x0, y0) and
// ending at (x1, y1).
//
// Must work for:
//   - any direction (x1 < x0, y1 < y0, any combination)
//   - any slope (shallow or steep, i.e. all 8 octants)
//   - the degenerate case x0==x1 && y0==y1 (a single point)
//
// Implement this in src/bresenham.cpp. Do not use floating point.
std::vector<std::pair<int, int>> bresenhamLine(int x0, int y0, int x1, int y1);
