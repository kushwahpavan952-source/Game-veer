# VEER: GUARDIAN OF INDIA — Project Folder Structure (v1.1)

**डॉक्यूमेंट वर्ज़न:** Pre-Production v1.1 (Architecture v1.1 और Custom JSON Pipeline के साथ 100% संरेखित)  
**नोट:** यह केवल प्रस्तावित फोल्डर संरचना है। अभी कोई फोल्डर, कोड फाइल या बिल्ड नहीं बनाया गया है।

---

## प्रस्तावित रिपॉज़िटरी संरचना (Repository Tree)

```text
veer-guardian-of-india/
├── docs/                                # प्री-प्रोडक्शन और QA दस्तावेज़
│   ├── gdd/
│   │   └── GDD_v1.0_FREEZE.md
│   ├── levels/
│   │   ├── 01_Level1_Game_Design_Document_v1.1.md
│   │   └── 02_Level1_Map_v1.1.md
│   ├── assets/
│   │   └── 03_Asset_Production_Checklist_v1.1.md
│   ├── architecture/
│   │   ├── 04_Technical_Architecture_Document_v1.1.md
│   │   └── 05_Project_Folder_Structure_v1.1.md
│   └── qa/
│       ├── 06_Testing_Checklist_v1.1.md
│       ├── 07_Production_Milestone_Plan_v1.1.md
│       └── 08_Consistency_Report_and_Change_Log_v1.1.md
│
├── src/                                 # शुद्ध C++17 गेम सोर्स कोड
│   ├── main.cpp                         # SDL_main एंट्री पॉइंट
│   ├── core/
│   │   ├── Engine.hpp / .cpp            # Fixed 60Hz लूप + Android Lifecycle
│   │   ├── GameStateManager.hpp / .cpp  # स्टेट मशीन
│   │   ├── InputManager.hpp / .cpp      # Fixed Multi-Touch + Keyboard
│   │   ├── ResourceManager.hpp / .cpp   # SDL_RWFromFile + RAII कैश
│   │   ├── AudioManager.hpp / .cpp      # SDL2_mixer (2 BGM + 12 SFX)
│   │   ├── LocalizationManager.hpp/.cpp # Hindi/English Toggle + HarfBuzz TTF
│   │   └── SaveSystem.hpp / .cpp        # Custom JSON Save + CRC32 + Atomic Backup
│   ├── world/
│   │   ├── CustomMapLoader.hpp / .cpp   # Custom JSON (schema_version 1.0) पार्सर
│   │   ├── Tilemap.hpp / .cpp           # Viewport Culling रेंडरर
│   │   ├── Camera.hpp / .cpp            # 1280x720 Height-Locked (16:9 & 20:9)
│   │   └── Collision.hpp / .cpp         # AABB, One-Way, Ladders, River Safe Reset
│   ├── entities/
│   │   ├── Entity.hpp
│   │   ├── Player.hpp / .cpp            # 13 Animation States + Climb + Push/Pull
│   │   ├── NPC.hpp / .cpp               # मुखिया बाबा, दादी अम्मा
│   │   ├── StoneSentinel.hpp / .cpp     # Patrol, Energy Wave, Calm Pause, Pacified
│   │   └── Collectible.hpp / .cpp       # 50 Coins, 3 Shards, 2 Relics, 2 Lore
│   ├── gameplay/
│   │   ├── PuzzleSystem.hpp / .cpp      # Waterwheel, Sun Pillars, 2 Peace Switches
│   │   ├── DialogueSystem.hpp / .cpp    # 2-Line मोबाइल संवाद प्लेयर
│   │   └── QuestManager.hpp / .cpp      # Main Quest + Dadi Amma Side Quest
│   └── ui/
│       ├── HUD.hpp / .cpp               # Hearts, Coins/50, 3 Shards, Hint, Pause
│       ├── TouchOverlay.hpp / .cpp      # Fixed Left/Right + Jump + Interact (Safe Area)
│       └── MenuScreens.hpp / .cpp       # MainMenu, Pause, LevelComplete, Language Toggle
│
├── assets/                              # APK में पैक होने वाले एसेट्स
│   ├── sprites/
│   │   ├── hero/                        # veer_atlas.png + veer_atlas.json (13 States)
│   │   ├── npcs/                        # npcs_w1_atlas.png + json (Baba, Dadi, Sentinel)
│   │   ├── world1_village/              # village_ground_atlas, props, river, bridge
│   │   ├── puzzles/                     # puzzles_w1_atlas (Crates, Pillars, Peace Switches, Gate)
│   │   └── vfx/                         # particles_atlas (Dust, Spark, Splash, Energy Wave)
│   ├── backgrounds/
│   │   └── world1_village/              # 4 Parallax PNG लेयर्स
│   ├── ui/                              # touch_controls, hud_atlas, 9-slice panels
│   ├── fonts/                           # NotoSansDevanagari-Bold.ttf
│   └── localization/                    # hi.json, en.json
│
├── audio/                               # FFmpeg मास्टर्ड ऑडियो (APK में पैक)
│   ├── bgm/                             # bgm_village_morning.ogg, bgm_temple_mystery.ogg
│   └── sfx/                             # सटीक 12 WAV/OGG फाइलें (Checklist v1.1 के अनुसार)
│
├── maps/                                # Custom JSON लेवल फाइलें (APK में पैक)
│   ├── schemas/
│   │   └── level_schema_v1.0.json       # ऑटोमैटिक वैलिडेशन हेतु स्कीमा
│   └── world1/
│       └── level1_village.json          # Custom JSON मैप (No Tiled)
│
├── art_source/                          # रॉ सोर्स आर्ट (APK से बाहर)
│   └── world1/
│
├── tools/                               # Python + Pillow + FFmpeg पाइपलाइन (APK से बाहर)
│   ├── pack_atlas.py                    # Sprite Atlas पैकिंग
│   ├── process_audio.py                 # FFmpeg 44.1kHz बैच मास्टरिंग
│   └── validate_custom_map.py           # Custom JSON Schema + 50 Coin ऑडिट स्क्रिप्ट
│
├── tests/                               # C++17 यूनिट टेस्ट्स (APK से बाहर)
│   ├── test_custom_map_loader.cpp
│   ├── test_collision_and_river.cpp
│   ├── test_puzzles_and_sentinel.cpp
│   ├── test_save_corruption_recovery.cpp
│   └── CMakeLists.txt
│
├── android/                             # Android NDK + Gradle + SDL2 बिल्ड कॉन्फ़िग
│   ├── app/
│   │   ├── build.gradle                 # sourceSets.main.assets -> assets/, audio/, maps/
│   │   ├── src/main/AndroidManifest.xml # screenOrientation="sensorLandscape", Offline
│   │   ├── src/main/java/               # SDLActivity रैपर + DisplayCutout Safe Insets
│   │   └── jni/CMakeLists.txt           # SDL2 + image + mixer + ttf (HarfBuzz=ON)
│   ├── settings.gradle
│   └── gradle.properties
│
├── third_party/                         # वेन्डर्ड / सबमॉड्यूल डिपेंडेंसीज़
│   ├── SDL2/
│   ├── SDL2_image/
│   ├── SDL2_mixer/
│   ├── SDL2_ttf/                        # FreeType + HarfBuzz सहित
│   └── nlohmann_json/
│
├── .github/workflows/
│   └── build_android_apk.yml            # Linux Unit Tests + Android NDK Debug APK CI
│
├── CMakeLists.txt
└── README.md
```

---

## Architecture v1.1 के साथ मैपिंग

- `src/world/CustomMapLoader.*` सीधे `maps/world1/level1_village.json` (`schema_version: "1.0"`) लोड करता है।
- `src/core/LocalizationManager.*` सीधे `assets/localization/hi.json` और `en.json` + `NotoSansDevanagari-Bold.ttf` (HarfBuzz) को चलाता है।
- `android/app/build.gradle` केवल `assets/`, `audio/` और `maps/` को APK में पैक करता है; `art_source/`, `docs/`, `tools/` और `tests/` बाहर रहते हैं।
