# VEER: GUARDIAN OF INDIA — Level 1 Testing Plan & QA Checklist (v1.1)

**डॉक्यूमेंट वर्ज़न:** Pre-Production v1.1 (GDD v1.1, Custom JSON, River Fall Rule, Peace Switches और Save Schema के साथ 100% संरेखित)  
**सख्त नियम (GDD v1.0 — Rule 7):** किसी भी फीचर, सिस्टम या Android APK को **"Working" या "Complete"** तभी घोषित किया जाएगा जब वास्तविक रन और असली Android डिवाइस पर संबंधित टेस्ट पास हो जाएँ।

---

## 1. Gameplay & Economy Testing
- [ ] शुरुआती सिनेमैटिक बिना क्रैश के सीधे Zone 1 (`X = 320`) गेमप्ले में ब्लेंड होता है।
- [ ] **Coin Economy (सटीक 50 Coins):** Main Path पर `35` (Z1:8, Z2:7, Z3:8, Z4:6, Z5:6) + Optional/Side Quest पर `15` (Z1 Roof:5, Dadi Amma Side Quest:5, Z4 River Island:5) = कुल **50/50 Coins** (कोई अतिरिक्त 51वाँ कॉइन नहीं)।
- [ ] **Prana Shards (3/3):** Zone 3 (`prana_shard_01`), Zone 4 (`prana_shard_02`), और Zone 5 (`prana_shard_03`) सही स्थानों पर प्रकट व संग्रहीत होते हैं।
- [ ] **Hidden Relics (2/2) & Lore Scrolls (2/2):** सभी 4 आइटम एकत्र हो सकते हैं और दादी अम्मा `relic_z2_lamp` मिलने पर 5 Quest Coins देती हैं।
- [ ] **Hindi + English Toggle:** सेटिंग्स से भाषा बदलने पर सभी UI लेबल, Quest और NPC संवाद तुरंत सही भाषा में बदलते हैं।
- [ ] **Devanagari HarfBuzz Verification:** असली Android डिवाइस पर `रहस्यमयी`, `सूर्य-स्तंभ`, `प्रांगण` और `सूर्यपुर` जैसे संयुक्त अक्षर बिना टूटी मात्रा के साफ़ रेंडर होते हैं।

## 2. Collision, Movement & River Fall Testing
- [ ] वीर के सभी 13 Animation States (`idle`, `walk`, `run`, `jump`, `fall`, `land`, `climb`, `push`, `pull`, `interact`, `puzzle_success`, `hurt`, `victory`) सही ट्रिगर पर चलते हैं।
- [ ] **River Fall Rule (0 Heart Loss):** नदी में गिरने पर `sfx_water_splash.wav` बजता है, **कोई Energy Heart नहीं घटता**, और `0.4s` में वीर `Last Safe Ground` पर लौट आता है।
- [ ] काँटेदार झाड़ियों और Energy Wave से टकराने पर सटीक `-1 Energy Heart` घटता है और `1.5s` की Invulnerability मिलती है।
- [ ] 3 Hearts खत्म होने पर वीर अंतिम सक्रिय Checkpoint Diya पर पूरे 3 Hearts के साथ रीस्पॉन होता है।
- [ ] One-Way प्लेटफॉर्म्स, सीढ़ी (`Climb`), बक्सा `Push/Pull`, और गतिशील लिफ्ट-प्लेटफॉर्म पर कोई Tunneling या फँसाव नहीं होता।

## 3. Puzzle & Stone Sentinel Challenge Testing
- [ ] **Puzzle 1 (जल-चक्र):** बक्सा `plate_z3_01` पर रखने + `lever_z3_01` खींचने पर `lift_z3_01` ऊपर जाता है; `Pull` और `Reset Crate` से Soft-lock असंभव है।
- [ ] **Puzzle 2 (3 सूर्य-स्तंभ):** केवल `0 → 1 → 2` (उगता → पूर्ण → अस्त) + `bridge_key_gear` से ही पुल नीचे उतरता है और `prana_shard_02` प्रकट होता है।
- [ ] **Zone 5 Final Challenge (2 Peace Switches केवल):**
  - [ ] `peace_switch_left` और `peace_switch_right` किसी भी क्रम में सक्रिय किए जा सकते हैं।
  - [ ] 1st Switch सक्रिय होने पर Stone Sentinel सटीक `3.0s` के लिए `calm_pause` में रुकता है।
  - [ ] 2nd Switch सक्रिय होने पर Sentinel `pacified` होकर झुकता है और `prana_shard_03` प्रकट होता है।
  - [ ] Sentinel हर `4.0s` पर `0.7s` टेलीग्राफ के बाद Jump-able Energy Wave छोड़ता है।
  - [ ] यदि Sentinel शांत होने से पहले 3 Hearts खत्म हों, तो `cp_03` रीस्पॉन पर दोनों Peace Switches साफ रीसेट होते हैं।
