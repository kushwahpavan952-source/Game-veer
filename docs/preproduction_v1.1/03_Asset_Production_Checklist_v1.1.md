# VEER: GUARDIAN OF INDIA — Level 1 Art, Animation & Audio Asset Checklist (v1.1)

**डॉक्यूमेंट वर्ज़न:** Pre-Production v1.1 (GDD v1.1 के साथ 100% संरेखित)  
**आर्ट स्टाइल:** Premium Cartoon 2D | **लॉजिकल बेस:** `1280×720` (Landscape)  
**नोट:** सभी Dimensions और Frame Counts प्री-प्रोडक्शन प्रस्ताव हैं; Production Phase 4 में Style Sheet अनुमोदन के बाद फाइनल लॉक होंगे।

---

## 1. Hero (वीर) Animation Checklist — सभी 13 अनिवार्य स्टेट्स

**प्रस्तावित फ्रेम साइज:** `128×128 px` (पिवट: सेंटर-बॉटम, कोलिजन AABB: `48×96 px`, पैकिंग: `veer_atlas.png` + `veer_atlas.json`)

| # | Animation State | उपयोग / ट्रिगर | Frames | FPS | Loop | फॉर्मेट | स्टेटस |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | `veer_idle` | शांत खड़ा होना, हल्की साँस व पलक झपकना | 6 | 8 | हाँ | PNG Atlas | [ ] |
| 2 | `veer_walk` | धीमी गति से चलना (कम दूरी / NPC के पास) | 6 | 10 | हाँ | PNG Atlas | [ ] |
| 3 | `veer_run` | तेज़ दौड़ (मुख्य साइड-स्क्रॉल मूवमेंट) | 8 | 12 | हाँ | PNG Atlas | [ ] |
| 4 | `veer_jump` | ऊपर की ओर उछाल | 3 | 12 | नहीं | PNG Atlas | [ ] |
| 5 | `veer_fall` | हवा से नीचे गिरना | 2 | 10 | हाँ | PNG Atlas | [ ] |
| 6 | `veer_land` | ज़मीन पर उतरने का हल्का स्क्वैश-स्ट्रेच | 2 | 12 | नहीं | PNG Atlas | [ ] |
| 7 | `veer_climb` | Zone 3 पनचक्की सीढ़ी व Zone 4 टापू सीढ़ी चढ़ना/उतरना | 6 | 10 | हाँ | PNG Atlas | [ ] |
| 8 | `veer_push` | लकड़ी का बक्सा आगे धकेलना | 6 | 10 | हाँ | PNG Atlas | [ ] |
| 9 | `veer_pull` | लकड़ी का बक्सा पीछे खींचना (Soft-lock से बचाव) | 6 | 10 | हाँ | PNG Atlas | [ ] |
| 10 | `veer_interact` | लीवर, सूर्य-स्तंभ, Peace Switch या NPC से संवाद | 4 | 10 | नहीं | PNG Atlas | [ ] |
| 11 | `veer_puzzle_success` | Puzzle 1 / 2 हल होने पर संक्षिप्त उत्साह | 5 | 10 | नहीं | PNG Atlas | [ ] |
| 12 | `veer_hurt` | काँटे या Energy Wave से चोट + नॉकबैक | 2 | 10 | नहीं | PNG Atlas | [ ] |
| 13 | `veer_victory` | मंदिर-द्वार खुलने व Level Complete पर उत्सव | 6 | 10 | हाँ | PNG Atlas | [ ] |

---

## 2. NPC और Stone Sentinel Animation States

| पात्र | Animation States | Frames / स्टेट | FPS | फ्रेम साइज | फॉर्मेट | स्टेटस |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **मुखिया बाबा** (`npc_mukhiya_baba`) | `idle`, `talk`, `point_hint` | 4, 4, 3 | 8 | 128×128 | PNG Atlas | [ ] |
| **दादी अम्मा** (`npc_dadi_amma`) | `idle`, `talk`, `happy_reward` | 4, 4, 4 | 8 | 128×128 | PNG Atlas | [ ] |
| **डायलॉग पोर्ट्रेट** (`portraits`) | वीर (2 भाव), मुखिया बाबा (2), दादी अम्मा (2) | 6 कुल | स्टैटिक | 192×192 | PNG Atlas | [ ] |
| **Stone Sentinel** (`guardian_stone_sentinel`) | `idle`, `patrol_walk`, `wave_telegraph`, `wave_release`, `calm_pause`, `pacified` | 4, 6, 4, 3, 3, 4 | 10 | 160×192 | PNG Atlas | [ ] |

---

## 3. बैकग्राउंड, एनवायरनमेंट, नदी, पुल और पहेली एसेट्स

