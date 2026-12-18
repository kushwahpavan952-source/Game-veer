#include <SDL.h>
#include <SDL_image.h>
#include <SDL_mixer.h>
#include <SDL_ttf.h>

#include "core/DisplayLayout.hpp"
#include "core/Localization.hpp"
#include "core/SaveSystem.hpp"
#include "gameplay/GameWorld.hpp"
#include "world/CustomMapLoader.hpp"

#include <cstdio>
#include <map>
#include <string>

#ifdef __ANDROID__
#include <jni.h>
static veer::SafeInsetsPx queryAndroidSafeInsets() {
    veer::SafeInsetsPx insets{};
    JNIEnv* env = static_cast<JNIEnv*>(SDL_AndroidGetJNIEnv());
    jobject activity = static_cast<jobject>(SDL_AndroidGetActivity());
    if (!env || !activity) return insets;
    jclass cls = env->GetObjectClass(activity);
    if (cls) {
        jmethodID mid = env->GetMethodID(cls, "getSafeInsetsPx", "()[I");
        if (mid) {
            auto arr = static_cast<jintArray>(env->CallObjectMethod(activity, mid));
            if (arr && env->GetArrayLength(arr) >= 4) {
                jint vals[4] = {0, 0, 0, 0};
                env->GetIntArrayRegion(arr, 0, 4, vals);
                insets = {vals[0], vals[1], vals[2], vals[3]};
            }
            if (arr) env->DeleteLocalRef(arr);
        }
        env->DeleteLocalRef(cls);
    }
    env->DeleteLocalRef(activity);
    return insets;
}
#else
static veer::SafeInsetsPx queryAndroidSafeInsets() { return {}; }
#endif

static std::string readSdlAsset(const std::string& relPath) {
    SDL_RWops* rw = SDL_RWFromFile(relPath.c_str(), "rb");
    if (!rw) return {};
    Sint64 sz = SDL_RWsize(rw);
    if (sz <= 0) {
        SDL_RWclose(rw);
        return {};
    }
    std::string buf(static_cast<size_t>(sz), '\0');
    SDL_RWread(rw, buf.data(), 1, static_cast<size_t>(sz));
    SDL_RWclose(rw);
    return buf;
}

static bool pointInRect(float px, float py, const veer::LogicalRect& r) {
    return px >= r.x && px <= r.x + r.w && py >= r.y && py <= r.y + r.h;
}

static void drawText(SDL_Renderer* renderer, TTF_Font* font, const std::string& text,
                     float x, float y, SDL_Color color) {
    if (!font || text.empty()) return;
    SDL_Surface* s = TTF_RenderUTF8_Blended(font, text.c_str(), color);
    if (!s) return;
    SDL_Texture* t = SDL_CreateTextureFromSurface(renderer, s);
    SDL_FRect dst{x, y, static_cast<float>(s->w), static_cast<float>(s->h)};
    SDL_FreeSurface(s);
    if (t) {
        SDL_RenderCopyF(renderer, t, nullptr, &dst);
        SDL_DestroyTexture(t);
    }
}

struct LifecycleCtx {
    bool running = true;
    bool paused = false;
};

static int SDLCALL onAndroidLifecycle(void* ud, SDL_Event* e) {
    auto* ctx = static_cast<LifecycleCtx*>(ud);
    if (!ctx || !e) return 1;
    if (e->type == SDL_APP_TERMINATING) {
        ctx->running = false;
        return 0;
    }
    if (e->type == SDL_APP_WILLENTERBACKGROUND) {
        ctx->paused = true;
        Mix_PauseMusic();
        Mix_Pause(-1);
        return 0;
    }
    if (e->type == SDL_APP_DIDENTERFOREGROUND) {
        ctx->paused = false;
        Mix_ResumeMusic();
        Mix_Resume(-1);
        return 0;
    }
    return 1;
}

