#include "core/SaveSystem.hpp"
#include "gameplay/GameWorld.hpp"
#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>

int main() {
    veer::LevelMap lm;
    std::string err;
    assert(veer::CustomMapLoader::loadFromFile("android_assets/maps/world1/level1.json", lm, err));

    veer::GameWorld gw;
    gw.loadLevel(lm);

    // 1. River Fall Rule: ZERO Heart damage + return to Last Safe Ground
    int heartsBefore = gw.player().hearts;
    gw.triggerRiverFall();
    assert(gw.player().hearts == heartsBefore);

    // 2. Dadi Amma Side Quest: collect lamp relic -> talk to Dadi Amma -> +5 Coins inside 50-coin economy
    gw.teleportPlayer(5120.0f, 840.0f);
    gw.update(0.016f, {});
    assert(gw.collectedRelicCount() == 1);
    gw.teleportPlayer(6144.0f, 800.0f);
    assert(gw.interact());
    assert(gw.dadiQuestCompleted());
    assert(gw.collectedCoinCount() >= 5);

    // 3. Puzzle 1 (Waterwheel): push crate onto plate + pull lever -> activates lift & grants Bridge Key Gear
    assert(gw.pushOrPullCrate("crate_z3_01", 512.0f));
    gw.teleportPlayer(9664.0f, 864.0f);
    assert(gw.interact());
    assert(gw.puzzle1Solved());
    assert(gw.hasBridgeKeyGear());

    // Collect Prana Shard #1
    gw.teleportPlayer(10496.0f, 384.0f);
    gw.update(0.016f, {});
    assert(gw.collectedShardCount() == 1);

    // 4. Puzzle 2 (3 Sun Pillars): rotate each pillar to target_state (0, 1, 2) -> lowers bridge & reveals Shard #2
    gw.teleportPlayer(12032.0f, 832.0f); gw.interact(); // 2 -> 0
    gw.teleportPlayer(12224.0f, 832.0f); gw.interact(); // 0 -> 1
    gw.teleportPlayer(12416.0f, 832.0f); gw.interact(); // 1 -> 2
    assert(gw.puzzle2Solved());
    assert(gw.bridgeLowered());

    // Collect Prana Shard #2
    gw.teleportPlayer(14208.0f, 864.0f);
    gw.update(0.016f, {});
    assert(gw.collectedShardCount() == 2);

    // 5. Approved Stone Sentinel Behavior:
    //    1st Peace Switch calms Sentinel & it REMAINS CALM until 2nd Peace Switch!
    gw.teleportPlayer(16128.0f, 832.0f);
    assert(gw.interact());
    assert(gw.sentinelState() == veer::SentinelState::Calm);
    // Advance 10 seconds -> must REMAIN Calm!
    for (int i = 0; i < 600; ++i) gw.update(1.0f / 60.0f, {});
    assert(gw.sentinelState() == veer::SentinelState::Calm);

    // 2nd Peace Switch pacifies Sentinel & reveals Prana Shard #3!
    gw.teleportPlayer(17792.0f, 576.0f);
    assert(gw.interact());
    assert(gw.sentinelState() == veer::SentinelState::Pacified);
    gw.teleportPlayer(18176.0f, 864.0f);
    gw.update(0.016f, {});
    assert(gw.collectedShardCount() == 3);

    // 6. Temple Sun Gate -> Level Complete!
    gw.teleportPlayer(18816.0f, 800.0f);
    assert(gw.interact());
    assert(gw.levelCompleted());
    assert(gw.screen() == veer::ScreenState::LevelComplete);

    // 7. SaveSystem Atomic Write + Corruption Recovery from .bak
    const std::string saveFile = "/tmp/veer_test_save.json";
    std::remove(saveFile.c_str());
    std::remove((saveFile + ".bak").c_str());
    auto sd = gw.buildSaveData("hi");
    assert(veer::SaveSystem::saveToFile(saveFile, sd, err));
    assert(veer::SaveSystem::saveToFile(saveFile, sd, err)); // creates .bak
    // Corrupt primary save file intentionally
    {
        std::ofstream corrupt(saveFile, std::ios::trunc);
        corrupt << "{BROKEN_JSON";
    }
    veer::SaveData loaded{};
    bool recovered = false;
    assert(veer::SaveSystem::loadFromFile(saveFile, loaded, recovered, err));
    assert(recovered == true);
    assert(loaded.collectedShards.size() == 3);
    assert(loaded.sentinelPacified == true);
    assert(loaded.questSideLampCompleted == true);
    std::remove(saveFile.c_str());
    std::remove((saveFile + ".bak").c_str());

    std::cout << "[PASS] test_gameplay_simulation (River 0-Heart, Dadi 5-Coin, Puzzles 1&2, Sentinel Calm->Pacify, Temple Exit, Save Recovery)\n";
    return 0;
}
