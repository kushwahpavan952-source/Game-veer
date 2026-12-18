#pragma once

#include "core/SaveSystem.hpp"
#include "world/CustomMapLoader.hpp"

#include <string>
#include <vector>

namespace veer {

enum class HeroAnim {
    Idle, Walk, Run, Jump, Fall, Land, Climb,
    Push, Pull, Interact, PuzzleSuccess, Hurt, Death, Victory
};

enum class SentinelState { Patrol, Telegraph, Calm, Pacified };

enum class ScreenState {
    Splash, MainMenu, ContinueGame, NewGame, WorldSelect, LevelSelect,
    GameplayHUD, PauseMenu, Settings, LanguageSelect, SaveLoadFeedback,
    LevelComplete, GameOver, Credits
};

struct InputState {
    bool left = false;
    bool right = false;
    bool up = false;
    bool down = false;
    bool jumpPressed = false;
    bool interactPressed = false;
};

struct PlayerState {
    float x = 320.0f;
    float y = 896.0f;
    float vx = 0.0f;
    float vy = 0.0f;
    float w = 48.0f;
    float h = 96.0f;
    bool facingRight = true;
    bool onGround = false;
    bool onLadder = false;
    float coyoteTimer = 0.0f;
    float jumpBufferTimer = 0.0f;
    float invulnTimer = 0.0f;
    int hearts = 3;
    float lastSafeX = 320.0f;
    float lastSafeY = 896.0f;
    HeroAnim anim = HeroAnim::Idle;
};

struct EnergyWave {
    float x = 0.0f;
    float y = 0.0f;
    float vx = -260.0f;
    float w = 64.0f;
    float h = 48.0f;
    bool active = false;
};

class GameWorld {
public:
    bool loadLevel(const LevelMap& map, const SaveData* restoreSave = nullptr);
    void update(float dt, const InputState& input);

    // Explicit gameplay actions (used by both touch controls & automated tests)
    bool interact();
    bool pushOrPullCrate(const std::string& crateId, float dx);
    void triggerRiverFall();
    void applyDamage(int hearts);

    const LevelMap& map() const { return map_; }
    const PlayerState& player() const { return player_; }
    SentinelState sentinelState() const { return sentinelState_; }
    const EnergyWave& activeWave() const { return wave_; }
    ScreenState screen() const { return screen_; }
    void setScreen(ScreenState s) { screen_ = s; }

    float cameraX() const { return cameraX_; }
    bool hasBridgeKeyGear() const { return hasBridgeKeyGear_; }
    bool puzzle1Solved() const { return puzzle1Solved_; }
    bool puzzle2Solved() const { return puzzle2Solved_; }
    bool bridgeLowered() const { return bridgeLowered_; }
    bool peaceSwitchLeftActive() const { return peaceSwitchLeft_; }
    bool peaceSwitchRightActive() const { return peaceSwitchRight_; }
    bool dadiQuestCompleted() const { return dadiQuestCompleted_; }
    bool levelCompleted() const { return levelCompleted_; }

    int collectedCoinCount() const;
    int collectedShardCount() const;
    int collectedRelicCount() const;
    int collectedLoreCount() const;

    SaveData buildSaveData(const std::string& lang = "hi") const;
    const std::vector<std::string>& recentEvents() const { return events_; }
    void clearEvents() { events_.clear(); }

    // Direct position helper for simulation/testing
    void teleportPlayer(float x, float y) { player_.x = x; player_.y = y; }

private:
    static bool intersects(const RectF& a, const RectF& b);
    void updatePhysics(float dt, const InputState& input);
    void updateMovingPlatforms(float dt);
    void updateSentinel(float dt);
    void checkCollectiblesAndCheckpoints();
    void checkHazards();
    void evaluateWaterwheelPuzzle();
    void evaluateSunPillarPuzzle();
    void respawnAtCheckpoint();

    LevelMap map_{};
    PlayerState player_{};
    ScreenState screen_ = ScreenState::GameplayHUD;

    float cameraX_ = 0.0f;
    bool hasBridgeKeyGear_ = false;
    bool puzzle1Solved_ = false;
    bool puzzle2Solved_ = false;
    bool bridgeLowered_ = false;
    bool peaceSwitchLeft_ = false;
    bool peaceSwitchRight_ = false;
    bool dadiQuestCompleted_ = false;
    bool mainQuestStarted_ = false;
    bool levelCompleted_ = false;

    SentinelState sentinelState_ = SentinelState::Patrol;
    float sentinelDir_ = 1.0f;
    float waveTimer_ = 0.0f;
    EnergyWave wave_{};

    std::string activeCheckpointId_;
    float checkpointRespawnX_ = 320.0f;
    float checkpointRespawnY_ = 896.0f;
    std::vector<std::string> events_;
};

} // namespace veer
