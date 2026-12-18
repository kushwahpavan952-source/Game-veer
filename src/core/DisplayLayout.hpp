#pragma once

namespace veer {

struct SafeInsetsPx {
    int left = 0;
    int top = 0;
    int right = 0;
    int bottom = 0;
};

struct LogicalRect {
    float x = 0.0f;
    float y = 0.0f;
    float w = 0.0f;
    float h = 0.0f;
};

struct TouchControlLayout {
    LogicalRect btnLeft{};
    LogicalRect btnRight{};
    LogicalRect btnJump{};
    LogicalRect btnInteract{};
    LogicalRect btnPause{};
    LogicalRect btnHint{};
};

struct ViewportMetrics {
    int physicalWidth = 1280;
    int physicalHeight = 720;
    float logicalWidth = 1280.0f;
    float logicalHeight = 720.0f;
    float scale = 1.0f;
    LogicalRect safeArea{};
    TouchControlLayout controls{};
    float aspectRatio = 16.0f / 9.0f;
};

class DisplayLayout {
public:
    static constexpr float kLogicalHeight = 720.0f;
    static constexpr float kBaseLogicalWidth = 1280.0f;
    static constexpr float kMinSafeMarginLogical = 24.0f;

    static ViewportMetrics compute(int physicalWidth, int physicalHeight, const SafeInsetsPx& insetsPx);
};

} // namespace veer
