#include "core/SaveSystem.hpp"
#include "core/JsonValue.hpp"

#include <cstdio>
#include <fstream>
#include <sstream>

namespace veer {

namespace {
JsonValue setToJson(const std::set<std::string>& s) {
    JsonValue arr = JsonValue::makeArray();
    for (const auto& item : s) arr.push(JsonValue::makeString(item));
    return arr;
}

void jsonToSet(const JsonValue& arr, std::set<std::string>& out) {
    out.clear();
    if (!arr.isArray()) return;
    for (const auto& e : arr.asArray()) {
        if (e.isString()) out.insert(e.asString());
    }
}

bool tryLoadSingle(const std::string& path, SaveData& outData, std::string& err) {
    JsonValue envelope;
    if (!JsonValue::parseFile(path, envelope, err)) return false;
    if (!envelope.isObject() || !envelope.has("payload") || !envelope.has("checksum_crc32")) {
        err = "Missing payload or checksum_crc32";
        return false;
    }
    const std::string payload = envelope.get("payload").asString();
    const uint32_t expected = static_cast<uint32_t>(envelope.get("checksum_crc32").asDouble(0.0));
    const uint32_t actual = computeCrc32(payload);
    if (expected != actual) {
        err = "CRC32 mismatch (corrupted save)";
        return false;
    }
    return SaveSystem::deserializePayload(payload, outData, err);
}
} // namespace

std::string SaveSystem::serializePayload(const SaveData& d) {
    JsonValue root = JsonValue::makeObject();
    root.set("save_version", JsonValue::makeString(d.saveVersion));
    root.set("language", JsonValue::makeString(d.language));
    root.set("bgm_muted", JsonValue::makeBool(d.bgmMuted));
    root.set("sfx_muted", JsonValue::makeBool(d.sfxMuted));
    root.set("unlocked_world", JsonValue::makeNumber(d.unlockedWorld));
    root.set("unlocked_level", JsonValue::makeNumber(d.unlockedLevel));
    root.set("current_world_id", JsonValue::makeString(d.currentWorldId));
    root.set("current_level_id", JsonValue::makeString(d.currentLevelId));
    root.set("current_zone", JsonValue::makeString(d.currentZone));
    root.set("player_x", JsonValue::makeNumber(d.playerX));
    root.set("player_y", JsonValue::makeNumber(d.playerY));
    root.set("active_checkpoint", JsonValue::makeString(d.activeCheckpoint));
    root.set("energy_hearts", JsonValue::makeNumber(d.energyHearts));
    root.set("coins", setToJson(d.collectedCoins));
    root.set("prana_shards", setToJson(d.collectedShards));
    root.set("hidden_relics", setToJson(d.collectedRelics));
    root.set("lore_scrolls", setToJson(d.collectedLore));
    root.set("quest_main_bridge", JsonValue::makeBool(d.questMainBridgeStarted));
    root.set("quest_side_lamp", JsonValue::makeBool(d.questSideLampCompleted));
    root.set("puzzle_1_waterwheel", JsonValue::makeBool(d.puzzle1WaterwheelSolved));
    root.set("puzzle_2_sun_pillars", JsonValue::makeBool(d.puzzle2SunPillarsSolved));
    root.set("peace_switch_left", JsonValue::makeBool(d.peaceSwitchLeft));
    root.set("peace_switch_right", JsonValue::makeBool(d.peaceSwitchRight));
    root.set("sentinel_pacified", JsonValue::makeBool(d.sentinelPacified));
    root.set("completed_levels", setToJson(d.completedLevels));
    return root.dump();
}

bool SaveSystem::deserializePayload(const std::string& payload, SaveData& d, std::string& err) {
    JsonValue root;
    if (!JsonValue::parse(payload, root, err)) return false;
    if (!root.isObject()) {
        err = "Save payload is not a JSON object";
        return false;
    }
    d.saveVersion = root.get("save_version").asString();
    if (d.saveVersion.empty()) d.saveVersion = "1.0";
    d.language = root.get("language").asString();
    if (d.language.empty()) d.language = "hi";
    d.bgmMuted = root.get("bgm_muted").asBool(false);
    d.sfxMuted = root.get("sfx_muted").asBool(false);
    d.unlockedWorld = root.get("unlocked_world").asInt(1);
    d.unlockedLevel = root.get("unlocked_level").asInt(1);
    d.currentWorldId = root.get("current_world_id").asString();
    d.currentLevelId = root.get("current_level_id").asString();
    d.currentZone = root.get("current_zone").asString();
    d.playerX = root.get("player_x").asFloat(320.0f);
    d.playerY = root.get("player_y").asFloat(896.0f);
    d.activeCheckpoint = root.get("active_checkpoint").asString();
    d.energyHearts = root.get("energy_hearts").asInt(3);
    jsonToSet(root.get("coins"), d.collectedCoins);
    jsonToSet(root.get("prana_shards"), d.collectedShards);
    jsonToSet(root.get("hidden_relics"), d.collectedRelics);
    jsonToSet(root.get("lore_scrolls"), d.collectedLore);
    d.questMainBridgeStarted = root.get("quest_main_bridge").asBool(false);
    d.questSideLampCompleted = root.get("quest_side_lamp").asBool(false);
    d.puzzle1WaterwheelSolved = root.get("puzzle_1_waterwheel").asBool(false);
    d.puzzle2SunPillarsSolved = root.get("puzzle_2_sun_pillars").asBool(false);
    d.peaceSwitchLeft = root.get("peace_switch_left").asBool(false);
    d.peaceSwitchRight = root.get("peace_switch_right").asBool(false);
    d.sentinelPacified = root.get("sentinel_pacified").asBool(false);
    jsonToSet(root.get("completed_levels"), d.completedLevels);
    return true;
}

bool SaveSystem::saveToFile(const std::string& filePath, const SaveData& data, std::string& err) {
    const std::string payload = serializePayload(data);
    const uint32_t crc = computeCrc32(payload);

    JsonValue envelope = JsonValue::makeObject();
    envelope.set("save_version", JsonValue::makeString(data.saveVersion));
    envelope.set("checksum_crc32", JsonValue::makeNumber(static_cast<double>(crc)));
    envelope.set("payload", JsonValue::makeString(payload));

    const std::string tmpPath = filePath + ".tmp";
    const std::string bakPath = filePath + ".bak";

    {
        std::ofstream out(tmpPath, std::ios::binary | std::ios::trunc);
        if (!out.is_open()) {
            err = "Cannot open temp save file: " + tmpPath;
            return false;
        }
        out << envelope.dump();
        out.flush();
        if (!out.good()) {
            err = "Failed writing temp save file";
            return false;
        }
    }

    // Preserve previous valid file as backup
    std::ifstream existing(filePath, std::ios::binary);
    if (existing.is_open()) {
        std::ofstream bak(bakPath, std::ios::binary | std::ios::trunc);
        if (bak.is_open()) {
            bak << existing.rdbuf();
        }
        existing.close();
    }

    std::remove(filePath.c_str());
    if (std::rename(tmpPath.c_str(), filePath.c_str()) != 0) {
        err = "Atomic rename failed";
        return false;
    }
    return true;
}

bool SaveSystem::loadFromFile(const std::string& filePath, SaveData& outData, bool& recoveredFromBackup, std::string& err) {
    recoveredFromBackup = false;
    if (tryLoadSingle(filePath, outData, err)) {
        return true;
    }
    std::string bakErr;
    if (tryLoadSingle(filePath + ".bak", outData, bakErr)) {
        recoveredFromBackup = true;
        err.clear();
        return true;
    }
    // Safe fallback to clean default state (never crash)
    outData = SaveData{};
    return false;
}

} // namespace veer
