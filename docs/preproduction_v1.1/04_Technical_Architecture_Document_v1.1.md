# VEER: GUARDIAN OF INDIA — Technical Architecture Document (v1.1)

**डॉक्यूमेंट वर्ज़न:** Pre-Production v1.1 (Custom JSON, Fixed Touch Controls, Hindi/English Toggle और Android NDK डिपेंडेंसीज़ सहित)  
**टेक स्टैक:** C++17, SDL2, SDL2_image, SDL2_mixer, SDL2_ttf (HarfBuzz + FreeType वेरिफाइड), `nlohmann/json`, Python + Pillow + FFmpeg (ऑफ़लाइन एसेट पाइपलाइन)  
**लक्ष्य:** Android Mobile (Landscape, 1280×720 Logical, 60 FPS, 100% Offline-First)

---

## 1. हाई-लेवल आर्किटेक्चर डायग्राम

```mermaid
flowchart TB
    CORE["Engine Core (Fixed 60Hz Loop + Android Lifecycle)"]
    GSM["UI & Game State Manager (16:9 / 20:9 Safe Area)"]
    INP["Input Manager (Fixed Multi-Touch + Keyboard)"]
    RES["Asset & Memory Manager (SDL_RWFromFile + RAII)"]
    AUD["Audio Manager (SDL2_mixer: 2 BGM + 12 SFX)"]
    SAV["Offline Save System (SDL_GetPrefPath + Atomic JSON)"]
    LOC["Localization Manager (hi.json / en.json + HarfBuzz)"]

    MAP["Custom JSON Map Loader (schema_version 1.0)"]
    PHY["Player Movement, Climb, Push/Pull & AABB Collision"]
    CAM["Camera (Height-Locked 720p + Parallax)"]
    PUZ["Puzzle, Trigger & Peace Switch System"]
    NPC["NPC, Dialogue & Quest Manager"]

    CORE --> GSM
    CORE --> INP
    CORE --> AUD
    GSM --> MAP
    GSM --> LOC
    MAP --> RES
    INP --> PHY
    INP --> GSM
    PHY --> MAP
    PHY --> PUZ
    PHY --> NPC
    PHY --> CAM
    PUZ --> MAP
    PUZ --> SAV
    NPC --> LOC
    NPC --> SAV
```

---

## 2. सभी 12 कोर सिस्टम्स की तकनीकी योजना

