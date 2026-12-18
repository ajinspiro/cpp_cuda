#include "bresenham.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

using Points = std::vector<std::pair<int, int>>;

// ---------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------

static void printPoints(const Points& pts)
{
    std::cout << "[ ";
    for (const auto& p : pts) {
        std::cout << "(" << p.first << "," << p.second << ") ";
    }
    std::cout << "]\n";
}

// Compares actual vs expected and prints a readable diff on failure.
static bool expectEqual(const Points& actual, const Points& expected, const char* caseName)
{
    if (actual == expected) {
        std::cout << "[PASS] " << caseName << " (" << actual.size() << " points)\n";
        return true;
    }

    std::cout << "[FAIL] " << caseName << "\n";
    std::cout << "  expected: ";
    printPoints(expected);
    std::cout << "  actual:   ";
    printPoints(actual);
    return false;
}

static Points reversed(Points pts)
{
    std::reverse(pts.begin(), pts.end());
    return pts;
}

// ---------------------------------------------------------------------
// Test cases
//
// All expected point sequences below were hand-derived by tracing the
// standard integer Bresenham algorithm (Wikipedia's dx/dy/sx/sy/err
// formulation), NOT generated from any implementation. They are ground
// truth to code against.
// ---------------------------------------------------------------------

static bool test_single_point()
{
    Points expected = { {3, 3} };
    return expectEqual(bresenhamLine(3, 3, 3, 3), expected, "single_point");
}

static bool test_horizontal_line()
{
    Points expected = { {0,0}, {1,0}, {2,0}, {3,0}, {4,0}, {5,0} };
    return expectEqual(bresenhamLine(0, 0, 5, 0), expected, "horizontal_line");
}

static bool test_horizontal_line_reverse()
{
    Points expected = { {5,0}, {4,0}, {3,0}, {2,0}, {1,0}, {0,0} };
    return expectEqual(bresenhamLine(5, 0, 0, 0), expected, "horizontal_line_reverse");
}

static bool test_vertical_line()
{
    Points expected = { {0,0}, {0,1}, {0,2}, {0,3}, {0,4}, {0,5} };
    return expectEqual(bresenhamLine(0, 0, 0, 5), expected, "vertical_line");
}

static bool test_diagonal_45()
{
    Points expected = { {0,0}, {1,1}, {2,2}, {3,3}, {4,4}, {5,5} };
    return expectEqual(bresenhamLine(0, 0, 5, 5), expected, "diagonal_45");
}

// Shallow slope, first octant: dx > dy, both positive.
static bool test_shallow_octant_pos()
{
    Points expected = {
        {0,0}, {1,0}, {2,1}, {3,1}, {4,2}, {5,2}, {6,2}, {7,3}, {8,3}
    };
    return expectEqual(bresenhamLine(0, 0, 8, 3), expected, "shallow_octant_pos");
}

// Steep slope: dy > dx, both positive. Mirror of the shallow case above
// across the y=x diagonal.
static bool test_steep_octant_pos()
{
    Points expected = {
        {0,0}, {0,1}, {1,2}, {1,3}, {2,4}, {2,5}, {2,6}, {3,7}, {3,8}
    };
    return expectEqual(bresenhamLine(0, 0, 3, 8), expected, "steep_octant_pos");
}

// Shallow slope, negative y direction: dx > 0, dy < 0.
static bool test_shallow_octant_neg_y()
{
    Points expected = {
        {0,0}, {1,0}, {2,-1}, {3,-1}, {4,-2}, {5,-2}, {6,-2}, {7,-3}, {8,-3}
    };
    return expectEqual(bresenhamLine(0, 0, 8, -3), expected, "shallow_octant_neg_y");
}

// Steep slope, both x and y decreasing.
static bool test_steep_octant_neg_both()
{
    Points expected = {
        {0,0}, {0,-1}, {-1,-2}, {-1,-3}, {-2,-4}, {-2,-5}, {-2,-6}, {-3,-7}, {-3,-8}
    };
    return expectEqual(bresenhamLine(0, 0, -3, -8), expected, "steep_octant_neg_both");
}

