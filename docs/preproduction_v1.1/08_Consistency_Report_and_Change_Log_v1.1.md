# VEER: GUARDIAN OF INDIA — Cross-Document Consistency Report & Change Log (v1.1)

**ऑडिट तिथि:** 2026-12-18  
**ऑडिट स्कोप:** सभी 7 संशोधित Pre-Production v1.1 दस्तावेज़ (`01` से `07`)

---

## PART A — CROSS-DOCUMENT CONSISTENCY REPORT

| # | क्रॉस-चेक जोड़ी | जाँचे गए मुख्य बिंदु | परिणाम | सत्यापन नोट |
| :--- | :--- | :--- | :--- | :--- |
| 1 | **Map (`02`) ↔ GDD (`01`)** | 5 Zones, 50 Coins (35+15), Dadi Amma Side Quest (5 Coins), 3 Prana Shards, 2 Relics, 2 Lore, River Fall (0 Heart), 2 Peace Switches | **100% संगत (0 विरोधाभास)** | सभी ज़ोन X-रेंज, कॉइन गिनती और पहेली नियम हूबहू मेल खाते हैं। |
| 2 | **Map (`02`) ↔ Custom JSON Schema (`02` & `04`)** | `schema_version: "1.0"`, Tiled JSON पूरी तरह हटाया गया, सभी 12 अनिवार्य स्कीमा सेक्शन और Level 1 सैंपल | **100% संगत (0 विरोधाभास)** | सैंपल JSON में `river_safe_reset` (`damage_hearts: 0`), `peace_switch_left/right`, और 50-Coin सारांश सही मैप हैं। |
| 3 | **Asset Checklist (`03`) ↔ GDD (`01`)** | वीर के सभी 13 Animation States (`walk`, `climb`, `pull`, `puzzle_success` सहित), NPC/Sentinel स्टेट्स, 2 BGM + 12 SFX | **100% संगत (0 विरोधाभास)** | हर मैकेनिक (`Climb`, `Pull`, `Peace Switch`, `River Splash`) के लिए सटीक स्प्राइट और SFX मौजूद हैं। |
| 4 | **Architecture (`04`) ↔ Folder Structure (`05`)** | `CustomMapLoader`, `LocalizationManager`, `StoneSentinel`, `SaveSystem`, `maps/schemas/`, `assets/localization/` | **100% संगत (0 विरोधाभास)** | आर्किटेक्चर के सभी 12 सिस्टम्स का 1-to-1 सोर्स फाइल और फोल्डर मैपिंग मौजूद है। |
| 5 | **Architecture (`04`) ↔ Android Build Plan (`05`, `07`)** | NDK + CMake + Gradle + SDL2/image/mixer/ttf (`HarfBuzz=ON`) + `sourceSets.main.assets` + Phase 1 वेरिफिकेशन गेट | **100% संगत (0 विरोधाभास)** | किसी लाइब्रेरी को बिना वेरिफिकेशन उपलब्ध नहीं माना गया; Phase 1 में HarfBuzz देवनागरी टेस्ट अनिवार्य है। |
| 6 | **Save System (`04`) ↔ Testing Checklist (`06`)** | सभी 11 सेव फील्ड्स, `save_version: "1.0"`, `SDL_GetPrefPath` (Offline), `.tmp`/`.bak` Atomic Write और Corruption Recovery | **100% संगत (0 विरोधाभास)** | QA सेक्शन 7 में Force-Close, Airplane Mode और `.bak` रिकवरी के सीधे टेस्ट केस हैं। |
| 7 | **Testing Checklist (`06`) ↔ Milestone Plan (`07`)** | Gate A (Linux Unit Tests), Gate B (NDK CI APK), Gate C (Real Device QA) और Phase 1–6 Exit Gates | **100% संगत (0 विरोधाभास)** | बिना Gate C पास हुए किसी फीचर/APK को "Working" घोषित न करने का नियम दोनों में एक समान है। |

**कुल ऑडिट सारांश:** v1.0 में कुल **9 प्रमुख विसंगतियाँ/कमियाँ** पहचानी गईं और v1.1 में **सभी 9 की 9 पूरी तरह ठीक** कर दी गईं। वर्तमान में 0 क्रॉस-डॉक्यूमेंट विरोधाभास हैं।

---

## PART B — COMPLETE CHANGE LOG (v1.0 → v1.1)

