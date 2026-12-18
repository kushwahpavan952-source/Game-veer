# VEER: GUARDIAN OF INDIA — Level 1 Map & Custom JSON Schema (v1.1)

**डॉक्यूमेंट वर्ज़न:** Pre-Production v1.1  
**मैप फॉर्मेट:** Custom JSON (`schema_version: "1.0"`) — **Tiled JSON का उपयोग नहीं**  
**लॉजिकल रेज़ोल्यूशन:** `1280×720` (Landscape) | **टाइल साइज:** `64×64 px`  
**कुल मैप आकार:** `300 × 22.5` टाइल्स (`19,200 × 1,440 px`, 15 लॉजिकल स्क्रीन चौड़ा × 2 स्क्रीन ऊँचा)

---

## 1. फ्लो और ज़ोन कनेक्शन डायग्राम (Mermaid Diagram)

```mermaid
flowchart LR
    S["START: वीर का आँगन (Z1, X:320)"] --> MP1["मुख्य पगडंडी (8 Coins)"]
    MP1 -.-> OPT1["Optional: छत का रास्ता (5 Coins + Lore 1)"]
    OPT1 -.-> CP1

    MP1 --> CP1["CP1: गाँव का चौक (Z2, X:3456)"]
    CP1 --> NPC1["NPC: मुखिया बाबा (Main Quest)"]
    NPC1 -.-> OPT2["Optional: कुएँ की कोठरी (Hidden Relic 1)"]
    OPT2 -.-> NPC2
    NPC1 --> NPC2["NPC: दादी अम्मा (Clue + Side Quest: 5 Coins)"]

    NPC2 --> Z3["प्राचीन पनचक्की (Z3, 8 Coins)"]
    Z3 --> PZ1["PUZZLE 1: बक्सा + प्लेट + लीवर (Prana Shard 1 + Bridge Key)"]
    PZ1 --> CP2["CP2: पनचक्की छोर (X:11264)"]

    CP2 --> Z4["टूटा नदी-पुल (Z4, 6 Coins)"]
    Z4 --> PZ2["PUZZLE 2: 3 सूर्य-स्तंभ (पुल खुलता है + Prana Shard 2)"]
    PZ2 -.-> OPT3["Optional: नदी का टापू (5 Coins + Hidden Relic 2)"]
    OPT3 -.-> CP3

    PZ2 --> CP3["CP3: पुल के पार (X:15104)"]
    CP3 --> Z5["वट-वृक्ष प्रांगण (Z5, 6 Coins)"]
    Z5 -.-> OPT4["Optional: वट-वृक्ष शाखा (Lore 2)"]
    Z5 --> FC["FINAL CHALLENGE: Stone Sentinel + 2 Peace Switches (Prana Shard 3)"]
    FC --> EXIT["LEVEL EXIT: मंदिर सूर्य-द्वार (X:18816)"]
```

---

## 2. 2D साइड-स्क्रॉलिंग ASCII मैप (Spatial Elevation Layout)

```text
UPPER LAYER (Y: 0 - 576 px — Optional & Elevated Platforms):
           [L1][5C]                  [PS1][Key]                          [L2]    [PSw-R]
         ===========               ============== (Waterwheel Lift)     ======  =========
        / (Roofs)   \                    ^                                     / (Branch)
                                         |
MID LAYER (Y: 576 - 1024 px — Main Path, Left to Right):
 [S]  [8C]  [CP1][NPC1][7C][NPC2]  [Box]->[P1][8C] [CP2] [P2:3-Pillars] ===[PS2]=== [CP3] [PSw-L] [G] [6C] [PS3] [E]
=====^=====^=====================^================^=====^==============   (Bridge)  =====^=====================^=====
  Zone 1          Zone 2               Zone 3               Zone 4                             Zone 5
 (0-3200)      (3200-7040)          (7040-11520)         (11520-15360)                      (15360-19200)

LOWER LAYER (Y: 1024 - 1440 px — Secret Cave & River):
                   \                                      ~~~~~~~~~~~~~~~~~~~~~~~~
                    \__[Bush]->[R1]                      ~~~ [Ladder]->[R2][5C] ~~~ (River: 0 Heart Fall -> Safe Ground)
                   (Secret Well Cave)                     ~~~~~~~~~~~~~~~~~~~~~~~~
```

