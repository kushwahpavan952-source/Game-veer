# 01 — Environment Audit Report (Step 0)

| Component | Actual Verified Result | Status |
| :--- | :--- | :--- |
| **OS** | Debian GNU/Linux 12 (bookworm), Kernel `Linux 6.12.105+ x86_64` | Verified |
| **CPU** | 2 Cores | Verified |
| **RAM** | 7.8 GiB Total / ~6.2 GiB Available | Verified |
| **Disk Space** | 19 GB Total / 6.4 GB Available | Verified |
| **GCC / G++** | `12.2.0` (C++17 supported & verified) | Verified |
| **Make** | GNU Make 4.3 | Verified |
| **CMake** | `NOT FOUND` | Missing (Blocked locally) |
| **Java / JDK** | `openjdk 17.0.21.1` (JRE only; `javac: NOT FOUND`) | Incomplete (No JDK) |
| **Gradle** | `NOT FOUND` | Missing (Blocked locally) |
| **Android SDK / NDK / Build Tools / Platform SDK** | `NOT FOUND` (`ANDROID_HOME`, `ANDROID_SDK_ROOT`, `ANDROID_NDK_HOME` unset) | Missing (Blocked locally) |
| **ADB / Connected Android Device** | `NOT FOUND` / No Device | Missing (Blocked locally) |
| **SDL2 / image / mixer / ttf / HarfBuzz / FreeType Dev Headers** | Not installed in `/usr/include` | Missing (Blocked locally) |
| **Noto Sans Devanagari Fonts** | `NotoSansDevanagari-Regular.ttf` & `Bold.ttf` present | **Verified** |
| **Python / Git / FFmpeg** | Python 3.11.2, Git 2.39.5, FFmpeg 5.1.9 | Verified |
