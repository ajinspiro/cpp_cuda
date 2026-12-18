add_executable(bresenham_tests test_bresenham.cpp)
target_link_libraries(bresenham_tests PRIVATE bresenham)

# Each of these is registered as its own CTest case, so `ctest` shows you
# which specific scenario passes/fails instead of one big pass/fail blob.
set(TEST_CASES
    single_point
    horizontal_line
    horizontal_line_reverse
    vertical_line
    diagonal_45
    shallow_octant_pos
    steep_octant_pos
    shallow_octant_neg_y
    steep_octant_neg_both
    endpoints_inclusive
    step_and_monotonic
)

foreach(case ${TEST_CASES})
    add_test(NAME ${case} COMMAND bresenham_tests ${case})
endforeach()
