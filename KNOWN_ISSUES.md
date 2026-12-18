# Known Issues & Honest Limitations

1. **No Pre-Built APK in `release/`:** Android SDK, NDK, CMake, and Gradle are not installed in the build sandbox, so `app-debug.apk` / `app-release.apk` could not be compiled locally. Run `.github/workflows/build_android_apk.yml` on GitHub to generate both APKs.
2. **Procedural 2D Cartoon Artwork:** All sprite sheets, backgrounds, and icons are clean procedural 2D vector-style PNGs created with Pillow (zero copyrighted or unrelated placeholder assets). For commercial launch, hand-painted artist illustrations can drop directly into the same atlas paths without code changes.
3. **Synthesized Original Audio:** BGM loops and 12 SFX are synthesized with NumPy + FFmpeg (44.1kHz OGG/WAV) to guarantee offline originality; studio recordings can replace them 1-for-1 in `android_assets/audio/`.
4. **SDL2 Renderer Visuals:** `src/main.cpp` renders core gameplay, HUD, Fixed Touch Controls, and Devanagari text; full sprite-sheet animation blitting for all 25 level props can be expanded cleanly on top of the verified `GameWorld` engine once the first Android APK runs on device.
