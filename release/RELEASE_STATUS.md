# Release Directory Status
No `.apk` file is bundled in this ZIP because Android SDK/NDK/Gradle are unavailable in this sandbox environment.
Run `.github/workflows/build_android_apk.yml` on GitHub Actions to produce `app-debug.apk` and `app-release.apk` (`arm64-v8a` & `armeabi-v7a`).
