# 02 — Dependency Report

- **Locally Verified & Bundled:** `NotoSansDevanagari-Regular.ttf` and `NotoSansDevanagari-Bold.ttf` copied into `android_assets/assets/fonts/`.
- **Pinned for GitHub Actions Android NDK Build (Not Installed Locally):**
  - `SDL2` `release-2.30.10`
  - `SDL2_image` `release-2.8.4` (vendored `libpng` + `zlib`)
  - `SDL2_mixer` `release-2.8.0` (vendored OGG/Vorbis)
  - `SDL2_ttf` `release-2.22.0` (`SDL2TTF_VENDORED=ON`, `SDL2TTF_HARFBUZZ=ON`, `SDL2TTF_FREETYPE=ON`)
  - `nlohmann/json` `v3.11.3`
  - Android NDK `26.3.11579264`, AGP `8.5.2`, Gradle `8.7`, CMake `3.22.1`, Android SDK Platform `34`.
- **Verification Status:** `Created - Not Verified` (requires CI execution to confirm linking).