---

## 3. ज़ोन-दर-ज़ोन सटीक ऑब्जेक्ट और कॉइन मैपिंग (GDD v1.1 के साथ 100% मिलान)

| ज़ोन | X-रेंज (px) | Main Coins | Optional / Quest Coins | Prana Shard | Relics / Lore | Checkpoints / NPCs |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **Zone 1** | `0 – 3,200` | 8 | 5 (छत) | — | `lore_z1_roof` | Start (`320, 896`) |
| **Zone 2** | `3,200 – 7,040` | 7 | 5 (दादी अम्मा Quest) | — | `relic_z2_lamp` | `cp_01`, मुखिया बाबा, दादी अम्मा |
| **Zone 3** | `7,040 – 11,520` | 8 | 0 | `prana_shard_01` | — | `cp_02` |
| **Zone 4** | `11,520 – 15,360` | 6 | 5 (नदी टापू) | `prana_shard_02` | `relic_z4_seal` | `cp_03` |
| **Zone 5** | `15,360 – 19,200` | 6 | 0 | `prana_shard_03` | `lore_z5_banyan` | Stone Sentinel, Exit Gate |
| **कुल योग** | `19,200 px` | **35** | **15** | **3** | **2 Relics + 2 Lore** | **3 Checkpoints + 2 NPCs** |

---

## 4. Custom JSON Map Schema Specification (`schema_version: "1.0"`)

हर लेवल फाइल (`maps/worldX/levelY.json`) को इस सख्त Custom JSON Schema का पालन करना होगा:

| रूट की (Top-Level Key) | डेटा प्रकार | अनिवार्य सामग्री |
| :--- | :--- | :--- |
| `schema_version` | String | `"1.0"` (बैकवर्ड कम्पैटिबिलिटी वैलिडेशन के लिए) |
| `metadata` | Object | `world_id`, `level_id`, `title_key`, `logical_resolution` (`1280x720`), `tile_size` (`64`), `map_dimensions_px` (`19200x1440`), `bgm_default`, `bgm_zone5` |
| `camera_bounds` | Object | `min_x`, `max_x`, `min_y`, `max_y`, `default_deadzone`, `zone_transitions[]` |
| `asset_manifest` | Object | लेवल में प्रयुक्त सभी `atlases[]`, `backgrounds[]`, `audio[]` के ID और रिलेटिव पाथ |
| `zones` | Array | 5 ज़ोन ऑब्जेक्ट्स (`id`, `name_key`, `x_start`, `x_end`, `bgm_id`) |
| `tile_layers` | Array | `id`, `parallax_x`, `tileset_ref`, `chunks[]` (रन-लेंथ या स्पार्स टाइल एंट्रीज़) |
| `collisions` | Array | `static_solids[]`, `one_way_platforms[]`, `ladders[]`, `hazards[]` (`type`: `"river_safe_reset"` या `"thorns_damage"`) |
| `moving_platforms` | Array | `id`, `x`, `y`, `w`, `h`, `target_x`, `target_y`, `speed`, `starts_active`, `asset_ref` |
| `player_spawn` | Object | `x`, `y`, `facing` (`"right"`) |
| `checkpoints` | Array | `id`, `zone_id`, `x`, `y`, `respawn_x`, `respawn_y`, `asset_ref` |
| `npcs` | Array | `id`, `zone_id`, `x`, `y`, `dialogue_id`, `quest_id`, `asset_ref` |
| `enemies_guardians` | Array | `id`, `type` (`"stone_sentinel"`), `zone_id`, `patrol_min_x`, `patrol_max_x`, `speed`, `wave_interval_sec`, `wave_telegraph_sec`, `required_switches[]`, `reward_shard_id`, `asset_ref` |
| `interactive_objects` | Array | `id`, `type` (`"push_pull_crate"`, `"pressure_plate"`, `"lever"`, `"sun_pillar"`, `"peace_switch"`, `"drawbridge"`, `"temple_gate"`), `x`, `y`, `w`, `h`, `properties{}` |
| `puzzles_and_triggers` | Array | `id`, `zone_id`, `type`, `inputs[]`, `solution{}`, `on_solve_actions[]`, `hints{t30, t60_key, t90_target}` |
| `collectibles` | Array | `coins[]` (50 सटीक एंट्रीज़ या ग्रुप जिनमें हर सिक्के की यूनिक ID), `prana_shards[]` (3), `hidden_relics[]` (2), `lore_scrolls[]` (2) |
| `optional_areas` | Array | `id`, `zone_id`, `bounds{x,y,w,h}`, `entry_type`, `rewards[]` |

