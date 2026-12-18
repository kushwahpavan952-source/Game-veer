#include "world/CustomMapLoader.hpp"
#include <cassert>
#include <iostream>
#include <string>

int main() {
    int loaded = 0;
    for (int w = 1; w <= 5; ++w) {
        for (int l = 1; l <= 5; ++l) {
            std::string path = "android_assets/maps/world" + std::to_string(w) + "/level" + std::to_string(l) + ".json";
            veer::LevelMap m;
            std::string err;
            if (!veer::CustomMapLoader::loadFromFile(path, m, err)) {
                std::cerr << "FAILED " << path << ": " << err << "\n";
                return 1;
            }
            assert(m.schemaVersion == "1.0");
            assert(m.coins.size() == 50);
            int mainCoins = 0, optCoins = 0, dadiCoins = 0;
            for (const auto& c : m.coins) {
                if (c.category == "main") mainCoins++;
                else if (c.category == "optional") optCoins++;
                else if (c.category == "side_quest_dadi") dadiCoins++;
            }
            assert(mainCoins == 35);
            assert(optCoins + dadiCoins == 15);
            assert(dadiCoins == 5);
            assert(m.shards.size() == 3);
            assert(m.relics.size() == 2);
            assert(m.loreScrolls.size() == 2);
            assert(m.checkpoints.size() == 3);
            assert(m.hasSentinel);
            loaded++;
        }
    }
    assert(loaded == 25);
    std::cout << "[PASS] test_all_25_levels (All 5 Worlds x 5 Levels = 25/25 Custom JSON maps validated)\n";
    return 0;
}