1. **Game Loop & 60 FPS Target:** Fixed-timestep accumulator (`FIXED_DT = 1.0 / 60.0s`, `maxFrameTime = 0.05s`) `SDL_GetPerformanceCounter()` के साथ। Android `SDL_APP_WILLENTERBACKGROUND` पर ऑटो-पॉज़ और accumulator रीसेट।
2. **Input & Fixed Android Touch Controls:** `SDL_FINGERDOWN/MOTION/UP` को `fingerId` से ट्रैक करके स्वतंत्र मल्टी-टच (बायाँ हाथ `Left/Right`, दायाँ हाथ `Jump` और `Interact/Push-Pull`)। Android `SDLK_AC_BACK` से Pause मेनू।
3. **Player Movement & AABB Collision:** X-फिर-Y AABB रिज़ॉल्यूशन, `100ms` Coyote Time, `100ms` Jump Buffer, One-Way प्लेटफॉर्म्स, सीढ़ी (`Climb`), `Push/Pull` बक्सा लॉजिक, और गतिशील प्लेटफॉर्म वेलोसिटी इनहेरिटेंस। नदी के `river_safe_reset` हैज़र्ड पर `0 Heart` नुकसान + `Last Safe Ground` वापसी।
4. **Camera & Screen Layout (16:9 & 20:9):** Height-Locked `720` लॉजिकल स्केलिंग (`16:9` → `1280×720`, `20:9` → `~1600×720` बिना Letterbox या स्ट्रेचिंग के)। कैमरे की पिक्सेल-राउंडिंग और टाइल अटलास में 2px पैडिंग से Tile Seams की रोकथाम। UI तत्व Android Display Cutout Safe-Area के भीतर एंकर होंगे।
5. **Custom JSON Map Loader (No Tiled):** `schema_version: "1.0"` वैलिडेशन के साथ `maps/world1/level1_village.json` को `SDL_RWFromFile()` से पढ़कर `nlohmann/json` में पार्स करना। केवल कैमरे के व्यूपोर्ट में आने वाली टाइल्स रेंडर होंगी (**Viewport Culling**)।
6. **Puzzle & Peace Switch Interaction System:** ID-आधारित सिग्नल सिस्टम (`plate_z3_01` + `lever_z3_01` → `lift_z3_01`; 3 `sun_pillar` → `bridge_z4`; 2 `peace_switch` → `guardian_stone_sentinel` `calm_pause` / `pacified`)।
7. **NPC, Dialogue & Localization (`hi.json` / `en.json`):** रनटाइम भाषा टॉगल। संवाद के दौरान मूवमेंट लॉक, पोर्ट्रेट स्विच और 2-लाइन रैप्ड टेक्स्ट।
8. **Quest & Collectibles Manager:** 50 Surya Coins (35 Main + 15 Optional/Side Quest), 3 Prana Shards, 2 Hidden Relics, 2 Lore Scrolls की यूनिक ID ट्रैकिंग।
9. **Offline Save/Load & Checkpoint System:** नीचे सेक्शन 4 में पूरा Custom JSON Save Schema दिया गया है।
10. **Audio Manager (`SDL2_mixer`):** 44.1kHz मिक्सर, 1 BGM स्ट्रीम (Zone 4→5 पर 1.5s क्रॉस-फेड) + 16 SFX चैनल्स (सभी 12 SFX पहले से RAM में कैश्ड)। बैकग्राउंड में जाते ही `Mix_PauseMusic()`।
11. **UI & Game State Manager:** स्टैक-आधारित स्टेट मशीन (`Splash`, `MainMenu`, `Cinematic`, `Playing`, `Dialogue`, `Paused`, `LevelComplete`) और 9-Slice पैनल्स।
12. **Asset Loading, Memory Management & Error Handling:** `std::unique_ptr` + कस्टम SDL डिलीटर्स (Zero raw `SDL_Texture*` leaks)। कुल टेक्सचर बजट **< 60 MB**। किसी मिसिंग एसेट या खराब JSON पर `SDL_LogError` + सुरक्षित फॉलैक (क्रैश नहीं)। Android `SDL_RENDER_TARGETS_RESET` पर टेक्सचर री-वैलिडेशन।

---

## 3. Android NDK Build Dependencies और हिंदी देवनागरी रेंडरिंग (Zero Assumptions)

> **ईमानदार तकनीकी नियम:** किसी भी लाइब्रेरी को बिना वेरिफिकेशन के "उपलब्ध" नहीं माना जाएगा। Phase 1 में GitHub Actions Android NDK बिल्ड पर इन सभी डिपेंडेंसीज़ का वास्तविक कंपाइलेशन अनिवार्य है।

### Android NDK बिल्ड चेन और डिपेंडेंसीज़
- **Build System:** Gradle (AGP) + Android NDK (r26+ LTS) + CMake (`android/app/jni/CMakeLists.txt`), टार्गेट ABI: `arm64-v8a` और `armeabi-v7a`।
- **कोर C++ लाइब्रेरीज़ (वेन्डर्ड या Git Submodule के रूप में `third_party/` में):**
  1. `SDL2` (2.30+ — Android `SDLActivity` Java ब्रिज सहित)
  2. `SDL2_image` (PNG सपोर्ट के लिए `libpng` + `zlib` इनेबल्ड)
  3. `SDL2_mixer` (BGM के लिए `libogg` + `libvorbis` इनेबल्ड, SFX के लिए WAV)
  4. `SDL2_ttf` (2.22+ — **`FreeType` + `HarfBuzz` अनिवार्य रूप से इनेबल्ड**)
  5. `nlohmann/json` (हेडर-ओनली C++17 JSON पार्सर)
- **APK Asset Packaging:** `assets/`, `audio/`, और `maps/` को Gradle `sourceSets.main.assets.srcDirs` में मैप किया जाएगा ताकि C++ कोड `SDL_RWFromFile("maps/world1/level1_village.json", "rb")` से सीधे APK बंडल से फाइलें पढ़ सके।

