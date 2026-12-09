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

enum PokedexTab {
    TAB_DESCRIPTION = 0,
    TAB_INFO        = 1,
    TAB_STATS       = 2,
    TAB_MATCHUP     = 3,
    TAB_EVOTREE     = 4,
    TAB_MOVES       = 5,
    TAB_ABILITIES   = 6
};

struct MenuButton {
    const char* id;
    const char* label;
    float hitX, hitY, hitW, hitH, hitRadius;
    float drawX, drawY, drawW, drawH;
    AppScreen targetScreen;
};

// Lazy-loads small grid sprites only when needed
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
                SetTextureFilter(tex, TEXTURE_FILTER_POINT);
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
    Texture2D bg1{};        // Pokédex Base Background (bg1.png)
    Texture2D bg1Resized{}; // Pokédex Resized Background (bg1.1.png)

    // Main Menu center circle cutout shader
    Shader circleMaskShader{};
    int locTexSize      = -1;
    int locCircleCenter = -1;
    int locCircleRadius = -1;
    int locCircleMode   = -1;
    bool isCenterHeld   = false;

    // Pokédex 4x4 Grid + Live Search Filter Bar
    SpriteCache sprites;
    std::vector<const Pokemon*> pokedexList;
    const Pokemon* selectedPokemon = nullptr;
    float pokedexScrollY       = 0.0f;
    float pokedexScrollTargetY = 0.0f;

    std::string searchText;
    bool searchFocused = false;

    // Right-Side Display: HD/Shiny artwork, Type/Category/Item icons & Arenas
    Texture2D selectedHdSprite{};
    int  selectedHdSpriteId      = -1;
    bool selectedHdSpriteIsShiny = false;
    bool showShiny               = false;

    std::unordered_map<std::string, Texture2D> typeIcons;
    std::unordered_map<std::string, Texture2D> categoryIcons;
    std::unordered_map<std::string, Texture2D> itemIcons;
    std::unordered_map<std::string, Texture2D> arenaTextures;

    // Right-Side 7-Tab Info Display
    PokedexTab activeTab      = TAB_STATS;
    float infoScrollY         = 0.0f;
    float infoScrollTargetY   = 0.0f;
    float infoContentHeight   = 0.0f;
    RenderTexture2D infoPanelTarget{};

    // Cached type matchup so Brain isn't called 60 times/sec
    int cachedMatchupPokeId = -1;
    std::unordered_map<std::string, float> cachedMatchup;

    RenderTexture2D pokedexGridTarget{};
    Shader roundClipShader{};
    int locClipRectSize = -1;
    int locClipRadius   = -1;

    // Rounded-Corner Button Slicer + White-to-Gold Icon Swap Shader
    Shader whiteToGoldShader{};
    int locTargetColor = -1;
    int locBtnUvMin    = -1;
    int locBtnUvMax    = -1;
    int locBtnSize     = -1;
    int locBtnRadius   = -1;
    int locSwapGold    = -1;

    // Dual-size Custom App Font (JetBrains Mono inside /fonts/)
    Font appFont{};
    Font appFontSmall{};
    bool hasCustomFont      = false;
    bool hasCustomFontSmall = false;

    // Resizable 3-Panel Splitters (Grid | Main Display | Result Box)
    bool   customLayout    = false;
    float  splitXRatio     = 0.5065f;
    float  splitYRatio     = 0.6927f;
    bool   draggingSplitX  = false;
    bool   draggingSplitY  = false;
    double lastSplitXClick = -1.0;
    double lastSplitYClick = -1.0;

    // Window Overlay / NDS Compact Mode state (F2 Pin | F3 NDS | F4 Borderless | F5 Reset)
    bool isPinned     = true;
    bool isNdsCompact = false;
    bool isBorderless = false;
    int  savedWinW    = 1376;
    int  savedWinH    = 768;

    // Press F1 on ANY screen to toggle alignment guides
    bool showDebugBoxes = false;
};

void InitUI(UIState& state, const Brain& app);
void RenderUI(UIState& state, Brain& app);
void CleanupUI(UIState& state);