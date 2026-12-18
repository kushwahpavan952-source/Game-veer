# Android Build Instructions — VEER: GUARDIAN OF INDIA

## Option A: GitHub Actions (Recommended for Mobile / No-PC Workflow)
1. Extract `VEER_GUARDIAN_OF_INDIA_COMPLETE.zip` and push the contents of `VEER_GUARDIAN_OF_INDIA/` to your GitHub repository `main` branch.
2. Open the **Actions** tab → `VEER — Complete C++17 Tests & Android APK Build`.
3. Wait for `cpp17-unit-and-integration-tests` and `android-apk-build` to finish (~3–4 minutes).
4. Download the **`veer-android-apks`** artifact (`app-debug.apk` and `app-release.apk`) and install on your Android device.

## Option B: Local PC (Android Studio / NDK)
1. Install JDK 17, Android SDK 34, Android NDK `26.3.11579264`, CMake `3.22.1`, and Gradle `8.7`.
2. Clone the pinned SDL2 libraries into `third_party/` (exact commands in `.github/workflows/build_android_apk.yml`).
3. Run: `cd android && gradle assembleDebug assembleRelease`.