| श्रेणी | Asset ID | प्रस्तावित Dimensions | वेरिएंट / फ्रेम्स | फॉर्मेट | स्टेटस |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Parallax BG** | `bg_sky_gradient`, `bg_far_hills_temple`, `bg_mid_fields_trees`, `bg_clouds` | 1280×720 / 2560×720 (Tileable) | 4 लेयर्स (`0.05x` से `0.40x`) | PNG | [ ] |
| **Tileset** | `village_ground_atlas` (मिट्टी, घास, पत्थर, सीढ़ी, छत के किनारे) | `64×64` प्रति टाइल (2px पैडिंग) | 128 टाइल्स | PNG Atlas | [ ] |
| **Props** | `village_houses` (3), `trees_banyan_mango` (4), `rocks_bushes_thorns` (10), `well_courtyard` (6), `foreground_silhouettes` (3) | 64×64 से 640×512 (वट-वृक्ष) | 26 एसेट्स (2 अटलास) | PNG Atlas | [ ] |
| **River & Bridge** | `river_water_surface` (6f लूप), `river_body`, `bridge_mechanical`, `bridge_pillars` | 256×128 से 512×128 | 4 एसेट्स | PNG Atlas | [ ] |
| **Puzzle Objects** | `wooden_crate`, `pressure_plate` (2f), `lever_switch` (3f), `waterwheel_gear` (256×256), `wood_lift`, `sun_symbol_pillars` (3 प्रतीक), `peace_switch` (4f — Zone 5), `temple_sun_gate` (5f), `checkpoint_diya_shrine` (5f) | 64×64 से 256×320 | 9 ऑब्जेक्ट्स | PNG Atlas | [ ] |
| **Collectibles** | `surya_coin` (6f), `prana_shard` (6f), `relic_z2_lamp`, `relic_z4_seal`, `lore_scroll` | 48×48 से 64×64 | 5 आइटम्स | PNG Atlas | [ ] |
| **UI & Touch** | `btn_left`, `btn_right`, `btn_jump`, `btn_interact`, `btn_pause`, `btn_hint` (Normal/Pressed), `hud_hearts`, `shard_slots`, `dialogue_9slice`, `menu_cards`, `lang_toggle_hi_en` | 96×96 से 128×128 (बटन), 9-Slice पैनल्स | 1 UI Atlas | PNG Atlas | [ ] |
| **VFX / Particles** | `particles_atlas` (धूल, सुनहरी चिंगारी, पानी की छींटें, पत्ते, Sentinel Energy Wave `64×48`) | 32×32 से 64×64 | 16 स्प्राइट | PNG Atlas | [ ] |

---

## 4. Audio Production Checklist (BGM और SFX अलग-अलग — FFmpeg मास्टर्ड)

### A. Background Music (BGM — 2 ट्रैक्स, OGG Vorbis, 44.1kHz, Stereo, Gapless Loop)

| # | फाइल नाम | उपयोग (Zones) | अवधि | नोट्स | स्टेटस |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | `bgm_village_morning.ogg` | Zones 1, 2, 3, 4 | 75 सेकंड | बांसुरी + हल्का तबला/संतूर, -16 LUFS | [ ] |
| 2 | `bgm_temple_mystery.ogg` | Zone 5 (वट-वृक्ष प्रांगण) | 60 सेकंड | रहस्यमयी आलाप, Zone 4→5 पर 1.5s क्रॉस-फेड | [ ] |

### B. Sound Effects (SFX — सटीक 12 फाइलें, WAV/OGG, 44.1kHz, Mono)

| # | फाइल नाम | उपयोग (Description) | सटीक ट्रिगर (Game Event Trigger) | स्टेटस |
| :--- | :--- | :--- | :--- | :--- |
| 1 | `sfx_jump.wav` | वीर की उछाल | `Jump` बटन प्रेस (ग्राउंड या Coyote Time में) | [ ] |
| 2 | `sfx_land.wav` | ज़मीन या प्लेटफॉर्म पर उतरना | Air → Ground कोलिजन ट्रांज़िशन | [ ] |
| 3 | `sfx_coin_pickup.wav` | सूर्य-मुद्रा (Coin) संग्रह | Player AABB ∩ Surya Coin AABB (या Side Quest इनाम) | [ ] |
| 4 | `sfx_shard_relic_pickup.wav` | Prana Shard / Hidden Relic / Lore संग्रह | Shard, Relic या Lore Scroll उठाने पर | [ ] |
| 5 | `sfx_crate_slide.wav` | लकड़ी का बक्सा धकेलना/खींचना | `veer_push` या `veer_pull` के दौरान बक्सा हिलने पर | [ ] |
| 6 | `sfx_lever_switch.wav` | लीवर, प्रेशर-प्लेट या Peace Switch | `Interact` द्वारा लीवर/Peace Switch या प्लेट सक्रिय होने पर | [ ] |
| 7 | `sfx_pillar_rotate.wav` | सूर्य-स्तंभ घूमने की पत्थर की ध्वनि | Zone 4 में किसी `sun_pillar` पर `Interact` करने पर | [ ] |
| 8 | `sfx_bridge_mechanism.wav` | पनचक्की चालू होना / पुल नीचे उतरना | Puzzle 1 या Puzzle 2 हल होने पर | [ ] |
| 9 | `sfx_water_splash.wav` | नदी के पानी में गिरना | Player ∩ `river_safe_reset` (0 Heart नुकसान) | [ ] |
| 10 | `sfx_checkpoint_bell.wav` | चेकपॉइंट दीया प्रज्वलित होना | Player ∩ अनलिट `checkpoint_diya_shrine` | [ ] |
| 11 | `sfx_hurt_wave.wav` | काँटे या Sentinel Energy Wave से चोट | Player को `-1 Energy Heart` डैमेज लगने पर | [ ] |
| 12 | `sfx_victory_gate.wav` | मंदिर-द्वार खुलना और मिशन पूरा होना | 3/3 Prana Shards के साथ `temple_sun_gate` सक्रिय होने पर | [ ] |
