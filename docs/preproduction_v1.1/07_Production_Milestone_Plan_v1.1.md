# VEER: GUARDIAN OF INDIA — Production Milestone Plan (v1.1)

**डॉक्यूमेंट वर्ज़न:** Pre-Production v1.1 (Testing Checklist v1.1 और Architecture v1.1 के साथ 100% संरेखित)  
**वर्तमान स्थिति:** **PRE-PRODUCTION ONLY** — अभी कोई कोडिंग, फोल्डर क्रिएशन, एसेट जनरेशन या APK बिल्ड शुरू नहीं किया गया है।

---

## Milestone 1 (World 1, Level 1) — फेज़-दर-फेज़ योजना

| फेज़ | नाम | मुख्य कार्य (Deliverables) | Go / No-Go Exit Gate (Verification) |
| :--- | :--- | :--- | :--- |
| **Phase 0** | **Pre-Production v1.1 Sign-Off** *(वर्तमान)* | सभी 7 संशोधित दस्तावेज़ों, Consistency Report और Change Log की समीक्षा तथा Pending निर्णयों की पुष्टि। | आपकी स्पष्ट लिखित अनुमति (`Approve Production`)। |
| **Phase 1** | **Project Skeleton, Android NDK & HarfBuzz Proof** | फोल्डर स्ट्रक्चर (`05_..._v1.1.md`), GitHub Actions NDK/CMake/Gradle पाइपलाइन, SDL2 + image + mixer + ttf (`HarfBuzz=ON`) लिंकिंग, और 16:9/20:9 Safe-Area टेस्ट। | असली Android फोन पर खाली लैंडस्केप APK 60 FPS पर खुलना + 4 कठिन हिंदी शब्द (`रहस्यमयी`, `सूर्य-स्तंभ`, `प्रांगण`, `सूर्यपुर`) सही मात्राओं के साथ रेंडर होना। |
| **Phase 2** | **Custom JSON Loader & Movement Greybox** | `CustomMapLoader` (`schema_version 1.0`), Viewport Culling, Fixed Left/Right Multi-Touch, वीर मूवमेंट (Jump/Climb/Push/Pull), AABB और River Fall (0 Heart) नियम। | Greybox Level 1 में पूरा 15-स्क्रीन मैप बिना किसी कोलिजन बग के पार होना + Linux यूनिट टेस्ट पास। |
| **Phase 3** | **Puzzles, Sentinel, NPCs & Offline Save** | Puzzle 1 (जल-चक्र), Puzzle 2 (3 सूर्य-स्तंभ), Zone 5 Stone Sentinel + 2 Peace Switches, 50 Coins + 3 Shards + 2 Relics + 2 Lore, Hindi/English Toggle, और Atomic JSON Save/Load + Corruption Recovery। | Gate A के सभी C++17 यूनिट टेस्ट्स पास + Greybox में Start से Exit तक पूरा Level 1 हल और Force-Close के बाद सही रीस्टोर। |
| **Phase 4** | **Art, 13 Hero Animations & Audio Integration** | पहले 1 Style Sheet का अनुमोदन; फिर Python+Pillow से Sprite Atlases (वीर के 13 स्टेट्स, NPCs, Sentinel, गाँव, पुल, UI) और FFmpeg से 2 BGM + 12 SFX। | सभी विज़ुअल्स और ऑडियो एकीकृत; टेक्सचर RAM `< 60 MB`; कुल RAM `< 150 MB`। |
| **Phase 5** | **Level 1 Polish & Game Feel** | शुरुआती सिनेमैटिक, 30s/60s/90s Hint सिस्टम, कैमरा पैन, डस्ट/चिंगारी/वॉटर पार्टिकल्स, BGM क्रॉस-फेड और 16:9/20:9 UI फाइनल ट्यूनिंग। | पूरा Level 1 प्रीमियम कार्टून 2D क्वालिटी में प्लेएबल। |
| **Phase 6** | **Real-Device QA & Milestone 1 Sign-Off** | `06_Testing_Checklist_v1.1.md` के सभी 8 सेक्शन की असली Android फोन (Airplane Mode सहित) पर पूरी जाँच और बग-फिक्सिंग। | Gate A + Gate B + Gate C 100% पास। इसके बाद ही World 1, Level 2 पर विचार। |

---

## तकनीकी जोखिम और शमन रणनीति (Updated Risk Register v1.1)

| जोखिम | गंभीरता | समाधान (Mitigation) |
| :--- | :--- | :--- |
| **Android NDK पर SDL2_ttf + HarfBuzz कंपाइलेशन** | उच्च | Phase 1 में ही सबसे पहले वेरिफाई किया जाएगा। किसी लाइब्रेरी को पहले से उपलब्ध मानकर आगे नहीं बढ़ेंगे। |
| **Custom JSON मैप में मानवीय त्रुटि (गलत कोऑर्डिनेट्स/IDs)** | मध्यम | Phase 2 में ही `tools/validate_custom_map.py` स्कीमा व 50-Coin काउंट वैलिडेटर चलाकर बिल्ड से पहले त्रुटियाँ पकड़ी जाएँगी। |
| **20:9 वाइड स्क्रीन पर नॉच द्वारा टच बटन ढँकना** | मध्यम | Phase 1 में ही Android `DisplayCutout` से Safe Insets पढ़कर `TouchOverlay` में लागू किया जाएगा। |
| **आर्ट स्टाइल में असंगति** | उच्च | Phase 4 में पूरा एसेट सेट बनाने से पहले केवल 1 मिनी Style Sheet (वीर + घर + पेड़ + टाइल) आपके अनुमोदन हेतु बनेगा। |
