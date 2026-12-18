# Pinned Dependencies

| Dependency | Pinned Version | Purpose | Verification Status |
| :--- | :--- | :--- | :--- |
| C++17 Compiler | GCC 12.2 / Android NDK Clang 17 (`26.3.11579264`) | Core engine & tests | **VERIFIED** (GCC 12.2 locally) |
| SDL2 | `release-2.30.10` | Window, Renderer, Touch, Android `SDLActivity` | **IMPLEMENTED_NOT_VERIFIED** (CI pinned) |
| SDL2_image | `release-2.8.4` | PNG Sprite Atlases & Backgrounds | **IMPLEMENTED_NOT_VERIFIED** (CI pinned) |
| SDL2_mixer | `release-2.8.0` | OGG Vorbis BGM + WAV SFX | **IMPLEMENTED_NOT_VERIFIED** (CI pinned) |
| SDL2_ttf | `release-2.22.0` (`SDL2TTF_HARFBUZZ=ON`) | Devanagari shaping (`"Deva"`) + FreeType | **IMPLEMENTED_NOT_VERIFIED** (CI pinned) |
| Noto Sans Devanagari | Regular & Bold TTF | Hindi & English rendering | **VERIFIED & BUNDLED** |
| Android Gradle Plugin / Gradle | `8.5.2` / `8.7` | Android APK packaging (`arm64-v8a`, `armeabi-v7a`) | **BLOCKED LOCALLY** (CI configured) |