int main(int /*argc*/, char* /*argv*/[]) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS) != 0) return 1;
    IMG_Init(IMG_INIT_PNG);
    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 1024);
    TTF_Init();

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");

    SDL_Window* window = SDL_CreateWindow("VEER: GUARDIAN OF INDIA",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    LifecycleCtx life{};
    SDL_SetEventFilter(onAndroidLifecycle, &life);

    TTF_Font* fontBold = TTF_OpenFont("assets/fonts/NotoSansDevanagari-Bold.ttf", 30);
    TTF_Font* fontReg = TTF_OpenFont("assets/fonts/NotoSansDevanagari-Regular.ttf", 22);
    if (fontBold) TTF_SetFontScriptName(fontBold, "Deva");
    if (fontReg) TTF_SetFontScriptName(fontReg, "Deva");

    veer::Localization loc;
    std::string err;
    loc.loadFromJsonStrings(
        readSdlAsset("assets/localization/hi.json"),
        readSdlAsset("assets/localization/en.json"),
        err);

    // Load offline save from Android private app storage
    char* pref = SDL_GetPrefPath("VeerStudio", "VeerGuardianOfIndia");
    const std::string savePath = std::string(pref ? pref : "") + "save_slot_1.json";
    if (pref) SDL_free(pref);
    veer::SaveData saveData{};
    bool recovered = false;
    veer::SaveSystem::loadFromFile(savePath, saveData, recovered, err);
    if (saveData.language == "en") loc.setLanguage(veer::Language::English);

    int activeWorld = 1;
    int activeLevel = 1;
    veer::GameWorld world;
    auto loadWorldLevel = [&](int w, int l, const veer::SaveData* restore) {
        activeWorld = w;
        activeLevel = l;
        std::string mapPath = "maps/world" + std::to_string(w) + "/level" + std::to_string(l) + ".json";
        veer::LevelMap lm;
        std::string lerr;
        if (veer::CustomMapLoader::loadFromJsonString(readSdlAsset(mapPath), lm, lerr)) {
            world.loadLevel(lm, restore);
        }
    };
    loadWorldLevel(1, 1, &saveData);
    world.setScreen(veer::ScreenState::MainMenu);

    // Load World 1 BGM & core SFX
    Mix_Music* bgm = Mix_LoadMUS("audio/bgm/bgm_world1_village.ogg");
    if (bgm) Mix_PlayMusic(bgm, -1);
    std::map<std::string, Mix_Chunk*> sfxMap;
    const char* sfxNames[] = {
        "sfx_jump", "sfx_land", "sfx_coin_pickup", "sfx_shard_relic_pickup",
        "sfx_crate_slide", "sfx_lever_switch", "sfx_pillar_rotate", "sfx_bridge_mechanism",
        "sfx_water_splash", "sfx_checkpoint_bell", "sfx_hurt_wave", "sfx_victory_gate"
    };
    for (const char* n : sfxNames) {
        sfxMap[n] = Mix_LoadWAV((std::string("audio/sfx/") + n + ".wav").c_str());
    }

    Uint64 prev = SDL_GetPerformanceCounter();
    const double freq = static_cast<double>(SDL_GetPerformanceFrequency());
    double accumulator = 0.0;
    constexpr double kFixedDt = 1.0 / 60.0;
    std::map<SDL_FingerID, SDL_FPoint> activeFingers;

    while (life.running) {
        int physW = 1280, physH = 720;
        SDL_GetRendererOutputSize(renderer, &physW, &physH);
        const auto vm = veer::DisplayLayout::compute(physW, physH, queryAndroidSafeInsets());

        veer::InputState input{};
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) life.running = false;
            else if (ev.type == SDL_FINGERDOWN || ev.type == SDL_FINGERMOTION) {
                float lx = ev.tfinger.x * vm.logicalWidth;
                float ly = ev.tfinger.y * vm.logicalHeight;
                activeFingers[ev.tfinger.fingerId] = {lx, ly};
                if (ev.type == SDL_FINGERDOWN) {
                    if (world.screen() == veer::ScreenState::MainMenu) {
                        world.setScreen(veer::ScreenState::GameplayHUD);
                    } else if (world.screen() == veer::ScreenState::GameplayHUD) {
                        if (pointInRect(lx, ly, vm.controls.btnJump)) input.jumpPressed = true;
                        if (pointInRect(lx, ly, vm.controls.btnInteract)) input.interactPressed = true;
                        if (pointInRect(lx, ly, vm.controls.btnPause)) world.setScreen(veer::ScreenState::PauseMenu);
                        if (pointInRect(lx, ly, vm.controls.btnHint)) loc.toggleLanguage();
                    } else if (world.screen() == veer::ScreenState::PauseMenu) {
                        world.setScreen(veer::ScreenState::GameplayHUD);
                    } else if (world.screen() == veer::ScreenState::LevelComplete) {
                        int nextL = (activeLevel % 5) + 1;
                        int nextW = (nextL == 1) ? std::min(5, activeWorld + 1) : activeWorld;
                        loadWorldLevel(nextW, nextL, nullptr);
                        world.setScreen(veer::ScreenState::GameplayHUD);
                    }
                }
            } else if (ev.type == SDL_FINGERUP) {
                activeFingers.erase(ev.tfinger.fingerId);
            } else if (ev.type == SDL_KEYDOWN) {
                if (ev.key.keysym.sym == SDLK_AC_BACK || ev.key.keysym.sym == SDLK_ESCAPE) {
                    if (world.screen() == veer::ScreenState::GameplayHUD) world.setScreen(veer::ScreenState::PauseMenu);
                    else life.running = false;
                } else if (ev.key.keysym.sym == SDLK_SPACE) input.jumpPressed = true;
                else if (ev.key.keysym.sym == SDLK_e) input.interactPressed = true;
                else if (ev.key.keysym.sym == SDLK_l) loc.toggleLanguage();
                else if (ev.key.keysym.sym == SDLK_RETURN && world.screen() == veer::ScreenState::MainMenu) {
                    world.setScreen(veer::ScreenState::GameplayHUD);
                }
            }
        }

        if (life.paused) {
            SDL_Delay(50);
            prev = SDL_GetPerformanceCounter();
            continue;
        }

        for (const auto& f : activeFingers) {
            if (pointInRect(f.second.x, f.second.y, vm.controls.btnLeft)) input.left = true;
            if (pointInRect(f.second.x, f.second.y, vm.controls.btnRight)) input.right = true;
        }
        const Uint8* keys = SDL_GetKeyboardState(nullptr);
        if (keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A]) input.left = true;
        if (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D]) input.right = true;
        if (keys[SDL_SCANCODE_UP] || keys[SDL_SCANCODE_W]) input.up = true;
        if (keys[SDL_SCANCODE_DOWN] || keys[SDL_SCANCODE_S]) input.down = true;

        const Uint64 now = SDL_GetPerformanceCounter();
        accumulator += std::min(0.05, static_cast<double>(now - prev) / freq);
        prev = now;
        while (accumulator >= kFixedDt) {
            world.update(static_cast<float>(kFixedDt), input);
            input.jumpPressed = false;
            input.interactPressed = false;
            accumulator -= kFixedDt;
        }

        for (const auto& evName : world.recentEvents()) {
            auto it = sfxMap.find(evName);
            if (it != sfxMap.end() && it->second) Mix_PlayChannel(-1, it->second, 0);
            if (evName == "sfx_checkpoint_bell" || evName == "level_complete" || evName == "puzzle_1_solved" || evName == "puzzle_2_solved") {
                std::string serr;
                veer::SaveSystem::saveToFile(savePath, world.buildSaveData(loc.language() == veer::Language::Hindi ? "hi" : "en"), serr);
            }
        }
        world.clearEvents();

        SDL_RenderSetScale(renderer, vm.scale, vm.scale);
        SDL_SetRenderDrawColor(renderer, 34, 96, 168, 255);
        SDL_RenderClear(renderer);

        const SDL_Color gold{255, 224, 96, 255};
        const SDL_Color white{248, 248, 255, 255};

        if (world.screen() == veer::ScreenState::MainMenu) {
            drawText(renderer, fontBold, loc.tr("game.title"), vm.safeArea.x + 80.0f, 120.0f, gold);
            drawText(renderer, fontReg, loc.tr("devanagari.sentence"), vm.safeArea.x + 80.0f, 200.0f, white);
            drawText(renderer, fontBold, loc.tr("menu.new_game") + " / " + loc.tr("menu.continue") + " (Tap)", vm.safeArea.x + 80.0f, 320.0f, gold);
            drawText(renderer, fontReg, loc.tr("devanagari.word1") + " | " + loc.tr("devanagari.word2") + " | " + loc.tr("devanagari.word3") + " | " + loc.tr("devanagari.word4"), vm.safeArea.x + 80.0f, 420.0f, white);
        } else {
            const float camX = world.cameraX();
            // Ground & Platforms
            SDL_SetRenderDrawColor(renderer, 146, 94, 52, 255);
            for (const auto& s : world.map().staticSolids) {
                SDL_FRect r{s.x - camX, s.y - 360.0f, s.w, s.h};
                SDL_RenderFillRectF(renderer, &r);
            }
            SDL_SetRenderDrawColor(renderer, 238, 126, 38, 255);
            SDL_FRect pr{world.player().x - camX, world.player().y - 360.0f, world.player().w, world.player().h};
            SDL_RenderFillRectF(renderer, &pr);

            // HUD inside Safe Area
            std::string hud = "HP: " + std::to_string(world.player().hearts) + "/3   " +
                              loc.tr("hud.coins") + ": " + std::to_string(world.collectedCoinCount()) + "/50   " +
                              loc.tr("hud.shards") + ": " + std::to_string(world.collectedShardCount()) + "/3";
            drawText(renderer, fontReg, hud, vm.safeArea.x + 16.0f, vm.safeArea.y + 8.0f, gold);

            // Fixed Touch Controls Overlay
            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            auto drawBtn = [&](const veer::LogicalRect& r, const char* lbl) {
                SDL_SetRenderDrawColor(renderer, 20, 30, 50, 160);
                SDL_FRect fr{r.x, r.y, r.w, r.h};
                SDL_RenderFillRectF(renderer, &fr);
                SDL_SetRenderDrawColor(renderer, 255, 220, 100, 220);
                SDL_RenderDrawRectF(renderer, &fr);
                drawText(renderer, fontReg, lbl, r.x + 18.0f, r.y + 34.0f, white);
            };
            drawBtn(vm.controls.btnLeft, "<");
            drawBtn(vm.controls.btnRight, ">");
            drawBtn(vm.controls.btnJump, "JUMP");
            drawBtn(vm.controls.btnInteract, "ACT");
            drawBtn(vm.controls.btnPause, "II");
            drawBtn(vm.controls.btnHint, "HI/EN");

            if (world.screen() == veer::ScreenState::LevelComplete) {
                drawText(renderer, fontBold, loc.tr("menu.level_complete"), vm.safeArea.x + 260.0f, 260.0f, gold);
            }
        }
        SDL_RenderPresent(renderer);
    }

    for (auto& kv : sfxMap) if (kv.second) Mix_FreeChunk(kv.second);
    if (bgm) Mix_FreeMusic(bgm);
    if (fontBold) TTF_CloseFont(fontBold);
    if (fontReg) TTF_CloseFont(fontReg);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    Mix_CloseAudio();
    IMG_Quit();
    SDL_Quit();
    return 0;
}