// Both endpoints must appear, and be the first/last elements, for an
// assortment of lines spanning several octants.
static bool test_endpoints_inclusive()
{
    struct Case { int x0, y0, x1, y1; };
    std::vector<Case> cases = {
        {0,0,8,3}, {0,0,3,8}, {-4,2,6,-5}, {7,7,7,7}, {-2,-2,-2,5}
    };

    bool allOk = true;
    for (const auto& c : cases) {
        Points pts = bresenhamLine(c.x0, c.y0, c.x1, c.y1);
        bool ok = !pts.empty()
                  && pts.front() == std::make_pair(c.x0, c.y0)
                  && pts.back() == std::make_pair(c.x1, c.y1);
        if (!ok) {
            std::cout << "[FAIL] endpoints_inclusive for (" << c.x0 << "," << c.y0
                       << ") -> (" << c.x1 << "," << c.y1 << ")\n  got: ";
            printPoints(pts);
            allOk = false;
        }
    }
    if (allOk) {
        std::cout << "[PASS] endpoints_inclusive\n";
    }
    return allOk;
}

// NOTE on reverse symmetry: you might expect draw(A,B) reversed to equal
// draw(B,A). It does NOT, for the standard algorithm -- the error term's
// tie-breaking (what happens when e2 lands exactly on a boundary) is
// direction-dependent, so a handful of pixels near shallow slopes can
// differ by one row depending on which endpoint you start from. This is
// a known, accepted property of Bresenham, not a bug -- don't chase it.
// What DOES always hold, regardless of tie-breaking, is checked below.

// Between any two consecutive points, x and y can each change by at most
// 1, and they can't both stay the same (no repeated points, no gaps).
// This is the invariant that actually catches "skipped a pixel on a
// steep line" or "stepped the wrong axis" bugs.
static bool test_step_and_monotonic()
{
    struct Case { int x0, y0, x1, y1; };
    std::vector<Case> cases = {
        {0,0,8,3}, {0,0,3,8}, {0,0,8,-3}, {0,0,-3,-8},
        {0,0,-8,3}, {0,0,-3,8}, {2,7,9,3}, {-5,-5,5,5}, {4,4,4,4}
    };

    auto sign = [](int v) { return (v > 0) - (v < 0); };

    bool allOk = true;
    for (const auto& c : cases) {
        Points pts = bresenhamLine(c.x0, c.y0, c.x1, c.y1);
        int expectedXSign = sign(c.x1 - c.x0);
        int expectedYSign = sign(c.y1 - c.y0);
        bool caseOk = !pts.empty();

        for (size_t i = 0; i + 1 < pts.size() && caseOk; ++i) {
            int dx = pts[i + 1].first - pts[i].first;
            int dy = pts[i + 1].second - pts[i].second;

            if (std::abs(dx) > 1 || std::abs(dy) > 1 || (dx == 0 && dy == 0)) {
                std::cout << "[FAIL] step_and_monotonic: bad step between ("
                           << pts[i].first << "," << pts[i].second << ") and ("
                           << pts[i+1].first << "," << pts[i+1].second << ") in line ("
                           << c.x0 << "," << c.y0 << ")->(" << c.x1 << "," << c.y1 << ")\n";
                caseOk = false;
            }
            // Each axis must move only in the direction implied by the
            // endpoints (or not at all), never backwards.
            if ((expectedXSign == 1 && dx < 0) || (expectedXSign == -1 && dx > 0) ||
                (expectedYSign == 1 && dy < 0) || (expectedYSign == -1 && dy > 0)) {
                std::cout << "[FAIL] step_and_monotonic: backwards step in line ("
                           << c.x0 << "," << c.y0 << ")->(" << c.x1 << "," << c.y1 << ")\n";
                caseOk = false;
            }
        }
        allOk = allOk && caseOk;
    }
    if (allOk) {
        std::cout << "[PASS] step_and_monotonic\n";
    }
    return allOk;
}

// ---------------------------------------------------------------------
// Test registry / main
// ---------------------------------------------------------------------

int main(int argc, char** argv)
{
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <test_case_name>\n";
        return 1;
    }

    std::string name = argv[1];
    bool ok = false;

    if (name == "single_point")               ok = test_single_point();
    else if (name == "horizontal_line")        ok = test_horizontal_line();
    else if (name == "horizontal_line_reverse")ok = test_horizontal_line_reverse();
    else if (name == "vertical_line")          ok = test_vertical_line();
    else if (name == "diagonal_45")            ok = test_diagonal_45();
    else if (name == "shallow_octant_pos")     ok = test_shallow_octant_pos();
    else if (name == "steep_octant_pos")       ok = test_steep_octant_pos();
    else if (name == "shallow_octant_neg_y")   ok = test_shallow_octant_neg_y();
    else if (name == "steep_octant_neg_both")  ok = test_steep_octant_neg_both();
    else if (name == "endpoints_inclusive")    ok = test_endpoints_inclusive();
    else if (name == "step_and_monotonic")     ok = test_step_and_monotonic();
    else {
        std::cerr << "Unknown test case: " << name << "\n";
        return 1;
    }

    return ok ? 0 : 1;
}