### हिंदी देवनागरी और संयुक्त अक्षरों की रेंडरिंग (Verifiable Requirement)
- **तकनीकी समस्या:** बिना **HarfBuzz** के साधारण FreeType/SDL_ttf देवनागरी की छोटी 'इ' मात्रा (`ि`), रेफ़ (`र्`), और संयुक्त अक्षर (`क्ष`, `त्र`, `ज्ञ`, `स्त`, `प्रा`) गलत क्रम में तोड़ देता है।
- **अनिवार्य समाधान और वेरिफिकेशन गेट:**
  1. CMake में `SDL2TTF_HARFBUZZ=ON` और `TTF_SetFontScriptName(font, "Deva")` के साथ `NotoSansDevanagari-Bold.ttf` लोड किया जाएगा।
  2. **Phase 1 Mandatory Test:** आगे बढ़ने से पहले असली Android डिवाइस पर 4 कठिन टेस्ट शब्द — **`रहस्यमयी`**, **`सूर्य-स्तंभ`**, **`प्रांगण`**, **`सूर्यपुर`** — रेंडर करके आँखों से सत्यापित किए जाएँगे।
  3. **दस्तावेज़ी बैकअप प्लान (केवल यदि NDK HarfBuzz बिल्ड में अनसुलझी बाधा आए):** Python + Pillow (`libraqm`/HarfBuzz) से संवाद व UI स्ट्रिंग्स के प्री-शेप्ड PNG टेक्स्ट एटलस जनरेट करना (यूज़र अनुमोदन के बाद ही लागू होगा)।

---

## 4. Custom JSON Save System Specification (`save_version: "1.0"`)

- **ऑफ़लाइन लोकेशन:** `SDL_GetPrefPath("VeerStudio", "VeerGuardianOfIndia")` → `save_slot_1.json` (Android प्राइवेट इंटरनल स्टोरेज, जीरो परमिशन)।
- **Atomic Write & Corruption Recovery:**
  1. नया डेटा पहले `save_slot_1.json.tmp` में लिखा जाता है और `crc32` चेकसम कैलकुलेट होता है।
  2. पिछली सही फाइल को `save_slot_1.json.bak` में सुरक्षित रखकर `.tmp` को `save_slot_1.json` में एटॉमिक `rename()` किया जाता है।
  3. लोड करते समय यदि मुख्य फाइल गायब/करप्ट या `crc32` मिसमैच हो, तो ऑटोमैटिक `.bak` लोड होती है। यदि दोनों खराब हों, तो गेम क्रैश किए बिना डिफ़ॉल्ट नई सेव फाइल बनाता है।
- **Save Versioning:** `save_version` की जाँच होती है; भविष्य में वर्ज़न बढ़ने पर माइग्रेशन हुक चलेगा।

```json
{
  "save_version": "1.0",
  "checksum_crc32": "0x8A4F19C2",
  "settings": {
    "language": "hi",
    "bgm_muted": false,
    "sfx_muted": false
  },
  "level_progress": {
    "world_id": "world_1",
    "level_id": "w1_l1",
    "current_zone": "zone_4",
    "player_position": { "x": 15104, "y": 896 },
    "active_checkpoint": "cp_03",
    "energy_hearts": 3,
    "coins": {
      "total_collected": 29,
      "collected_ids": ["coin_z1_m01", "coin_z1_o01", "coin_z2_q01"]
    },
    "prana_shards": {
      "count": 2,
      "collected_ids": ["prana_shard_01", "prana_shard_02"]
    },
    "hidden_relics": ["relic_z2_lamp"],
    "lore_scrolls": ["lore_z1_roof"],
    "quest_progress": {
      "quest_main_bridge": "in_progress",
      "quest_side_lamp": "completed"
    },
    "puzzle_completion": {
      "puzzle_1_waterwheel": true,
      "puzzle_2_sun_pillars": true
    },
    "guardian_challenge_progress": {
      "peace_switch_left": false,
      "peace_switch_right": false,
      "sentinel_pacified": false
    },
    "level_completion": {
      "completed": false,
      "best_stars": 0,
      "best_time_sec": 0
    }
  }
}
```
