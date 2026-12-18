#include "gameplay/GameWorld.hpp"

#include <algorithm>
#include <cmath>

namespace veer {

bool GameWorld::intersects(const RectF& a, const RectF& b) {
    return a.x < b.x + b.w && a.x + a.w > b.x && a.y < b.y + b.h && a.y + a.h > b.y;
}

bool GameWorld::loadLevel(const LevelMap& map, const SaveData* restoreSave) {
    map_ = map;
    player_ = PlayerState{};
    player_.x = map_.spawnX;
    player_.y = map_.spawnY - player_.h;
    player_.lastSafeX = player_.x;
    player_.lastSafeY = player_.y;
    checkpointRespawnX_ = player_.x;
    checkpointRespawnY_ = player_.y;

    cameraX_ = 0.0f;
    hasBridgeKeyGear_ = false;
    puzzle1Solved_ = false;
    puzzle2Solved_ = false;
    bridgeLowered_ = false;
    peaceSwitchLeft_ = false;
    peaceSwitchRight_ = false;
    dadiQuestCompleted_ = false;
    mainQuestStarted_ = false;
    levelCompleted_ = false;
    sentinelState_ = SentinelState::Patrol;
    sentinelDir_ = 1.0f;
    waveTimer_ = 0.0f;
    wave_ = EnergyWave{};
    events_.clear();

    if (restoreSave && restoreSave->currentLevelId == map_.levelId) {
        player_.x = restoreSave->playerX;
        player_.y = restoreSave->playerY;
        player_.hearts = std::max(1, restoreSave->energyHearts);
        activeCheckpointId_ = restoreSave->activeCheckpoint;
        mainQuestStarted_ = restoreSave->questMainBridgeStarted;
        dadiQuestCompleted_ = restoreSave->questSideLampCompleted;
        puzzle1Solved_ = restoreSave->puzzle1WaterwheelSolved;
        if (puzzle1Solved_) {
            hasBridgeKeyGear_ = true;
            for (auto& mp : map_.movingPlatforms) mp.active = true;
        }
        puzzle2Solved_ = restoreSave->puzzle2SunPillarsSolved;
        if (puzzle2Solved_) {
            bridgeLowered_ = true;
            for (auto& io : map_.interactives) {
                if (io.type == "drawbridge") io.active = true;
            }
            for (auto& s : map_.shards) {
                if (s.id == "prana_shard_02") s.visible = true;
            }
        }
        peaceSwitchLeft_ = restoreSave->peaceSwitchLeft;
        peaceSwitchRight_ = restoreSave->peaceSwitchRight;
        if (restoreSave->sentinelPacified) {
            sentinelState_ = SentinelState::Pacified;
            for (auto& s : map_.shards) {
                if (s.id == "prana_shard_03") s.visible = true;
            }
        } else if (peaceSwitchLeft_ || peaceSwitchRight_) {
            sentinelState_ = SentinelState::Calm;
        }
        for (auto& c : map_.coins) {
            if (restoreSave->collectedCoins.count(c.id)) c.collected = true;
        }
        for (auto& s : map_.shards) {
            if (restoreSave->collectedShards.count(s.id)) s.collected = true;
        }
        for (auto& r : map_.relics) {
            if (restoreSave->collectedRelics.count(r.id)) r.collected = true;
        }
        for (auto& l : map_.loreScrolls) {
            if (restoreSave->collectedLore.count(l.id)) l.collected = true;
        }
    }
    return true;
}

void GameWorld::update(float dt, const InputState& input) {
    if (screen_ != ScreenState::GameplayHUD || levelCompleted_) return;
    dt = std::min(dt, 0.05f);

    if (player_.invulnTimer > 0.0f) {
        player_.invulnTimer = std::max(0.0f, player_.invulnTimer - dt);
    }

    updateMovingPlatforms(dt);
    updatePhysics(dt, input);
    if (input.interactPressed) {
        interact();
    }
    updateSentinel(dt);
    checkCollectiblesAndCheckpoints();
    checkHazards();

    // Smooth horizontal camera follow with deadzone and world clamping
    const float targetCamX = player_.x - 420.0f;
    cameraX_ += (targetCamX - cameraX_) * std::min(1.0f, dt * 8.0f);
    cameraX_ = std::clamp(cameraX_, 0.0f, std::max(0.0f, map_.widthPx - 1280.0f));
}

void GameWorld::updateMovingPlatforms(float dt) {
    for (auto& mp : map_.movingPlatforms) {
        if (!mp.active) continue;
        float tx = mp.movingToTarget ? mp.targetX : mp.startX;
        float ty = mp.movingToTarget ? mp.targetY : mp.startY;
        float dx = tx - mp.bounds.x;
        float dy = ty - mp.bounds.y;
        float dist = std::hypot(dx, dy);
        if (dist < 2.0f) {
            mp.movingToTarget = !mp.movingToTarget;
        } else {
            float step = mp.speed * dt;
            mp.bounds.x += (dx / dist) * std::min(step, dist);
            mp.bounds.y += (dy / dist) * std::min(step, dist);
        }
    }
}

void GameWorld::updatePhysics(float dt, const InputState& input) {
    constexpr float kRunSpeed = 280.0f;
    constexpr float kGravity = 1350.0f;
    constexpr float kJumpVel = -580.0f;

    // Horizontal input
    if (input.left && !input.right) {
        player_.vx = -kRunSpeed;
        player_.facingRight = false;
    } else if (input.right && !input.left) {
        player_.vx = kRunSpeed;
        player_.facingRight = true;
    } else {
        player_.vx = 0.0f;
    }

    // Ladder check
    RectF pBox{player_.x, player_.y, player_.w, player_.h};
    player_.onLadder = false;
    for (const auto& lad : map_.ladders) {
        if (intersects(pBox, lad) && (input.up || input.down)) {
            player_.onLadder = true;
            player_.vy = input.up ? -200.0f : 200.0f;
            player_.anim = HeroAnim::Climb;
            break;
        }
    }

    // Coyote time & jump buffer (100ms each)
    if (player_.onGround) {
        player_.coyoteTimer = 0.10f;
    } else {
        player_.coyoteTimer = std::max(0.0f, player_.coyoteTimer - dt);
    }
    if (input.jumpPressed) {
        player_.jumpBufferTimer = 0.10f;
    } else {
        player_.jumpBufferTimer = std::max(0.0f, player_.jumpBufferTimer - dt);
    }

    if (player_.jumpBufferTimer > 0.0f && player_.coyoteTimer > 0.0f) {
        player_.vy = kJumpVel;
        player_.onGround = false;
        player_.coyoteTimer = 0.0f;
        player_.jumpBufferTimer = 0.0f;
        player_.anim = HeroAnim::Jump;
        events_.push_back("sfx_jump");
    }

    if (!player_.onLadder) {
        player_.vy = std::min(900.0f, player_.vy + kGravity * dt);
    }

    // Move X & resolve static solids
    player_.x = std::clamp(player_.x + player_.vx * dt, 0.0f, map_.widthPx - player_.w);
    pBox = {player_.x, player_.y, player_.w, player_.h};
    for (const auto& s : map_.staticSolids) {
        if (intersects(pBox, s)) {
            if (player_.vx > 0.0f) player_.x = s.x - player_.w;
            else if (player_.vx < 0.0f) player_.x = s.x + s.w;
            pBox.x = player_.x;
        }
    }

    // Move Y & resolve solids + lowered drawbridge + one-way platforms + moving platforms
    bool wasOnGround = player_.onGround;
    float prevBottom = player_.y + player_.h;
    player_.y += player_.vy * dt;
    player_.onGround = false;
    pBox = {player_.x, player_.y, player_.w, player_.h};

    auto landOn = [&](const RectF& surf) {
        if (intersects(pBox, surf) && player_.vy >= 0.0f && prevBottom <= surf.y + 18.0f) {
            player_.y = surf.y - player_.h;
            player_.vy = 0.0f;
            player_.onGround = true;
            pBox.y = player_.y;
        }
    };

    for (const auto& s : map_.staticSolids) landOn(s);
    for (const auto& ow : map_.oneWayPlatforms) landOn(ow);
    for (const auto& mp : map_.movingPlatforms) landOn(mp.bounds);
    for (const auto& io : map_.interactives) {
        if (io.type == "drawbridge" && io.active) landOn(io.bounds);
    }

    if (player_.onGround) {
        // Record safe ground away from river
        if (player_.x < 12720.0f || player_.x > 14740.0f) {
            player_.lastSafeX = player_.x;
            player_.lastSafeY = player_.y;
        }
        if (!wasOnGround) {
            player_.anim = HeroAnim::Land;
            events_.push_back("sfx_land");
        } else if (std::fabs(player_.vx) > 10.0f) {
            player_.anim = HeroAnim::Run;
        } else {
            player_.anim = HeroAnim::Idle;
        }
    } else if (!player_.onLadder) {
        player_.anim = (player_.vy < 0.0f) ? HeroAnim::Jump : HeroAnim::Fall;
    }
}

void GameWorld::updateSentinel(float dt) {
    if (!map_.hasSentinel || sentinelState_ == SentinelState::Pacified) return;

    // Approved rule: First Peace Switch calms Sentinel, and Sentinel REMAINS CALM until 2nd Peace Switch!
    if (sentinelState_ == SentinelState::Calm) {
        wave_.active = false;
        return;
    }

    // Patrol & Energy Wave
    map_.sentinel.x += sentinelDir_ * map_.sentinel.speed * dt;
    if (map_.sentinel.x >= map_.sentinel.patrolMaxX) {
        map_.sentinel.x = map_.sentinel.patrolMaxX;
        sentinelDir_ = -1.0f;
    } else if (map_.sentinel.x <= map_.sentinel.patrolMinX) {
        map_.sentinel.x = map_.sentinel.patrolMinX;
        sentinelDir_ = 1.0f;
    }

    waveTimer_ += dt;
    if (waveTimer_ >= map_.sentinel.waveInterval - map_.sentinel.waveTelegraph &&
        waveTimer_ < map_.sentinel.waveInterval) {
        sentinelState_ = SentinelState::Telegraph;
    } else if (waveTimer_ >= map_.sentinel.waveInterval) {
        waveTimer_ = 0.0f;
        sentinelState_ = SentinelState::Patrol;
        wave_.active = true;
        wave_.x = map_.sentinel.x - 32.0f;
        wave_.y = 912.0f;
        wave_.vx = -260.0f;
    }

    if (wave_.active) {
        wave_.x += wave_.vx * dt;
        if (wave_.x < 15360.0f) wave_.active = false;
        RectF pBox{player_.x, player_.y, player_.w, player_.h};
        RectF wBox{wave_.x, wave_.y, wave_.w, wave_.h};
        if (intersects(pBox, wBox)) {
            applyDamage(map_.sentinel.waveDamage);
            wave_.active = false;
        }
    }
}

bool GameWorld::pushOrPullCrate(const std::string& crateId, float dx) {
    for (auto& io : map_.interactives) {
        if (io.id == crateId && io.type == "push_pull_crate") {
            io.bounds.x = std::clamp(io.bounds.x + dx, 7040.0f, 11400.0f);
            player_.anim = (dx >= 0.0f) ? HeroAnim::Push : HeroAnim::Pull;
            events_.push_back("sfx_crate_slide");
            evaluateWaterwheelPuzzle();
            return true;
        }
    }
    return false;
}

void GameWorld::evaluateWaterwheelPuzzle() {
    InteractiveDef* crate = nullptr;
    InteractiveDef* plate = nullptr;
    InteractiveDef* lever = nullptr;
    for (auto& io : map_.interactives) {
        if (io.id == "crate_z3_01") crate = &io;
        if (io.id == "plate_z3_01") plate = &io;
        if (io.id == "lever_z3_01") lever = &io;
    }
    if (crate && plate) {
        plate->active = intersects(crate->bounds, plate->bounds);
    }
    if (!puzzle1Solved_ && plate && lever && plate->active && lever->active) {
        puzzle1Solved_ = true;
        hasBridgeKeyGear_ = true;
        for (auto& mp : map_.movingPlatforms) {
            if (mp.id == "lift_z3_01") mp.active = true;
        }
        player_.anim = HeroAnim::PuzzleSuccess;
        events_.push_back("sfx_bridge_mechanism");
        events_.push_back("puzzle_1_solved");
    }
}

void GameWorld::evaluateSunPillarPuzzle() {
    if (puzzle2Solved_ || !hasBridgeKeyGear_) return;
    int matched = 0;
    for (const auto& io : map_.interactives) {
        if (io.type == "sun_pillar" && io.state == io.targetState) {
            matched++;
        }
    }
    if (matched == 3) {
        puzzle2Solved_ = true;
        bridgeLowered_ = true;
        for (auto& io : map_.interactives) {
            if (io.type == "drawbridge") io.active = true;
        }
        for (auto& s : map_.shards) {
            if (s.id == "prana_shard_02") s.visible = true;
        }
        player_.anim = HeroAnim::PuzzleSuccess;
        events_.push_back("sfx_bridge_mechanism");
        events_.push_back("puzzle_2_solved");
    }
}

bool GameWorld::interact() {
    RectF reach{player_.x - 64.0f, player_.y - 32.0f, player_.w + 128.0f, player_.h + 64.0f};

    // 1. Check NPCs (Mukhiya Baba Main Quest & Dadi Amma 5-Coin Side Quest)
    for (const auto& npc : map_.npcs) {
        RectF nBox{npc.x - 48.0f, npc.y - 48.0f, 160.0f, 160.0f};
        if (intersects(reach, nBox)) {
            player_.anim = HeroAnim::Interact;
            if (npc.id == "npc_mukhiya_baba") {
                mainQuestStarted_ = true;
                events_.push_back("npc_mukhiya_talk");
                return true;
            }
            if (npc.id == "npc_dadi_amma") {
                bool hasLamp = false;
                for (const auto& r : map_.relics) {
                    if (r.id == "relic_z2_lamp" && r.collected) hasLamp = true;
                }
                if (hasLamp && !dadiQuestCompleted_) {
                    dadiQuestCompleted_ = true;
                    // Grant exact 5 Side Quest coins inside the 50-coin economy
                    for (auto& c : map_.coins) {
                        if (c.category == "side_quest_dadi") {
                            c.visible = true;
                            c.collected = true;
                        }
                    }
                    events_.push_back("sfx_coin_pickup");
                    events_.push_back("dadi_quest_completed_5_coins");
                } else {
                    events_.push_back("npc_dadi_clue");
                }
                return true;
            }
        }
    }

    // 2. Check Interactive Objects (Lever, Sun Pillars, 2 Peace Switches, Temple Gate)
    for (auto& io : map_.interactives) {
        if (!intersects(reach, io.bounds)) continue;
        player_.anim = HeroAnim::Interact;

        if (io.type == "lever") {
            io.active = true;
            events_.push_back("sfx_lever_switch");
            evaluateWaterwheelPuzzle();
            return true;
        }
        if (io.type == "sun_pillar") {
            io.state = (io.state + 1) % 3;
            events_.push_back("sfx_pillar_rotate");
            evaluateSunPillarPuzzle();
            return true;
        }
        if (io.type == "peace_switch") {
            if (!io.active) {
                io.active = true;
                if (io.id == "peace_switch_left") peaceSwitchLeft_ = true;
                if (io.id == "peace_switch_right") peaceSwitchRight_ = true;
                events_.push_back("sfx_lever_switch");

                if (peaceSwitchLeft_ && peaceSwitchRight_) {
                    // 2nd switch pacifies Stone Sentinel and reveals 3rd Prana Shard!
                    sentinelState_ = SentinelState::Pacified;
                    wave_.active = false;
                    for (auto& s : map_.shards) {
                        if (s.id == "prana_shard_03") s.visible = true;
                    }
                    events_.push_back("sentinel_pacified_shard3_revealed");
                } else {
                    // 1st switch calms Stone Sentinel until 2nd switch is activated!
                    sentinelState_ = SentinelState::Calm;
                    wave_.active = false;
                    events_.push_back("sentinel_calmed");
                }
            }
            return true;
        }
        if (io.type == "temple_gate") {
            if (collectedShardCount() >= 3) {
                io.active = true;
                levelCompleted_ = true;
                player_.anim = HeroAnim::Victory;
                screen_ = ScreenState::LevelComplete;
                events_.push_back("sfx_victory_gate");
                events_.push_back("level_complete");
                return true;
            }
        }
    }
    return false;
}

void GameWorld::checkCollectiblesAndCheckpoints() {
    RectF pBox{player_.x, player_.y, player_.w, player_.h};

    for (auto& c : map_.coins) {
        if (c.visible && !c.collected && intersects(pBox, {c.x, c.y, 48.0f, 48.0f})) {
            c.collected = true;
            events_.push_back("sfx_coin_pickup");
        }
    }
    for (auto& s : map_.shards) {
        if (s.visible && !s.collected && intersects(pBox, {s.x, s.y, 64.0f, 64.0f})) {
            s.collected = true;
            events_.push_back("sfx_shard_relic_pickup");
        }
    }
    for (auto& r : map_.relics) {
        if (r.visible && !r.collected && intersects(pBox, {r.x, r.y, 64.0f, 64.0f})) {
            r.collected = true;
            events_.push_back("sfx_shard_relic_pickup");
        }
    }
    for (auto& l : map_.loreScrolls) {
        if (l.visible && !l.collected && intersects(pBox, {l.x, l.y, 64.0f, 64.0f})) {
            l.collected = true;
            events_.push_back("sfx_shard_relic_pickup");
        }
    }
    for (auto& cp : map_.checkpoints) {
        if (!cp.lit && intersects(pBox, {cp.x, cp.y, 64.0f, 96.0f})) {
            cp.lit = true;
            activeCheckpointId_ = cp.id;
            checkpointRespawnX_ = cp.respawnX;
            checkpointRespawnY_ = cp.respawnY - player_.h;
            events_.push_back("sfx_checkpoint_bell");
        }
    }
}

void GameWorld::triggerRiverFall() {
    // Approved River Fall Rule: ZERO Heart damage, splash, return to Last Safe Ground
    player_.x = player_.lastSafeX;
    player_.y = player_.lastSafeY;
    player_.vx = 0.0f;
    player_.vy = 0.0f;
    events_.push_back("sfx_water_splash");
    events_.push_back("river_fall_safe_return_no_heart_loss");
}

void GameWorld::applyDamage(int hearts) {
    if (hearts <= 0 || player_.invulnTimer > 0.0f) return;
    player_.hearts = std::max(0, player_.hearts - hearts);
    player_.invulnTimer = 1.5f;
    player_.anim = HeroAnim::Hurt;
    events_.push_back("sfx_hurt_wave");
    if (player_.hearts <= 0) {
        player_.anim = HeroAnim::Death;
        respawnAtCheckpoint();
    }
}

void GameWorld::respawnAtCheckpoint() {
    player_.hearts = 3;
    player_.x = checkpointRespawnX_;
    player_.y = checkpointRespawnY_;
    player_.vx = 0.0f;
    player_.vy = 0.0f;
    // Reset peace switches only if Sentinel was not yet pacified
    if (sentinelState_ != SentinelState::Pacified) {
        peaceSwitchLeft_ = false;
        peaceSwitchRight_ = false;
        sentinelState_ = SentinelState::Patrol;
        for (auto& io : map_.interactives) {
            if (io.type == "peace_switch") io.active = false;
        }
    }
    events_.push_back("respawn_at_checkpoint");
}

void GameWorld::checkHazards() {
    RectF pBox{player_.x, player_.y, player_.w, player_.h};
    for (const auto& h : map_.hazards) {
        if (!intersects(pBox, h.bounds)) continue;
        if (h.type == "river_safe_reset") {
            triggerRiverFall();
        } else if (h.damageHearts > 0) {
            applyDamage(h.damageHearts);
        }
    }
}

int GameWorld::collectedCoinCount() const {
    int n = 0;
    for (const auto& c : map_.coins) if (c.collected) n++;
    return n;
}

int GameWorld::collectedShardCount() const {
    int n = 0;
    for (const auto& s : map_.shards) if (s.collected) n++;
    return n;
}

int GameWorld::collectedRelicCount() const {
    int n = 0;
    for (const auto& r : map_.relics) if (r.collected) n++;
    return n;
}

int GameWorld::collectedLoreCount() const {
    int n = 0;
    for (const auto& l : map_.loreScrolls) if (l.collected) n++;
    return n;
}

SaveData GameWorld::buildSaveData(const std::string& lang) const {
    SaveData d;
    d.language = lang;
    d.currentWorldId = map_.worldId;
    d.currentLevelId = map_.levelId;
    d.playerX = player_.x;
    d.playerY = player_.y;
    d.activeCheckpoint = activeCheckpointId_;
    d.energyHearts = player_.hearts;
    for (const auto& c : map_.coins) if (c.collected) d.collectedCoins.insert(c.id);
    for (const auto& s : map_.shards) if (s.collected) d.collectedShards.insert(s.id);
    for (const auto& r : map_.relics) if (r.collected) d.collectedRelics.insert(r.id);
    for (const auto& l : map_.loreScrolls) if (l.collected) d.collectedLore.insert(l.id);
    d.questMainBridgeStarted = mainQuestStarted_;
    d.questSideLampCompleted = dadiQuestCompleted_;
    d.puzzle1WaterwheelSolved = puzzle1Solved_;
    d.puzzle2SunPillarsSolved = puzzle2Solved_;
    d.peaceSwitchLeft = peaceSwitchLeft_;
    d.peaceSwitchRight = peaceSwitchRight_;
    d.sentinelPacified = (sentinelState_ == SentinelState::Pacified);
    if (levelCompleted_) d.completedLevels.insert(map_.levelId);
    return d;
}

} // namespace veer
