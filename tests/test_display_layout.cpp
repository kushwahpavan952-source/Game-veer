#include "core/DisplayLayout.hpp"
#include <cassert>
#include <cmath>
#include <iostream>

static bool eq(float a, float b) { return std::fabs(a - b) < 0.05f; }

int main() {
    auto m16 = veer::DisplayLayout::compute(1920, 1080, {0, 0, 0, 0});
    assert(eq(m16.logicalWidth, 1280.0f) && eq(m16.logicalHeight, 720.0f));
    assert(m16.controls.btnLeft.x >= m16.safeArea.x);
    assert(m16.controls.btnJump.x + m16.controls.btnJump.w <= m16.safeArea.x + m16.safeArea.w);

    auto m20 = veer::DisplayLayout::compute(2400, 1080, {96, 0, 36, 0});
    assert(eq(m20.logicalWidth, 1600.0f) && eq(m20.logicalHeight, 720.0f));
    assert(eq(m20.safeArea.x, 64.0f));
    assert(m20.controls.btnLeft.x >= m20.safeArea.x);
    std::cout << "[PASS] test_display_layout (16:9, 20:9, Safe Insets & Fixed Touch Controls)\n";
    return 0;
}
