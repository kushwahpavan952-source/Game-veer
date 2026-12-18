#pragma once

#include <string>
#include <vector>

namespace veer {

struct RectF {
    float x = 0.0f;
    float y = 0.0f;
    float w = 0.0f;
    float h = 0.0f;
};

struct HazardDef {
    std::string id;
    std::string type; // "river_safe_reset" or "thorns_damage"
    int damageHearts = 0;
    RectF bounds{};
    float safeReturnX = 0.0f;
    float safeReturnY = 0.0f;
};

struct MovingPlatformDef {
    std::string id;
    RectF bounds{};
    float startX = 0.0f;
    float startY = 0.0f;
    float targetX = 0.0f;
    float targetY = 0.0f;
    float speed = 110.0f;
    bool active = false;
    bool movingToTarget = true;
};

struct CheckpointDef {
    std::string id;
    std::string zoneId;
    float x = 0.0f;
    float y = 0.0f;
    float respawnX = 0.0f;
    float respawnY = 0.0f;
    bool lit = false;
};

struct NpcDef {
    std::string id;
    std::string zoneId;
    float x = 0.0f;
    float y = 0.0f;
    std::string dialogueKey;
    std::string questId;
    int rewardCoins = 0;
};

struct SentinelDef {
    std::string id;
    float patrolMinX = 16512.0f;
    float patrolMaxX = 17920.0f;
    float x = 16512.0f;
    float y = 768.0f;
    float speed = 120.0f;
    float waveInterval = 4.0f;
    float waveTelegraph = 0.7f;
    int waveDamage = 1;
    std::string rewardShardId = "prana_shard_03";
};

struct InteractiveDef {
    std::string id;
    std::string type;
    RectF bounds{};
    int state = 0;
    int targetState = 0;
    bool active = false;
    float resetX = 0.0f;
    float resetY = 0.0f;
};

struct CollectibleDef {
    std::string id;
    std::string zoneId;
    std::string category; // "main", "optional", "side_quest_dadi", "shard", "relic", "lore"
    float x = 0.0f;
    float y = 0.0f;
    bool visible = true;
    bool collected = false;
};

struct LevelMap {
    std::string schemaVersion;
    std::string worldId;
    int worldNum = 1;
    std::string levelId;
    int levelNum = 1;
    std::string titleKey;
    float widthPx = 19200.0f;
    float heightPx = 1440.0f;
    float spawnX = 320.0f;
    float spawnY = 896.0f;

    std::vector<RectF> staticSolids;
    std::vector<RectF> oneWayPlatforms;
    std::vector<RectF> ladders;
    std::vector<HazardDef> hazards;
    std::vector<MovingPlatformDef> movingPlatforms;
    std::vector<CheckpointDef> checkpoints;
    std::vector<NpcDef> npcs;
    SentinelDef sentinel{};
    bool hasSentinel = false;
    std::vector<InteractiveDef> interactives;
    std::vector<CollectibleDef> coins;
    std::vector<CollectibleDef> shards;
    std::vector<CollectibleDef> relics;
    std::vector<CollectibleDef> loreScrolls;
};

class CustomMapLoader {
public:
    static bool loadFromJsonString(const std::string& jsonText, LevelMap& outMap, std::string& err);
    static bool loadFromFile(const std::string& path, LevelMap& outMap, std::string& err);
};

} // namespace veer
