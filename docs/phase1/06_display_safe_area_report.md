# 06 — Display & Safe Area Report

- **Pure C++17 Layout Math (`DisplayLayout`):** **VERIFIED LOCALLY** via `g++ 12.2.0 -std=c++17` (`tests/test_display_layout.cpp` — 3/3 assertions passed):
  - `16:9` (`1920×1080`) → Logical `1280×720`, uniform scale `1.5`, safe width `1232`.
  - `20:9` (`2400×1080`, cutout L=96 R=36) → Logical `1600×720`, uniform scale `1.5`, safe X `64`, safe width `1512`.
  - `19.5:9` (`2340×1080`, cutout L=84) → Logical `1560×720`, safe X `56`.
- **Android JNI `DisplayCutout` Bridge (`VeerActivity.java`):** `Created - Not Verified` on real hardware.
- **Real 16:9 & 20:9 Visual Verification:** **BLOCKED / Evidence Not Available** until real-device APK run.
