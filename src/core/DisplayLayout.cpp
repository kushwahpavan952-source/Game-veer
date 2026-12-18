#include "core/DisplayLayout.hpp"

#include <algorithm>

namespace veer {

ViewportMetrics DisplayLayout::compute(int physicalWidth, int physicalHeight, const SafeInsetsPx& insetsPx) {
    ViewportMetrics m{};
    m.physicalWidth = std::max(1, physicalWidth);
    m.physicalHeight = std::max(1, physicalHeight);

    m.logicalHeight = kLogicalHeight;
    m.scale = static_cast<float>(m.physicalHeight) / kLogicalHeight;
    m.aspectRatio = static_cast<float>(m.physicalWidth) / static_cast<float>(m.physicalHeight);
    m.logicalWidth = static_cast<float>(m.physicalWidth) / m.scale;

    const float insetLeft = std::max(kMinSafeMarginLogical, static_cast<float>(std::max(0, insetsPx.left)) / m.scale);
    const float insetRight = std::max(kMinSafeMarginLogical, static_cast<float>(std::max(0, insetsPx.right)) / m.scale);
    const float insetTop = std::max(16.0f, static_cast<float>(std::max(0, insetsPx.top)) / m.scale);
    const float insetBottom = std::max(16.0f, static_cast<float>(std::max(0, insetsPx.bottom)) / m.scale);

    m.safeArea = {insetLeft, insetTop,
                  std::max(1.0f, m.logicalWidth - insetLeft - insetRight),
                  std::max(1.0f, m.logicalHeight - insetTop - insetBottom)};

    // Fixed Left / Right + Jump + Interact buttons anchored inside Safe Area
    const float safeRight = m.safeArea.x + m.safeArea.w;
    m.controls.btnLeft = {m.safeArea.x + 20.0f, 580.0f, 112.0f, 112.0f};
    m.controls.btnRight = {m.safeArea.x + 152.0f, 580.0f, 112.0f, 112.0f};
    m.controls.btnJump = {safeRight - 144.0f, 568.0f, 124.0f, 124.0f};
    m.controls.btnInteract = {safeRight - 272.0f, 588.0f, 104.0f, 104.0f};
    m.controls.btnHint = {safeRight - 168.0f, m.safeArea.y + 4.0f, 72.0f, 56.0f};
    m.controls.btnPause = {safeRight - 84.0f, m.safeArea.y + 4.0f, 72.0f, 56.0f};

    return m;
}

} // namespace veer
