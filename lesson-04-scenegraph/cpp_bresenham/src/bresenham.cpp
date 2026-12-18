#include "bresenham.h"

std::vector<std::pair<int, int>> bresenhamLine(int x0, int y0, int x1, int y1)
{
    // TODO: implement Bresenham's line algorithm here.
    //
    // Suggested approach:
    //   1. dx = x1 - x0, dy = y1 - y0
    //   2. sx = sign(dx) (i.e. +1 or -1), sy = sign(dy)
    //   3. work with absolute values of dx, dy from here on
    //   4. pick the dominant axis and walk it one step at a time,
    //      accumulating an error term that tells you when to step
    //      the minor axis too
    //   5. don't forget to push the starting point before the loop,
    //      and make sure the final point (x1, y1) is included
    //
    // Every test currently fails because this returns an empty vector.
    // Build the project and run `ctest` to see them fail, then make
    // them pass one at a time.

    return {};
}
