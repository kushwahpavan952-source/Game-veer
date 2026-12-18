# 05 — HarfBuzz & Devanagari Proof Report

- **Implementation Status:** `Created - Not Verified` (`src/core/DevanagariTest.cpp` + `CMakeLists.txt`).
- **Configured API & Options:** `SDL2TTF_HARFBUZZ=ON`, `SDL2TTF_FREETYPE=ON`, `SDL2TTF_VENDORED=ON` (SDL2_ttf `2.22.0`), runtime call `TTF_SetFontScriptName(hindiFont_, "Deva")`.
- **Mandatory Hindi Test Words Configured:** `रहस्यमयी`, `सूर्य-स्तंभ`, `प्रांगण`, `सूर्यपुर` + test sentence `"वीर सूर्यपुर गाँव की रक्षा के लिए एक रहस्यमयी यात्रा पर निकलता है।"`.
- **Runtime Device Verification:** **BLOCKED / Evidence Not Available** (requires Android APK build on GitHub Actions + real Android device visual inspection).
- **No Unapproved Fallback Used:** Pillow/PNG pre-shaped text atlas was NOT substituted.
