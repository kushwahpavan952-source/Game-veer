#pragma once

#include <set>
#include <string>

namespace veer {

struct SaveData {
    std::string saveVersion = "1.0";
    std::string language = "hi";
    bool bgmMuted = false;
    bool sfxMuted = false;

    int unlockedWorld = 1;
    int unlockedLevel = 1;
    std::string currentWorldId = "world_1";
    std::string currentLevelId = "w1_l1";
    std::string currentZone = "zone_1";
    float playerX = 320.0f;
    float playerY = 896.0f;
    std::string activeCheckpoint = "";
    int energyHearts = 3;

    std::set<std::string> collectedCoins;
    std::set<std::string> collectedShards;
    std::set<std::string> collectedRelics;
    std::set<std::string> collectedLore;

    bool questMainBridgeStarted = false;
    bool questSideLampCompleted = false;
    bool puzzle1WaterwheelSolved = false;
    bool puzzle2SunPillarsSolved = false;
    bool peaceSwitchLeft = false;
    bool peaceSwitchRight = false;
    bool sentinelPacified = false;
    std::set<std::string> completedLevels;
};

class SaveSystem {
public:
    static bool saveToFile(const std::string& filePath, const SaveData& data, std::string& err);
    static bool loadFromFile(const std::string& filePath, SaveData& outData, bool& recoveredFromBackup, std::string& err);
    static std::string serializePayload(const SaveData& data);
    static bool deserializePayload(const std::string& payload, SaveData& outData, std::string& err);
};

} // namespace veer