| # | समस्या (v1.0 में क्या गलत/अधूरा था) | बदलाव (v1.1 में क्या किया गया) | बदलाव का कारण | निर्णय की स्थिति |
| :--- | :--- | :--- | :--- | :--- |
| 1 | **Coin Economy विरोधाभास:** मैप पर 50 Coins (35+15) थे, पर दादी अम्मा Side Quest के अलग 15 Coins जुड़ने से कुल 65 हो रहे थे। | कुल **50 Surya Coins** फिक्स किए: 35 Main + 15 Optional (Z1 छत: 5, दादी अम्मा Side Quest: 5, Z4 नदी टापू: 5)। कुएँ की कोठरी में केवल `relic_z2_lamp` रखा जिसे दादी अम्मा को लौटाने पर 5 Quest Coins मिलते हैं। | आपकी प्राथमिकता कुल 50 Coins को बिना किसी हिडन इन्फ्लेशन के सटीक रखना। | **User-Approved** (50 Coins प्राथमिकता लागू) |
| 2 | **River Fall Rule विरोधाभास:** GDD भाग 1.5 में "कोई कठोर दंड नहीं" और भाग 2.3 में "-1 Heart" लिखा था। | सभी 7 दस्तावेज़ों में एक ही नियम लॉक: **नदी में गिरने पर 0 Heart नुकसान**, `0.4s` वॉटर-स्प्लैश के साथ तुरंत `Last Safe Ground` पर वापसी। | Fair & Low-Friction Gameplay को प्राथमिकता (खासकर Level 1 मोबाइल टच कंट्रोल सीखते समय)। | **Resolved per User Guidance** (v1.1 में एकीकृत; रिव्यू हेतु स्पष्ट) |
| 3 | **Stone Sentinel मैकेनिक विरोधाभास:** कहीं "Pressure Plates और Switches" और कहीं "Peace Bells / Surya-Switches" लिखा था। | सभी दस्तावेज़ों में केवल **2 Peace Switches** (`peace_switch_left`, `peace_switch_right`), किसी भी क्रम में सक्रियण, 1st पर `3.0s calm_pause`, 2nd पर `pacified`, `4.0s` Energy Wave (`0.7s` टेलीग्राफ) तय किया। | एक स्पष्ट, सुसंगत और मोबाइल-फ्रेंडली क्लाइमैक्स मैकेनिक सुनिश्चित करना। | **User-Approved Direction** (एकीकृत) |
| 4 | **Prana Shards विवरण अधूरा था:** तीनों शार्ड्स के सटीक कोऑर्डिनेट्स और Save नियम अलग-अलग जगह बिखरे थे। | `prana_shard_01` (Zone 3), `prana_shard_02` (Zone 4), `prana_shard_03` (Zone 5) की सटीक लोकेशन, प्राप्ति प्रक्रिया और Auto-Save नियम तालिकाबद्ध किए। | प्रोग्रेशन और Save/Load में कोई अस्पष्टता न रहे। | **User-Approved** |
| 5 | **Map Format में Tiled JSON प्रस्तावित था:** और कोई Custom Schema नहीं था। | Tiled JSON पूरी तरह हटाकर **Custom JSON (`schema_version: "1.0"`)** का पूर्ण स्कीमा और वास्तविक Level 1 सैंपल जोड़ा गया; `CustomMapLoader` आर्किटेक्चर व फोल्डर स्ट्रक्चर में जोड़ा। | यूज़र का अंतिम स्वीकृत निर्णय (Custom JSON Only)। | **User-Approved Final Decision** |
| 6 | **Hero Animation States अधूरे थे:** v1.0 में केवल 9 स्टेट्स थे (`walk`, `climb`, `pull`, `puzzle_success` नहीं थे)। | वीर के सभी **13 अनिवार्य Animation States** + NPC और Stone Sentinel के सभी स्टेट्स `03_..._v1.1.md` और `06_..._v1.1.md` में जोड़े गए। | `Climb` (सीढ़ी) और `Pull` (बक्सा Soft-lock बचाव) के लिए विज़ुअल और लॉजिकल पूर्णता। | **User-Approved** |
| 7 | **Audio Checklist में 12 SFX की सूची अस्पष्ट थी:** केवल ब्रैकेट में सामान्य नाम लिखे थे। | BGM (2 OGG ट्रैक्स) और SFX (**सटीक 12 फाइलें**, हर एक का नाम, उपयोग और सटीक Game Event Trigger) अलग-अलग तालिकाओं में दर्ज किए। | प्रोडक्शन और QA के समय हर साउंड ट्रिगर को सीधे वेरिफाई किया जा सके। | **User-Approved** |
| 8 | **Camera/Screen Layout और Save Schema की गहराई कम थी:** 16:9/20:9 स्केलिंग और Save JSON फॉर्मेट नहीं था। | `1280×720` Height-Locked (16:9 व 20:9 बिना Letterbox), Safe Area बटन कोऑर्डिनेट्स, और 11-फील्ड Custom JSON Save Schema (`save_version 1.0`, CRC32, `.bak` Corruption Recovery) जोड़ा गया। | अलग-अलग Android फोन पर UI कटने से रोकना और ऑफ़लाइन सेव को क्रैश-प्रूफ बनाना। | **User-Approved** |
| 9 | **Android NDK व HarfBuzz निर्भरताएँ और खुला भाषा/कंट्रोल निर्णय:** v1.0 में विकल्प खुले थे और NDK डिटेल्स संक्षिप्त थीं। | Fixed Left/Right Buttons और Hindi+English Toggle लॉक किए; Android NDK/CMake/Gradle/SDL2_ttf (`HarfBuzz=ON`) को Phase 1 के **Verifiable Requirement** के रूप में जोड़ा। | देवनागरी मात्राएँ टूटने का जोखिम पहले ही Phase 1 में खत्म करना। | **User-Approved Final Decisions** |

---

## PART C — PENDING USER CONFIRMATION ITEMS

नए फीचर्स को बिना अनुमति लॉक नहीं किया गया है। प्रोडक्शन Phase 1 शुरू करने से पहले केवल ये **3 बिंदु** आपकी पुष्टि के लिए Pending हैं:

1. **River Fall Rule पुष्टि:** क्या **0 Heart नुकसान + Last Safe Ground वापसी** (Fair & Low-Friction) आपको फाइनल रूप में स्वीकार है?
2. **Dadi Amma Side Quest के 5 Coins:** कुल 50 Coins रखने के लिए इन्हें 15 Optional Coins के अंदर समायोजित किया गया है (कुएँ की कोठरी से दीपक पाकर दादी अम्मा को देने पर 5 Coins)। क्या यह वितरण फाइनल है?
3. **Production Phase 1 की अनुमति:** क्या आप **Pre-Production v1.1** को फाइनल मानकर **Phase 1 (Project Skeleton + GitHub Actions Android NDK + HarfBuzz Proof)** शुरू करने की स्पष्ट अनुमति देते हैं?