---

## 5. Level 1 Custom JSON उदाहरण (Schema-Compliant Sample — डॉक्यूमेंटेशन हेतु)

> **नोट:** यह केवल प्री-प्रोडक्शन डॉक्यूमेंटेशन में Schema का वास्तविक उदाहरण है; अभी कोई गेम फाइल नहीं बनाई गई है।

```json
{
  "schema_version": "1.0",
  "metadata": {
    "world_id": "world_1",
    "level_id": "w1_l1",
    "title_key": "level.w1_l1.title",
    "logical_resolution": { "width": 1280, "height": 720 },
    "tile_size": 64,
    "map_dimensions_px": { "width": 19200, "height": 1440 },
    "bgm_default": "bgm_village_morning",
    "bgm_zone5": "bgm_temple_mystery"
  },
  "camera_bounds": {
    "min_x": 0,
    "max_x": 19200,
    "min_y": 0,
    "max_y": 1440,
    "deadzone_px": { "width": 160, "height": 96 }
  },
  "asset_manifest": {
    "atlases": [
      { "id": "hero_veer", "path": "assets/sprites/hero/veer_atlas.json" },
      { "id": "village_tiles", "path": "assets/sprites/world1_village/village_ground_atlas.json" },
      { "id": "puzzles_w1", "path": "assets/sprites/puzzles/puzzles_w1_atlas.json" },
      { "id": "npcs_w1", "path": "assets/sprites/npcs/npcs_w1_atlas.json" }
    ],
    "backgrounds": [
      { "id": "bg_sky", "path": "assets/backgrounds/world1_village/bg_sky_gradient.png", "parallax_x": 0.05 },
      { "id": "bg_hills", "path": "assets/backgrounds/world1_village/bg_far_hills_temple.png", "parallax_x": 0.15 },
      { "id": "bg_fields", "path": "assets/backgrounds/world1_village/bg_mid_fields_trees.png", "parallax_x": 0.40 }
    ]
  },
  "zones": [
    { "id": "zone_1", "name_key": "zone.w1_l1.z1", "x_start": 0, "x_end": 3200, "bgm_id": "bgm_village_morning" },
    { "id": "zone_2", "name_key": "zone.w1_l1.z2", "x_start": 3200, "x_end": 7040, "bgm_id": "bgm_village_morning" },
    { "id": "zone_3", "name_key": "zone.w1_l1.z3", "x_start": 7040, "x_end": 11520, "bgm_id": "bgm_village_morning" },
    { "id": "zone_4", "name_key": "zone.w1_l1.z4", "x_start": 11520, "x_end": 15360, "bgm_id": "bgm_village_morning" },
    { "id": "zone_5", "name_key": "zone.w1_l1.z5", "x_start": 15360, "x_end": 19200, "bgm_id": "bgm_temple_mystery" }
  ],
  "player_spawn": { "x": 320, "y": 896, "facing": "right" },
  "tile_layers": [
    {
      "id": "ground_main",
      "parallax_x": 1.0,
      "tileset_ref": "village_tiles",
      "rects": [
        { "tile_id": "grass_top", "x": 0, "y": 960, "cols": 50, "rows": 1 },
        { "tile_id": "soil_fill", "x": 0, "y": 1024, "cols": 50, "rows": 6 }
      ]
    }
  ],
  "collisions": {
    "static_solids": [
      { "id": "ground_z1_z2", "x": 0, "y": 960, "w": 7040, "h": 480 },
      { "id": "fence_z1", "x": 1152, "y": 896, "w": 64, "h": 64 }
    ],
    "one_way_platforms": [
      { "id": "roof_z1_opt", "x": 1600, "y": 640, "w": 768, "h": 24 },
      { "id": "banyan_branch_z5", "x": 17408, "y": 704, "w": 512, "h": 24 }
    ],
    "ladders": [
      { "id": "ladder_z3_mill", "x": 8576, "y": 576, "w": 64, "h": 384 },
      { "id": "ladder_z4_island", "x": 13696, "y": 960, "w": 64, "h": 256 }
    ],
    "hazards": [
      { "id": "river_z4", "type": "river_safe_reset", "damage_hearts": 0, "x": 12800, "y": 1248, "w": 1920, "h": 192, "safe_return_x": 12608, "safe_return_y": 896 },
      { "id": "thorns_z3_01", "type": "thorns_damage", "damage_hearts": 1, "x": 9216, "y": 928, "w": 128, "h": 32 }
    ]
  },
  "moving_platforms": [
    {
      "id": "lift_z3_01",
      "x": 9984,
      "y": 896,
      "w": 192,
      "h": 32,
      "target_x": 9984,
      "target_y": 448,
      "speed_px_sec": 110,
      "starts_active": false,
      "asset_ref": "puzzles_w1:wood_lift"
    }
  ],
  "checkpoints": [
    { "id": "cp_01", "zone_id": "zone_2", "x": 3456, "y": 864, "respawn_x": 3456, "respawn_y": 896, "asset_ref": "puzzles_w1:diya_shrine" },
    { "id": "cp_02", "zone_id": "zone_3", "x": 11264, "y": 864, "respawn_x": 11264, "respawn_y": 896, "asset_ref": "puzzles_w1:diya_shrine" },
    { "id": "cp_03", "zone_id": "zone_4", "x": 15104, "y": 864, "respawn_x": 15104, "respawn_y": 896, "asset_ref": "puzzles_w1:diya_shrine" }
  ],
  "npcs": [
    { "id": "npc_mukhiya_baba", "zone_id": "zone_2", "x": 4352, "y": 832, "dialogue_id": "dlg_mukhiya_intro", "quest_id": "quest_main_bridge", "asset_ref": "npcs_w1:mukhiya_baba" },
    { "id": "npc_dadi_amma", "zone_id": "zone_2", "x": 6144, "y": 832, "dialogue_id": "dlg_dadi_clue", "quest_id": "quest_side_lamp", "asset_ref": "npcs_w1:dadi_amma" }
  ],
  "enemies_guardians": [
    {
      "id": "guardian_stone_sentinel",
      "type": "stone_sentinel",
      "zone_id": "zone_5",
      "patrol_min_x": 16512,
      "patrol_max_x": 17920,
      "y": 768,
      "speed_px_sec": 120,
      "wave_interval_sec": 4.0,
      "wave_telegraph_sec": 0.7,
      "wave_damage_hearts": 1,
      "calm_pause_sec": 3.0,
      "required_switches": ["peace_switch_left", "peace_switch_right"],
      "reward_shard_id": "prana_shard_03",
      "asset_ref": "npcs_w1:stone_sentinel"
    }
  ],
  "interactive_objects": [
    { "id": "crate_z3_01", "type": "push_pull_crate", "x": 8832, "y": 512, "w": 64, "h": 64, "properties": { "reset_x": 8832, "reset_y": 512 } },
    { "id": "plate_z3_01", "type": "pressure_plate", "x": 9344, "y": 928, "w": 96, "h": 32, "properties": { "requires_crate": true } },
    { "id": "lever_z3_01", "type": "lever", "x": 9664, "y": 896, "w": 64, "h": 64, "properties": { "requires_plate_id": "plate_z3_01" } },
    { "id": "pillar_01", "type": "sun_pillar", "x": 12032, "y": 768, "w": 96, "h": 192, "properties": { "initial_state": 2, "target_state": 0 } },
    { "id": "pillar_02", "type": "sun_pillar", "x": 12224, "y": 768, "w": 96, "h": 192, "properties": { "initial_state": 0, "target_state": 1 } },
    { "id": "pillar_03", "type": "sun_pillar", "x": 12416, "y": 768, "w": 96, "h": 192, "properties": { "initial_state": 1, "target_state": 2 } },
    { "id": "bridge_z4", "type": "drawbridge", "x": 12800, "y": 928, "w": 1920, "h": 64, "properties": { "starts_lowered": false } },
    { "id": "peace_switch_left", "type": "peace_switch", "x": 16128, "y": 832, "w": 96, "h": 128, "properties": { "guardian_id": "guardian_stone_sentinel" } },
    { "id": "peace_switch_right", "type": "peace_switch", "x": 17792, "y": 576, "w": 96, "h": 128, "properties": { "guardian_id": "guardian_stone_sentinel" } },
    { "id": "temple_sun_gate", "type": "temple_gate", "x": 18816, "y": 640, "w": 256, "h": 320, "properties": { "required_shards": 3 } }
  ],
  "puzzles_and_triggers": [
    {
      "id": "puzzle_1_waterwheel",
      "zone_id": "zone_3",
      "inputs": ["plate_z3_01", "lever_z3_01"],
      "on_solve_actions": ["activate:lift_z3_01", "play_sfx:sfx_bridge_mechanism"],
      "hints": { "t30_highlight": ["crate_z3_01", "plate_z3_01"], "t60_key": "hint.p1.text", "t90_guide": "crate_z3_01->plate_z3_01" }
    },
    {
      "id": "puzzle_2_sun_pillars",
      "zone_id": "zone_4",
      "inputs": ["pillar_01", "pillar_02", "pillar_03"],
      "solution": { "pillar_01": 0, "pillar_02": 1, "pillar_03": 2, "requires_item": "bridge_key_gear" },
      "on_solve_actions": ["lower:bridge_z4", "spawn:prana_shard_02", "play_sfx:sfx_bridge_mechanism"],
      "hints": { "t30_highlight": ["pillar_01"], "t60_key": "hint.p2.text", "t90_camera_pan": { "x": 11840, "y": 768, "sec": 1.5 } }
    }
  ],
  "collectibles": {
    "coin_summary": { "main_path": 35, "optional_and_side_quest": 15, "total": 50 },
    "coins_sample": [
      { "id": "coin_z1_m01", "zone_id": "zone_1", "category": "main", "x": 640, "y": 896 },
      { "id": "coin_z1_o01", "zone_id": "zone_1", "category": "optional", "x": 1728, "y": 576 },
      { "id": "coin_z2_q01", "zone_id": "zone_2", "category": "side_quest_dadi", "granted_by": "quest_side_lamp" }
    ],
    "prana_shards": [
      { "id": "prana_shard_01", "zone_id": "zone_3", "x": 10496, "y": 384, "initially_visible": true },
      { "id": "prana_shard_02", "zone_id": "zone_4", "x": 14208, "y": 864, "initially_visible": false },
      { "id": "prana_shard_03", "zone_id": "zone_5", "x": 18176, "y": 864, "initially_visible": false }
    ],
    "hidden_relics": [
      { "id": "relic_z2_lamp", "zone_id": "zone_2", "x": 5120, "y": 1216 },
      { "id": "relic_z4_seal", "zone_id": "zone_4", "x": 13952, "y": 1184 }
    ],
    "lore_scrolls": [
      { "id": "lore_z1_roof", "zone_id": "zone_1", "x": 2176, "y": 576 },
      { "id": "lore_z5_banyan", "zone_id": "zone_5", "x": 16896, "y": 544 }
    ]
  },
  "optional_areas": [
    { "id": "opt_z1_roof", "zone_id": "zone_1", "bounds": { "x": 1536, "y": 448, "w": 896, "h": 256 }, "rewards": ["5_coins", "lore_z1_roof"] },
    { "id": "opt_z2_well_cave", "zone_id": "zone_2", "bounds": { "x": 4864, "y": 1088, "w": 512, "h": 256 }, "rewards": ["relic_z2_lamp"] },
    { "id": "opt_z4_river_island", "zone_id": "zone_4", "bounds": { "x": 13568, "y": 1088, "w": 640, "h": 224 }, "rewards": ["5_coins", "relic_z4_seal"] }
  ]
}
```
