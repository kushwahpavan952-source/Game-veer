#include "world/CustomMapLoader.hpp"
#include "core/JsonValue.hpp"

namespace veer {

bool CustomMapLoader::loadFromJsonString(const std::string& jsonText, LevelMap& m, std::string& err) {
    JsonValue root;
    if (!JsonValue::parse(jsonText, root, err)) return false;
    if (!root.isObject()) {
        err = "Level JSON root must be an object";
        return false;
    }

    m = LevelMap{};
    m.schemaVersion = root.get("schema_version").asString();
    if (m.schemaVersion != "1.0") {
        err = "Unsupported schema_version: " + m.schemaVersion;
        return false;
    }

    const auto& meta = root.get("metadata");
    m.worldId = meta.get("world_id").asString();
    m.worldNum = meta.get("world_num").asInt(1);
    m.levelId = meta.get("level_id").asString();
    m.levelNum = meta.get("level_num").asInt(1);
    m.titleKey = meta.get("title_key").asString();
    m.widthPx = meta.get("map_dimensions_px").get("width").asFloat(19200.0f);
    m.heightPx = meta.get("map_dimensions_px").get("height").asFloat(1440.0f);

    const auto& sp = root.get("player_spawn");
    m.spawnX = sp.get("x").asFloat(320.0f);
    m.spawnY = sp.get("y").asFloat(896.0f);

    const auto& col = root.get("collisions");
    for (const auto& s : col.get("static_solids").asArray()) {
        m.staticSolids.push_back({s.get("x").asFloat(), s.get("y").asFloat(), s.get("w").asFloat(), s.get("h").asFloat()});
    }
    for (const auto& p : col.get("one_way_platforms").asArray()) {
        m.oneWayPlatforms.push_back({p.get("x").asFloat(), p.get("y").asFloat(), p.get("w").asFloat(), p.get("h").asFloat()});
    }
    for (const auto& l : col.get("ladders").asArray()) {
        m.ladders.push_back({l.get("x").asFloat(), l.get("y").asFloat(), l.get("w").asFloat(), l.get("h").asFloat()});
    }
    for (const auto& h : col.get("hazards").asArray()) {
        HazardDef hd;
        hd.id = h.get("id").asString();
        hd.type = h.get("type").asString();
        hd.damageHearts = h.get("damage_hearts").asInt(0);
        hd.bounds = {h.get("x").asFloat(), h.get("y").asFloat(), h.get("w").asFloat(), h.get("h").asFloat()};
        hd.safeReturnX = h.get("safe_return_x").asFloat(m.spawnX);
        hd.safeReturnY = h.get("safe_return_y").asFloat(m.spawnY);
        m.hazards.push_back(hd);
    }

    for (const auto& mp : root.get("moving_platforms").asArray()) {
        MovingPlatformDef d;
        d.id = mp.get("id").asString();
        d.startX = mp.get("x").asFloat();
        d.startY = mp.get("y").asFloat();
        d.bounds = {d.startX, d.startY, mp.get("w").asFloat(), mp.get("h").asFloat()};
        d.targetX = mp.get("target_x").asFloat(d.startX);
        d.targetY = mp.get("target_y").asFloat(d.startY);
        d.speed = mp.get("speed_px_sec").asFloat(110.0f);
        d.active = mp.get("starts_active").asBool(false);
        m.movingPlatforms.push_back(d);
    }

    for (const auto& cp : root.get("checkpoints").asArray()) {
        CheckpointDef c;
        c.id = cp.get("id").asString();
        c.zoneId = cp.get("zone_id").asString();
        c.x = cp.get("x").asFloat();
        c.y = cp.get("y").asFloat();
        c.respawnX = cp.get("respawn_x").asFloat(c.x);
        c.respawnY = cp.get("respawn_y").asFloat(c.y);
        m.checkpoints.push_back(c);
    }

    for (const auto& n : root.get("npcs").asArray()) {
        NpcDef nd;
        nd.id = n.get("id").asString();
        nd.zoneId = n.get("zone_id").asString();
        nd.x = n.get("x").asFloat();
        nd.y = n.get("y").asFloat();
        nd.dialogueKey = n.get("dialogue_key").asString();
        nd.questId = n.get("quest_id").asString();
        nd.rewardCoins = n.get("reward_coins").asInt(0);
        m.npcs.push_back(nd);
    }

    const auto& guards = root.get("enemies_guardians").asArray();
    if (!guards.empty()) {
        const auto& g = guards[0];
        m.hasSentinel = true;
        m.sentinel.id = g.get("id").asString();
        m.sentinel.patrolMinX = g.get("patrol_min_x").asFloat(16512.0f);
        m.sentinel.patrolMaxX = g.get("patrol_max_x").asFloat(17920.0f);
        m.sentinel.x = m.sentinel.patrolMinX;
        m.sentinel.y = g.get("y").asFloat(768.0f);
        m.sentinel.speed = g.get("speed_px_sec").asFloat(120.0f);
        m.sentinel.waveInterval = g.get("wave_interval_sec").asFloat(4.0f);
        m.sentinel.waveTelegraph = g.get("wave_telegraph_sec").asFloat(0.7f);
        m.sentinel.waveDamage = g.get("wave_damage_hearts").asInt(1);
        m.sentinel.rewardShardId = g.get("reward_shard_id").asString();
    }

    for (const auto& io : root.get("interactive_objects").asArray()) {
        InteractiveDef d;
        d.id = io.get("id").asString();
        d.type = io.get("type").asString();
        d.bounds = {io.get("x").asFloat(), io.get("y").asFloat(), io.get("w").asFloat(), io.get("h").asFloat()};
        d.state = io.get("initial_state").asInt(0);
        d.targetState = io.get("target_state").asInt(0);
        d.active = io.get("starts_lowered").asBool(false);
        d.resetX = io.get("reset_x").asFloat(d.bounds.x);
        d.resetY = io.get("reset_y").asFloat(d.bounds.y);
        m.interactives.push_back(d);
    }

    const auto& coll = root.get("collectibles");
    for (const auto& c : coll.get("coins").asArray()) {
        CollectibleDef cd;
        cd.id = c.get("id").asString();
        cd.zoneId = c.get("zone_id").asString();
        cd.category = c.get("category").asString();
        cd.x = c.get("x").asFloat();
        cd.y = c.get("y").asFloat();
        cd.visible = (cd.category != "side_quest_dadi");
        m.coins.push_back(cd);
    }
    for (const auto& s : coll.get("prana_shards").asArray()) {
        CollectibleDef cd;
        cd.id = s.get("id").asString();
        cd.zoneId = s.get("zone_id").asString();
        cd.category = "shard";
        cd.x = s.get("x").asFloat();
        cd.y = s.get("y").asFloat();
        cd.visible = s.get("initially_visible").asBool(true);
        m.shards.push_back(cd);
    }
    for (const auto& r : coll.get("hidden_relics").asArray()) {
        m.relics.push_back({r.get("id").asString(), r.get("zone_id").asString(), "relic", r.get("x").asFloat(), r.get("y").asFloat(), true, false});
    }
    for (const auto& l : coll.get("lore_scrolls").asArray()) {
        m.loreScrolls.push_back({l.get("id").asString(), l.get("zone_id").asString(), "lore", l.get("x").asFloat(), l.get("y").asFloat(), true, false});
    }
    return true;
}

bool CustomMapLoader::loadFromFile(const std::string& path, LevelMap& outMap, std::string& err) {
    JsonValue dummy;
    if (!JsonValue::parseFile(path, dummy, err)) return false;
    return loadFromJsonString(dummy.dump(), outMap, err);
}

} // namespace veer
