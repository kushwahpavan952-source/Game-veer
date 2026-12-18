# Test Report

## Executed & Passed Tests (Local Linux C++17)
```text
[PASS] test_display_layout (16:9, 20:9, Safe Insets & Fixed Touch Controls)
[PASS] test_localization (Hindi default, 5 Devanagari strings, English toggle)
[PASS] test_all_25_levels (All 5 Worlds x 5 Levels = 25/25 Custom JSON maps validated)
[PASS] test_gameplay_simulation (River 0-Heart, Dadi 5-Coin, Puzzles 1&2, Sentinel Calm->Pacify, Temple Exit, Save Recovery)
```

## Pending Tests (Require GitHub Actions APK + Real Android Phone)
- Android NDK cross-compilation & linking of `SDL2`, `SDL2_image`, `SDL2_mixer`, `SDL2_ttf` (`HarfBuzz=ON`).
- Visual verification of the 4 Hindi words (`रहस्यमयी`, `सूर्य-स्तंभ`, `प्रांगण`, `सूर्यपुर`) and test sentence on Android.
- 16:9 and 20:9 physical phone DisplayCutout Safe Area & multi-touch button feel.
- 60 FPS & 30-minute thermal/memory stability test on real Android hardware.
