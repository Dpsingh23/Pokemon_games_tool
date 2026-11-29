#pragma once
#include <raylib.h>
#include <string>
#include <unordered_map>
#include <vector>
#include "brain.h"

enum AppScreen {
    SCREEN_MAIN_MENU,
    SCREEN_POKEDEX,
    SCREEN_MOVES,
    SCREEN_MOVESET_CALC,
    SCREEN_PARTY_CALC,
    SCREEN_AUTOPILOT
};

struct MenuButton {
    const char* id;
    const char* label;
    float hitX, hitY, hitW, hitH, hitRadius;
    float drawX, drawY, drawW, drawH;
    AppScreen targetScreen;
};

// 🖼️ Lazy-loads Pokémon sprites ONLY when they scroll into view
struct SpriteCache {
    std::unordered_map<int, Texture2D> textures;

    Texture2D Get(int pokeId) {
        auto it = textures.find(pokeId);
        if (it != textures.end()) return it->second;

        std::string path = "/home/dp/Project/Pokemon_games_tool/assets/sprites/"
                         + std::to_string(pokeId) + ".png";

        Texture2D tex{};
        if (FileExists(path.c_str())) {
            tex = LoadTexture(path.c_str());
            if (tex.id != 0) {
                SetTextureFilter(tex, TEXTURE_FILTER_POINT); // 💎 Crisp DS pixel art!
            }
        }
        textures[pokeId] = tex;
        return tex;
    }

    void UnloadAll() {
        for (auto& [id, tex] : textures) {
            if (tex.id != 0) UnloadTexture(tex);
        }
        textures.clear();
    }
};

struct UIState {
    AppScreen currentScreen = SCREEN_MAIN_MENU;

    // Backgrounds
    Texture2D bg0{};        // Idle Main Menu (bg0.png)
    Texture2D bg0Pressed{}; // Pressed Main Menu (bg0.1.png)
    Texture2D bg1{};        // Pokédex Background (bg1.png)

    // Main Menu center circle cutout shader
    Shader circleMaskShader{};
    int locTexSize      = -1;
    int locCircleCenter = -1;
    int locCircleRadius = -1;
    int locCircleMode   = -1;
    bool isCenterHeld   = false;

    // Pokédex 4x4 Grid state + Rounded-Container Clipping
    SpriteCache sprites;
    std::vector<const Pokemon*> pokedexList;
    const Pokemon* selectedPokemon = nullptr;
    float pokedexScrollY       = 0.0f;
    float pokedexScrollTargetY = 0.0f;

    RenderTexture2D pokedexGridTarget{}; // Off-screen canvas for the 1310x1310 grid area
    Shader roundClipShader{};            // Clips the canvas cleanly to radius 210!
    int locClipRectSize = -1;
    int locClipRadius   = -1;

    // Press F1 on ANY screen to toggle alignment guides!
    bool showDebugBoxes = false;
};

void InitUI(UIState& state, const Brain& app);
void RenderUI(UIState& state, Brain& app);
void CleanupUI(UIState& state);