- [ ] तीनों पहेलियों/चैलेंज के 30s / 60s / 90s Hint ट्रिगर सही समय पर चलते हैं।

## 4. Fixed Touch Controls & Multi-Aspect Layout Testing
- [ ] **Fixed Left/Right Multi-Touch:** बाएँ हाथ से `Left/Right` दबाए रखते हुए दाएँ हाथ से `Jump` या `Interact` एक साथ बिना इनपुट-ड्रॉप के काम करता है।
- [ ] **16:9 और 20:9 Android स्क्रीन:** ऊँचाई `720` लॉजिकल पर लॉक रहती है, कोई काली पट्टी या स्ट्रेचिंग नहीं होती, और Display Cutout/नॉच पर कोई बटन या HUD तत्व नहीं कटता।
- [ ] Coyote Time (`100ms`) और Jump Buffer (`100ms`) से जंप रिस्पॉन्सिव महसूस होता है।
- [ ] Android Back बटन से गेम Pause होता है (क्रैश नहीं)।

## 5. Custom JSON Map Loader & Performance Testing
- [ ] `maps/world1/level1_village.json` (`schema_version: "1.0"`) APK बंडल से `SDL_RWFromFile` द्वारा बिना एरर लोड होता है।
- [ ] 3GB–4GB RAM वाले Android फोन पर पूरा Level 1 **55–60 FPS** पर चलता है और लोडिंग समय `< 3 सेकंड` है।

## 6. Audio Testing (2 BGM + 12 SFX)
- [ ] दोनों BGM (`bgm_village_morning.ogg`, `bgm_temple_mystery.ogg`) बिना गैप के लूप होते हैं और Zone 4→5 में 1.5s क्रॉस-फेड करते हैं।
- [ ] चेकलिस्ट v1.1 के सभी **12 SFX** अपने सटीक ट्रिगर पर बिना क्लिपिंग के बजते हैं।
- [ ] ऐप बैकग्राउंड में जाने पर ऑडियो तुरंत पॉज़ होता है और वापस आने पर रीज़्यूम होता है।

## 7. Save/Load & Offline Testing (`save_version: "1.0"`)
- [ ] **100% Airplane Mode** में पूरा Level 1 बिना किसी नेटवर्क एरर के चलता है।
- [ ] सभी 11 सेव फील्ड्स (`current_zone`, `player_position`, `active_checkpoint`, `energy_hearts`, `coins`, `prana_shards`, `hidden_relics`, `lore_scrolls`, `quest_progress`, `puzzle_completion`, `guardian_challenge_progress`, `level_completion`) Force-Close के बाद सटीक रूप से रीस्टोर होते हैं।
- [ ] **Corruption Recovery Test:** `save_slot_1.json` को जानबूझकर खराब करने पर गेम `.bak` से रिकवर करता है; दोनों खराब करने पर क्रैश हुए बिना नई सेव फाइल बनाता है।

## 8. Memory & Stability Testing
- [ ] कुल RAM `< 150 MB` और टेक्सचर मेमोरी `< 60 MB` के भीतर रहती है।
- [ ] लगातार 5 बार `Replay Level` करने पर कोई मेमोरी लीक नहीं होता।
- [ ] स्क्रीन लॉक/अनलॉक और ऐप स्विचिंग के बाद कोई सफेद/काला टेक्सचर बॉक्स (Context Loss) नहीं बनता।

---

## साइन-ऑफ गेट (Milestone 1 Verification Gates)

| स्तर | प्लेटफ़ॉर्म | पास मानदंड |
| :--- | :--- | :--- |
| **Gate A: Automated C++17 Tests** | Linux / GitHub Actions | Custom JSON Loader, Collision/River Rule, Puzzles/Sentinel, Save Recovery 100% पास |
| **Gate B: Android NDK CI Build** | GitHub Actions | `arm64-v8a` + `armeabi-v7a` Debug APK + HarfBuzz TTF लिंकिंग सफल |
| **Gate C: Real Android Device QA** | असली Android फोन (आप द्वारा) | ऊपर के सभी 8 सेक्शन पास, ज़ीरो क्रैश — तभी फीचर "Working" घोषित होगा |
