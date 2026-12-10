#include "ui.h"
#include "imgui.h"
#include "rlImGui.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

// =========================================================================
// CUSTOM FONT, OVERLAY, OUTLINES & SHARED RESULT TRANSPARENCY
// =========================================================================
static const char* APP_FONT_FILE           = "JetBrainsMono-Medium.ttf";
static const float APP_FONT_SPACING        = 0.5f;

static const int   NDS_TOTAL_W             = 536;
static const int   NDS_TOTAL_H             = 444;
static const int   NDS_TITLEBAR_EST_H      = 32;

static const float DEFAULT_SPLIT_X         = 0.5000f; // bg1.png vertical divider
static const float DEFAULT_SPLIT_Y         = 0.6927f; // bg1.png horizontal divider
static const float MOVES_DEFAULT_SPLIT_X   = 0.5002f; // bg2.png vertical divider (1354 <-> 1399)
static const float MIN_SINGLE_LINE_PX      = 30.0f;
static const float COLLAPSE_THRESHOLD      = 46.0f;
static const float SPLITTER_HIT_HALF       = 8.0f;

static const Color PANEL_OUTLINE_COLOR     = { 0,   148, 179, 255 }; // Pokédex teal border
static const Color MOVES_OUTLINE_COLOR     = { 215, 95,  10,  255 }; // Moves & Pokéballs orange border
static const float PANEL_OUTLINE_THICKNESS = 4.0f;
static const float TAB_BTN_ROUNDNESS       = 0.42f;
static const float SHINY_BTN_ROUNDNESS     = 0.25f;

// Semi-transparent white Result Box (Alpha = 170) used on BOTH Pokédex & Screen 2!
static const Color RESULT_BOX_BG_COLOR     = { 250, 252, 255, 170 };

// =========================================================================
// MAIN MENU CONSTANTS (bg0.png Pixel Space)
// =========================================================================
static const float CIRCLE_TOP_LEFT_X = 1188.0f;
static const float CIRCLE_TOP_LEFT_Y = 569.0f;
static const float CIRCLE_DIAMETER   = 374.0f;
static const float BUTTON_RADIUS     = 289.0f;

static const MenuButton MAIN_MENU_BUTTONS[4] = {
    { "btn_moves",     "Moves & Etc",       60.0f,   49.0f,  1267.0f, 662.0f, BUTTON_RADIUS, 0.0f,    0.0f,   1376.0f, 768.0f, SCREEN_MOVES        },
    { "btn_pokedex",   "Pokedex",           1425.0f, 49.0f,  1267.0f, 662.0f, BUTTON_RADIUS, 1376.0f, 0.0f,   1376.0f, 768.0f, SCREEN_POKEDEX      },
    { "btn_moveset",   "Best Moveset Calc", 60.0f,   820.0f, 1267.0f, 662.0f, BUTTON_RADIUS, 0.0f,    768.0f, 1376.0f, 768.0f, SCREEN_MOVESET_CALC },
    { "btn_party",     "Party Calc",        1425.0f, 820.0f, 1267.0f, 662.0f, BUTTON_RADIUS, 1376.0f, 768.0f, 1376.0f, 768.0f, SCREEN_PARTY_CALC   }
};

// =========================================================================
// SHARED SEARCH BAR & POKEDEX 4x4 GRID CONSTANTS (2752 x 1536 Pixel Space)
// =========================================================================
static const float SEARCH_BOX_X      = 48.0f;
static const float SEARCH_BOX_Y      = 41.0f;
static const float SEARCH_BOX_W      = 940.0f;
static const float SEARCH_BOX_H      = 116.0f;
static const float SEARCH_BOX_RADIUS = 58.0f;

static const Color SEARCH_TEXT_COLOR        = { 15,  15,  20,  255 };
static const Color SEARCH_PLACEHOLDER_COLOR = { 165, 173, 182, 220 };

static const bool  SNAP_SPRITES_TO_NATIVE = true;
static const float GRID_VIEW_X            = 48.0f;
static const float GRID_VIEW_Y            = 187.0f;
static const float GRID_VIEW_SIZE         = 1310.0f;
static const float GRID_VIEW_RADIUS       = 210.0f;

static const float GRID_COL_X[4]          = { 91.0f, 402.0f, 712.0f, 1024.0f };
static const float GRID_START_Y           = 258.0f;
static const float GRID_ROW_STEP          = 298.0f;

static const float CARD_W                 = 293.0f;
static const float CARD_H                 = 283.0f;
static const float CARD_RADIUS            = 47.0f;
static const float INNER_OFFSET_X         = 18.0f;
static const float INNER_OFFSET_Y         = 18.0f;
static const float INNER_W                = 257.0f;
static const float INNER_H                = 201.0f;
static const float INNER_RADIUS           = 28.0f;
static const float TEXTBOX_OFFSET_X       = 9.0f;
static const float TEXTBOX_OFFSET_Y       = 219.0f;
static const float TEXTBOX_W              = 274.0f;
static const float TEXTBOX_H              = 64.0f;

static const Color CARD_FRAME_COLOR       = { 16,  48,  72,  235 };
static const Color CARD_CANVAS_COLOR      = { 45,  195, 215, 245 };
static const Color CARD_CANVAS_HOVER      = { 75,  220, 238, 255 };
static const Color CARD_RIM_HOVER         = { 160, 250, 255, 255 };
static const Color CARD_RIM_SELECTED      = { 255, 225, 70,  255 };
static const Color CARD_TEXT_COLOR        = { 255, 255, 255, 255 };
static const float SCROLL_SPEED           = 150.0f;

// =========================================================================
// POKEDEX RIGHT-SIDE DISPLAY CONSTANTS (bg1.png)
// =========================================================================
static const float ID_BOX_X       = 1473.0f, ID_BOX_Y       = 238.0f, ID_BOX_W       = 240.0f, ID_BOX_H       = 73.0f;
static const float NAME_BOX_X     = 1720.0f, NAME_BOX_Y     = 237.0f, NAME_BOX_W     = 900.0f, NAME_BOX_H     = 74.0f;
static const float TYPE_BOX_X     = 1545.0f, TYPE_BOX_Y     = 364.0f, TYPE_BOX_W     = 338.0f, TYPE_BOX_H     = 87.0f;
static const float SHINY_BTN_X    = 2226.0f, SHINY_BTN_Y    = 363.0f, SHINY_BTN_W    = 118.0f, SHINY_BTN_H    = 105.0f;
static const float ARENA_BOX_X    = 1461.0f, ARENA_BOX_Y    = 713.0f, ARENA_BOX_W    = 960.0f, ARENA_BOX_H    = 338.0f;
static const float HD_BOX_X       = 1626.0f, HD_BOX_Y       = 450.0f, HD_BOX_SIZE    = 600.0f;

static const float TAB_BTN_X      = 2495.0f;
static const float TAB_BTN_SIZE   = 121.0f;
static const float TAB_BTN_Y[7]   = { 408.0f, 555.0f, 705.0f, 855.0f, 1001.0f, 1155.0f, 1300.0f };
static const char* TAB_NAMES[7]   = { "ENTRY", "INFO", "STATS", "MATCHUP", "EVO TREE", "MOVES", "ABILITIES" };

static const float INFO_BOX_X      = 1430.0f, INFO_BOX_Y = 1077.0f, INFO_BOX_W = 1012.0f, INFO_BOX_H = 376.0f;
static const float INFO_BOX_RADIUS = 90.0f;
static const float INFO_SCROLL_SPD = 45.0f;
static const Color INFO_TEXT_COLOR = WHITE;

// =========================================================================
// SCREEN 2: MOVES & POKEBALLS CONSTANTS (bg2.png + card.png 240x67)
// =========================================================================
static const float MOVES_LEFT_X       = 45.0f,   MOVES_LEFT_Y  = 189.0f, MOVES_LEFT_W  = 1309.0f, MOVES_LEFT_H  = 1304.0f, MOVES_LEFT_RADIUS  = 210.0f;
static const float MOVES_RIGHT_X      = 1399.0f, MOVES_RIGHT_Y = 182.0f, MOVES_RIGHT_W = 1309.0f, MOVES_RIGHT_H = 1304.0f, MOVES_RIGHT_RADIUS = 210.0f;

static const float MCARD_NATIVE_W     = 240.0f, MCARD_NATIVE_H = 67.0f;
static const float MCARD_ID_X         = 1.0f,   MCARD_ID_Y     = 1.0f,  MCARD_ID_W   = 22.0f,  MCARD_ID_H   = 13.0f;
static const float MCARD_NAME_X       = 26.0f,  MCARD_NAME_Y   = 2.0f,  MCARD_NAME_W = 143.0f, MCARD_NAME_H = 43.0f;
static const float MCARD_ICON_X       = 181.0f, MCARD_ICON_Y   = 2.0f,  MCARD_ICON_W = 45.0f,  MCARD_ICON_H = 45.0f;
static const float MCARD_BOT_X        = 9.0f,   MCARD_BOT_Y    = 47.0f, MCARD_BOT_W  = 223.0f, MCARD_BOT_H  = 18.0f;

static const Color MCARD_NAME_COLOR   = { 30,  34,  40,  255 };
static const Color MCARD_ORANGE_HOVER = { 255, 195, 90,  255 };
static const Color MCARD_ORANGE_ACC   = { 205, 85,  10,  255 };

// =========================================================================
// RESULT BOX FONT SIZES, EVO SPRITE SIZE & COLORS (Your Custom Settings!)
// =========================================================================
static const int   RESULT_FONT_TITLE    = 25;
static const int   RESULT_FONT_BODY     = 20;
static const int   RESULT_FONT_SMALL    = 20;
static const float EVO_SPRITE_BASE_SIZE = 104.0f;

static const Color RESULT_TEXT_MAIN      = { 15,  15,  20,  255 };
static const Color RESULT_TEXT_MUTED     = { 85,  95,  105, 255 };
static const Color RESULT_TEXT_ACCENT    = { 0,   110, 165, 255 };
static const Color RESULT_TEXT_GOLD      = { 180, 120, 0,   255 };
static const Color RESULT_WEAK_HEADER    = { 205, 35,  35,  255 };
static const Color RESULT_WEAK2X_HEADER  = { 210, 100, 15,  255 };
static const Color RESULT_RESIST_HEADER  = { 25,  145, 65,  255 };
static const Color RESULT_RESIST2X_HDR   = { 20,  135, 115, 255 };
static const Color RESULT_IMMUNE_HEADER  = { 45,  95,  195, 255 };
static const Color RESULT_MOVE_CARD_BG   = { 235, 242, 248, 220 };
static const Color RESULT_MOVE_CARD_LINE = { 165, 185, 205, 255 };
static const Color RESULT_STAT_TRACK_BG  = { 215, 222, 230, 255 };
static const Color RESULT_DIVIDER_COLOR  = { 180, 195, 210, 255 };

// =========================================================================
// GPU SHADERS
// =========================================================================
static const char* CIRCLE_MASK_FS = R"(
#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
uniform vec2 texSize;
uniform vec2 circleCenter;
uniform float circleRadius;
uniform float circleMode;
out vec4 finalColor;
void main() {
    vec2 px   = fragTexCoord * texSize;
    float dist = length(px - circleCenter) - circleRadius;
    float outsideAlpha = smoothstep(-1.5, 1.5, dist);
    float alpha = (circleMode > 0.5) ? (1.0 - outsideAlpha) : outsideAlpha;
    if (alpha <= 0.001) discard;
    vec4 texColor = texture(texture0, fragTexCoord) * fragColor;
    finalColor = vec4(texColor.rgb, texColor.a * alpha);
}
)";

static const char* ROUND_CLIP_FS = R"(
#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
uniform vec2 rectSize;
uniform float radius;
out vec4 finalColor;
void main() {
    vec2 halfSize = rectSize * 0.5;
    vec2 p = (fragTexCoord - vec2(0.5)) * rectSize;
    float r = min(radius, min(halfSize.x, halfSize.y));
    vec2 d = abs(p) - (halfSize - vec2(r));
    float dist = length(max(d, 0.0)) + min(max(d.x, d.y), 0.0) - r;
    float mask = 1.0 - smoothstep(-1.5, 1.5, dist);
    if (mask <= 0.001) discard;
    vec4 texColor = texture(texture0, fragTexCoord) * fragColor;
    finalColor = vec4(texColor.rgb, texColor.a * mask);
}
)";

static const char* WHITE_TO_GOLD_FS = R"(
#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
uniform vec3 targetColor;
uniform vec2 btnUvMin;
uniform vec2 btnUvMax;
uniform vec2 btnSize;
uniform float btnRadius;
uniform float swapGold;
out vec4 finalColor;
void main() {
    vec2 uvSpan  = max(btnUvMax - btnUvMin, vec2(0.0001));
    vec2 localUV = (fragTexCoord - btnUvMin) / uvSpan;
    vec2 halfSize = btnSize * 0.5;
    vec2 p = (localUV - vec2(0.5)) * btnSize;
    float r = min(btnRadius, min(halfSize.x, halfSize.y));
    vec2 d = abs(p) - (halfSize - vec2(r));
    float dist = length(max(d, 0.0)) + min(max(d.x, d.y), 0.0) - r;
    float mask = 1.0 - smoothstep(-1.5, 1.5, dist);
    if (mask <= 0.001) discard;
    vec4 texColor = texture(texture0, fragTexCoord) * fragColor;
    vec3 outRgb   = texColor.rgb;
    if (swapGold > 0.5) {
        float minC = min(texColor.r, min(texColor.g, texColor.b));
        float maxC = max(texColor.r, max(texColor.g, texColor.b));
        float sat  = maxC - minC;
        float whiteMask = smoothstep(0.65, 0.88, minC) * (1.0 - smoothstep(0.12, 0.28, sat));
        outRgb = mix(texColor.rgb, targetColor * maxC, whiteMask);
    }
    finalColor = vec4(outRgb, texColor.a * mask);
}
)";

// =========================================================================
// WINDOW OVERLAY & LAYOUT CONTROLS (Pin / NDS / NoBar / Reset)
// =========================================================================
static void ToggleWindowPin(UIState& state) {
    state.isPinned = !state.isPinned;
    if (state.isPinned) SetWindowState(FLAG_WINDOW_TOPMOST);
    else                ClearWindowState(FLAG_WINDOW_TOPMOST);
}

static void ToggleNdsCompactSize(UIState& state) {
    if (!state.isNdsCompact) {
        state.savedWinW    = GetScreenWidth();
        state.savedWinH    = GetScreenHeight();
        state.isNdsCompact = true;
        int targetH = state.isBorderless ? NDS_TOTAL_H : (NDS_TOTAL_H - NDS_TITLEBAR_EST_H);
        SetWindowSize(NDS_TOTAL_W, targetH);
    } else {
        state.isNdsCompact = false;
        SetWindowSize(std::max(600, state.savedWinW), std::max(400, state.savedWinH));
    }
}

static void ToggleWindowBorderless(UIState& state) {
    state.isBorderless = !state.isBorderless;
    if (state.isBorderless) SetWindowState(FLAG_WINDOW_UNDECORATED);
    else                    ClearWindowState(FLAG_WINDOW_UNDECORATED);
    if (state.isNdsCompact) {
        int targetH = state.isBorderless ? NDS_TOTAL_H : (NDS_TOTAL_H - NDS_TITLEBAR_EST_H);
        SetWindowSize(NDS_TOTAL_W, targetH);
    }
}

static void ResetPokedexLayout(UIState& state) {
    state.customLayout   = false;
    state.splitXRatio    = DEFAULT_SPLIT_X;
    state.splitYRatio    = DEFAULT_SPLIT_Y;
    state.draggingSplitX = false;
    state.draggingSplitY = false;
}

static void ResetMovesLayout(UIState& state) {
    state.movesCustomLayout   = false;
    state.movesSplitXRatio    = MOVES_DEFAULT_SPLIT_X;
    state.draggingMovesSplitX = false;
}

static void ResetCurrentScreenLayout(UIState& state) {
    if (state.currentScreen == SCREEN_POKEDEX)    ResetPokedexLayout(state);
    else if (state.currentScreen == SCREEN_MOVES) ResetMovesLayout(state);
}

// =========================================================================
// FONT, GEOMETRY, COLOR & PORTABLE ASSET HELPERS
// =========================================================================
static const Font* PickBestFont(const UIState& state, int fontSize) {
    if (fontSize <= 24 && state.hasCustomFontSmall) return &state.appFontSmall;
    if (state.hasCustomFont) return &state.appFont;
    return nullptr;
}

static Vector2 MeasureAppTextSize(const UIState& state, const char* text, int fontSize) {
    if (const Font* f = PickBestFont(state, fontSize)) return MeasureTextEx(*f, text, (float)fontSize, APP_FONT_SPACING);
    return { (float)MeasureText(text, fontSize), (float)fontSize };
}

static void DrawAppText(const UIState& state, const char* text, float x, float y, int fontSize, Color color) {
    if (const Font* f = PickBestFont(state, fontSize)) {
        DrawTextEx(*f, text, { std::round(x), std::round(y) }, (float)fontSize, APP_FONT_SPACING, color);
    } else {
        DrawText(text, (int)std::round(x), (int)std::round(y), fontSize, color);
    }
}

static void DrawRoundedBgSlice(const UIState& state, Texture2D tex, Rectangle srcRec, Rectangle dstRec,
                               float roundness, bool swapWhiteToGold) {
    if (tex.id == 0 || tex.width == 0 || tex.height == 0) return;
    if (state.whiteToGoldShader.id != 0) {
        float uvMin[2] = { srcRec.x / (float)tex.width, srcRec.y / (float)tex.height };
        float uvMax[2] = { (srcRec.x + srcRec.width) / (float)tex.width, (srcRec.y + srcRec.height) / (float)tex.height };
        float sz[2]    = { dstRec.width, dstRec.height };
        float radPx    = roundness * 0.5f * std::min(dstRec.width, dstRec.height);
        float swapFlag = swapWhiteToGold ? 1.0f : 0.0f;
        float gold[3]  = { 1.0f, 0.84f, 0.15f };

        SetShaderValue(state.whiteToGoldShader, state.locTargetColor, gold,      SHADER_UNIFORM_VEC3);
        SetShaderValue(state.whiteToGoldShader, state.locBtnUvMin,    uvMin,     SHADER_UNIFORM_VEC2);
        SetShaderValue(state.whiteToGoldShader, state.locBtnUvMax,    uvMax,     SHADER_UNIFORM_VEC2);
        SetShaderValue(state.whiteToGoldShader, state.locBtnSize,     sz,        SHADER_UNIFORM_VEC2);
        SetShaderValue(state.whiteToGoldShader, state.locBtnRadius,   &radPx,    SHADER_UNIFORM_FLOAT);
        SetShaderValue(state.whiteToGoldShader, state.locSwapGold,    &swapFlag, SHADER_UNIFORM_FLOAT);

        BeginShaderMode(state.whiteToGoldShader);
            DrawTexturePro(tex, srcRec, dstRec, { 0, 0 }, 0.0f, WHITE);
        EndShaderMode();
    } else {
        DrawTexturePro(tex, srcRec, dstRec, { 0, 0 }, 0.0f, swapWhiteToGold ? GOLD : WHITE);
    }
}

static bool IsPointInRoundedRect(Vector2 p, float x, float y, float w, float h, float radius) {
    float cx = x + w * 0.5f, cy = y + h * 0.5f, hx = w * 0.5f, hy = h * 0.5f;
    float r  = std::min(radius, std::min(hx, hy));
    float dx = std::fabs(p.x - cx) - (hx - r), dy = std::fabs(p.y - cy) - (hy - r);
    float dist = std::sqrt(std::max(dx, 0.0f) * std::max(dx, 0.0f) + std::max(dy, 0.0f) * std::max(dy, 0.0f))
               + std::min(std::max(dx, dy), 0.0f) - r;
    return dist <= 0.0f;
}

static bool IsPointInCircle(Vector2 p, float cx, float cy, float r) {
    float dx = p.x - cx, dy = p.y - cy;
    return (dx * dx + dy * dy) <= (r * r);
}

static float CalcRoundness(float radiusPx, float boxW, float boxH) {
    float minSide = std::min(boxW, boxH);
    return (minSide <= 0.0f) ? 0.0f : std::min(1.0f, (2.0f * radiusPx) / minSide);
}

static std::string ToLowerCopy(const std::string& s) {
    std::string out = s;
    for (char& c : out) c = (char)std::tolower(static_cast<unsigned char>(c));
    return out;
}

static std::string ToSlug(const std::string& s, char sep) {
    std::string out;
    for (unsigned char c : s) {
        if (std::isalnum(c)) out.push_back((char)std::tolower(c));
        else if ((c == ' ' || c == '-' || c == '_') && !out.empty() && out.back() != sep) out.push_back(sep);
    }
    return out;
}

static std::string FormatItemLabel(const std::string& raw) {
    std::string out = raw;
    bool capNext = true;
    for (char& c : out) {
        if (c == '_' || c == '-') { c = ' '; capNext = true; }
        else if (capNext)         { c = (char)std::toupper(static_cast<unsigned char>(c)); capNext = false; }
    }
    return out;
}

static Color LerpColor(Color a, Color b, float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return Color{ (unsigned char)(a.r + (b.r - a.r) * t), (unsigned char)(a.g + (b.g - a.g) * t),
                  (unsigned char)(a.b + (b.b - a.b) * t), 255 };
}

static Color GetStatBarColor(int stat) {
    Color cRed = { 235, 55, 55, 255 }, cOrg = { 245, 145, 35, 255 }, cYel = { 220, 215, 45, 255 }, cGrn = { 45, 215, 95, 255 };
    if (stat <= 30)  return cRed;
    if (stat <= 60)  return LerpColor(cRed, cOrg, (float)(stat - 30) / 30.0f);
    if (stat <= 90)  return LerpColor(cOrg, cYel, (float)(stat - 60) / 30.0f);
    if (stat <= 120) return LerpColor(cYel, cGrn, (float)(stat - 90) / 30.0f);
    return cGrn;
}

static Texture2D LoadBgTexture(const char* filename) {
    std::string path = std::string("assets/bg/") + filename;
    if (!FileExists(path.c_str())) {
        TraceLog(LOG_WARNING, "BG MISSING ON DISK: %s", path.c_str());
        return Texture2D{};
    }
    Texture2D tex = LoadTexture(path.c_str());
    if (tex.id != 0) SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
    else             TraceLog(LOG_WARNING, "BG FOUND BUT FAILED TO DECODE: %s", path.c_str());
    return tex;
}

static Texture2D GetTypeIcon(UIState& state, const std::string& typeName) {
    std::string key = ToLowerCopy(typeName);
    auto it = state.typeIcons.find(key);
    if (it != state.typeIcons.end()) return it->second;
    Texture2D tex{};
    std::string path = "assets/types/" + key + ".png";
    if (FileExists(path.c_str())) {
        tex = LoadTexture(path.c_str());
        if (tex.id != 0) SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
    }
    state.typeIcons[key] = tex;
    return tex;
}

// Checks assets/types/<category>.png first (physical/special/status), then assets/categories/
static Texture2D GetCategoryIcon(UIState& state, const std::string& categoryName) {
    std::string key = ToLowerCopy(categoryName);
    auto it = state.categoryIcons.find(key);
    if (it != state.categoryIcons.end()) return it->second;
    Texture2D tex{};
    std::string pathA = "assets/types/" + key + ".png";
    std::string pathB = "assets/categories/" + key + ".png";
    if (FileExists(pathA.c_str()))      tex = LoadTexture(pathA.c_str());
    else if (FileExists(pathB.c_str())) tex = LoadTexture(pathB.c_str());
    if (tex.id != 0) SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
    state.categoryIcons[key] = tex;
    return tex;
}

static Texture2D GetItemIcon(UIState& state, const std::string& itemName) {
    std::string key = ToLowerCopy(itemName);
    if (key.empty()) return Texture2D{};
    auto it = state.itemIcons.find(key);
    if (it != state.itemIcons.end()) return it->second;
    Texture2D tex{};
    std::string path = "assets/items/" + key + ".png";
    if (FileExists(path.c_str())) {
        tex = LoadTexture(path.c_str());
        if (tex.id != 0) SetTextureFilter(tex, TEXTURE_FILTER_POINT);
    }
    state.itemIcons[key] = tex;
    return tex;
}

// Reuses state.itemIcons cache (zero ui.h changes needed!)
static Texture2D GetPokeballIcon(UIState& state, const std::string& ballName) {
    std::string slugU = ToSlug(ballName, '_');
    if (slugU.empty()) return Texture2D{};
    std::string cacheKey = "ball:" + slugU;
    auto it = state.itemIcons.find(cacheKey);
    if (it != state.itemIcons.end()) return it->second;

    std::string slugD = ToSlug(ballName, '-');
    std::string candidates[4] = {
        "assets/items/" + slugU + ".png",
        "assets/items/" + slugD + ".png",
        "assets/balls/" + slugU + ".png",
        "assets/balls/" + slugD + ".png"
    };
    Texture2D tex{};
    for (const auto& p : candidates) {
        if (FileExists(p.c_str())) {
            tex = LoadTexture(p.c_str());
            if (tex.id != 0) { SetTextureFilter(tex, TEXTURE_FILTER_POINT); break; }
        }
    }
    state.itemIcons[cacheKey] = tex;
    return tex;
}

static void DrawFallbackPokeball(Rectangle dst) {
    float cx = dst.x + dst.width * 0.5f, cy = dst.y + dst.height * 0.5f;
    float r  = std::min(dst.width, dst.height) * 0.44f;
    DrawCircle((int)cx, (int)cy, r, Color{ 35, 40, 48, 255 });
    DrawCircleSector({ cx, cy }, r * 0.88f, 180.0f, 360.0f, 20, Color{ 225, 55, 55, 255 });
    DrawCircleSector({ cx, cy }, r * 0.88f, 0.0f,   180.0f, 20, Color{ 245, 245, 248, 255 });
    DrawRectangle((int)(cx - r * 0.90f), (int)(cy - r * 0.12f), (int)(r * 1.80f), std::max(2, (int)(r * 0.24f)), Color{ 35, 40, 48, 255 });
    DrawCircle((int)cx, (int)cy, r * 0.28f, Color{ 35, 40, 48, 255 });
    DrawCircle((int)cx, (int)cy, r * 0.16f, WHITE);
}

static Texture2D GetArenaTexture(UIState& state, const std::string& filename) {
    auto it = state.arenaTextures.find(filename);
    if (it != state.arenaTextures.end()) return it->second;
    Texture2D tex{};
    std::string path = "assets/arena/" + filename;
    if (FileExists(path.c_str())) {
        tex = LoadTexture(path.c_str());
        if (tex.id != 0) SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
    }
    state.arenaTextures[filename] = tex;
    return tex;
}

static std::pair<std::string, int> GetArenaForType(const std::string& typeName) {
    std::string t = ToLowerCopy(typeName);
    if (t == "psychic" || t == "ghost" || t == "dark" || t == "poison") return { "ghost.png",   1 };
    if (t == "water")                                                   return { "beach.png",   2 };
    if (t == "fighting" || t == "steel")                                return { "gym.png",     3 };
    if (t == "ice" || t == "electric")                                  return { "snow.png",    4 };
    if (t == "ground" || t == "rock")                                   return { "rock.png",    5 };
    if (t == "fire" || t == "dragon")                                   return { "volcano.png", 6 };
    return { "grass.png", 7 };
}

static Texture2D PickArenaForPokemon(UIState& state, const Pokemon& p) {
    auto primary = GetArenaForType(p.type);
    std::string firstChoice = primary.first, secondChoice;
    if (!p.second_type.empty() && p.second_type != "None") {
        auto secondary = GetArenaForType(p.second_type);
        if (secondary.second < primary.second) { firstChoice = secondary.first; secondChoice = primary.first; }
        else                                   { secondChoice = secondary.first; }
    }
    Texture2D tex = GetArenaTexture(state, firstChoice);
    if (tex.id != 0) return tex;
    if (!secondChoice.empty()) {
        tex = GetArenaTexture(state, secondChoice);
        if (tex.id != 0) return tex;
    }
    return GetArenaTexture(state, "grass.png");
}

static void DrawCenteredFitText(const UIState& state, const char* text, Rectangle box, float baseFontScaleH, Color color) {
    int fontSize = std::max(7, (int)std::round(box.height * baseFontScaleH));
    Vector2 sz   = MeasureAppTextSize(state, text, fontSize);
    while (sz.x > (box.width - 4.0f) && fontSize > 7) { fontSize--; sz = MeasureAppTextSize(state, text, fontSize); }
    DrawAppText(state, text, box.x + (box.width - sz.x) * 0.5f, box.y + (box.height - sz.y) * 0.5f, fontSize, color);
}

static void DrawLeftFitText(const UIState& state, const char* text, Rectangle box, float baseFontScaleH, Color color) {
    int fontSize = std::max(7, (int)std::round(box.height * baseFontScaleH));
    Vector2 sz   = MeasureAppTextSize(state, text, fontSize);
    while (sz.x > (box.width - 4.0f) && fontSize > 7) { fontSize--; sz = MeasureAppTextSize(state, text, fontSize); }
    DrawAppText(state, text, box.x + 2.0f, box.y + (box.height - sz.y) * 0.5f, fontSize, color);
}

static std::vector<std::string> WrapTextLines(const UIState& state, const std::string& text, float maxW, int fontSize) {
    std::vector<std::string> lines;
    std::string word, line;
    auto flushLine = [&]() { if (!line.empty()) { lines.push_back(line); line.clear(); } };

    for (size_t i = 0; i <= text.size(); ++i) {
        char c = (i < text.size()) ? text[i] : ' ';
        if (c == '\n' || c == ' ') {
            if (!word.empty()) {
                std::string cand = line.empty() ? word : (line + " " + word);
                if (MeasureAppTextSize(state, cand.c_str(), fontSize).x > maxW && !line.empty()) { flushLine(); line = word; }
                else line = cand;
                word.clear();
            }
            if (c == '\n') flushLine();
        } else {
            word.push_back(c);
        }
    }
    flushLine();
    return lines;
}

static float DrawWrappedText(const UIState& state, const std::string& text, float x, float y, float maxW, int fontSize, Color color) {
    float curY = y, lineStep = (float)fontSize + 4.0f;
    for (const auto& ln : WrapTextLines(state, text, maxW, fontSize)) {
        DrawAppText(state, ln.c_str(), x, curY, fontSize, color);
        curY += lineStep;
    }
    return curY;
}

static void RefreshPokedexFilter(UIState& state, Brain& app) {
    std::vector<int> ids = app.filter_search(state.searchText);
    state.pokedexList.clear();
    state.pokedexList.reserve(ids.size());
    for (int id : ids) {
        auto it = app.set.PokedexByid.find(id);
        if (it != app.set.PokedexByid.end()) state.pokedexList.push_back(&it->second);
    }
    state.pokedexScrollY = state.pokedexScrollTargetY = 0.0f;
}

static void RefreshMovesAndBallsFilter(UIState& state, const Brain& app) {
    state.movesList.clear();
    std::string q = ToLowerCopy(state.movesSearchText);

    auto matchScore = [&](int id, const std::string& name, const std::string& extra) -> int {
        if (q.empty()) return 100;
        std::string lowName = ToLowerCopy(name), lowExtra = ToLowerCopy(extra), idStr = std::to_string(id);
        if (idStr == q)                            return 0;
        if (lowName == q)                          return 1;
        if (lowName.rfind(q, 0) == 0)              return 2;
        if (lowName.find(q) != std::string::npos)  return 3;
        if (lowExtra.find(q) != std::string::npos) return 4;
        return -1;
    };

    struct RankedEntry { int rank, group, id; MoveOrBallEntry entry; };
    std::vector<RankedEntry> pool;

    if (state.movesFilterMode == MOVES_FILTER_ALL || state.movesFilterMode == MOVES_FILTER_BALLS) {
        for (const auto& [id, ball] : app.set.pokeballsByid) {
            int r = matchScore(ball.ball_id, ball.ball_name, ball.effect_type + " " + ball.condition);
            if (r >= 0) pool.push_back({ r, 0, ball.ball_id, MoveOrBallEntry{ true, nullptr, &ball } });
        }
    }
    if (state.movesFilterMode == MOVES_FILTER_ALL || state.movesFilterMode == MOVES_FILTER_MOVES) {
        for (const auto& [id, mv] : app.set.movesByid) {
            int r = matchScore(mv.id, mv.name, mv.type + " " + mv.category);
            if (r >= 0) pool.push_back({ r, 1, mv.id, MoveOrBallEntry{ false, &mv, nullptr } });
        }
    }

    std::sort(pool.begin(), pool.end(), [](const RankedEntry& a, const RankedEntry& b) {
        if (a.rank != b.rank)   return a.rank < b.rank;
        if (a.group != b.group) return a.group < b.group;
        return a.id < b.id;
    });

    state.movesList.reserve(pool.size());
    for (const auto& item : pool) state.movesList.push_back(item.entry);
    state.movesListScrollY = state.movesListScrollTargetY = 0.0f;

    if (state.selectedMoveOrBall.move == nullptr && state.selectedMoveOrBall.ball == nullptr && !state.movesList.empty()) {
        state.selectedMoveOrBall = state.movesList[0];
    }
}

// Shared Search Bar Helper (used by BOTH Pokédex & Moves/Pokéballs!)
static bool UpdateSearchBarInput(std::string& text, bool& focused, Rectangle searchRec, float searchRadiusPx,
                                 Rectangle& outClearRec, bool& outMouseInSearch, bool& outMouseInClear,
                                 Vector2 mouseScreen, bool disabled) {
    float clearBtnSize  = searchRec.height * 0.54f;
    float clearRightPad = std::max(14.0f, searchRec.height * 0.45f);
    outClearRec = { searchRec.x + searchRec.width - clearBtnSize - clearRightPad,
                    searchRec.y + (searchRec.height - clearBtnSize) * 0.5f, clearBtnSize, clearBtnSize };

    outMouseInSearch = !disabled && IsPointInRoundedRect(mouseScreen, searchRec.x, searchRec.y, searchRec.width, searchRec.height, searchRadiusPx);
    outMouseInClear  = !disabled && !text.empty() && CheckCollisionPointRec(mouseScreen, outClearRec);
    bool changed     = false;

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !disabled) {
        if (outMouseInClear) { text.clear(); focused = true; changed = true; }
        else                 { focused = outMouseInSearch; }
    }

    if (focused) {
        if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER)) {
            focused = false;
        } else {
            int key = GetCharPressed();
            while (key > 0) {
                if (key >= 32 && key <= 125 && text.size() < 24) { text.push_back((char)key); changed = true; }
                key = GetCharPressed();
            }
            if ((IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) && !text.empty()) {
                if (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL)) text.clear();
                else                                                             text.pop_back();
                changed = true;
            }
        }
    }
    return changed;
}

static void DrawSearchBarVisual(const UIState& state, const std::string& text, bool focused,
                                Rectangle searchRec, float searchRadiusPx, Rectangle clearRec,
                                bool mouseInSearch, bool mouseInClear, bool drawCustomPill,
                                const char* placeholderLong, Color outlineCol, Color hoverCol) {
    float searchRoundness = CalcRoundness(searchRadiusPx, searchRec.width, searchRec.height);
    if (drawCustomPill) {
        DrawRectangleRounded(searchRec, searchRoundness, 12, Color{ 245, 248, 252, 255 });
        DrawRectangleRoundedLinesEx(searchRec, searchRoundness, 12, PANEL_OUTLINE_THICKNESS, outlineCol);
    }
    if (focused)            DrawRectangleRoundedLinesEx(searchRec, searchRoundness, 14, 3.0f, GOLD);
    else if (mouseInSearch) DrawRectangleRoundedLinesEx(searchRec, searchRoundness, 14, 2.5f, hoverCol);

    int   searchFontSize = std::max(10, (int)std::round(searchRec.height * 0.48f));
    float textPadX       = std::max(10.0f, searchRec.height * 0.32f);
    float iconGapX       = drawCustomPill ? 0.0f : MeasureAppTextSize(state, "   ", searchFontSize).x;
    float searchTextX    = searchRec.x + textPadX + iconGapX;
    float searchTextY    = searchRec.y + (searchRec.height - (float)searchFontSize) * 0.5f;

    if (text.empty() && !focused) {
        const char* ph = (searchRec.width < 175.0f) ? "Search..." : placeholderLong;
        DrawAppText(state, ph, searchTextX, searchTextY, searchFontSize, SEARCH_PLACEHOLDER_COLOR);
    } else {
        DrawAppText(state, text.c_str(), searchTextX, searchTextY, searchFontSize, SEARCH_TEXT_COLOR);
        if (focused && ((int)(GetTime() * 2.0) % 2 == 0)) {
            Vector2 tsz  = MeasureAppTextSize(state, text.c_str(), searchFontSize);
            float caretX = std::min(clearRec.x - 6.0f, searchTextX + tsz.x + 2.0f);
            DrawRectangle((int)caretX, (int)(searchTextY + 2.0f), 2, searchFontSize - 4, SEARCH_TEXT_COLOR);
        }
    }

    if (!text.empty()) {
        DrawRectangleRounded(clearRec, 0.5f, 10, mouseInClear ? Color{ 220, 65, 65, 220 } : Color{ 160, 175, 190, 180 });
        DrawCenteredFitText(state, "X", clearRec, 0.55f, WHITE);
    }
}

// =========================================================================
// POKEDEX 4x4 CARD & SCREEN 2 (card.png 240x67) CARD RENDERERS
// =========================================================================
static void DrawPokemonGridCard(UIState& state, const Pokemon* p, Rectangle cardRec,
                                float cardRadiusPx, bool isHovered, bool isSelected) {
    float cardRoundness  = CalcRoundness(cardRadiusPx, cardRec.width, cardRec.height);
    float innerPadX      = cardRec.width  * (INNER_OFFSET_X / CARD_W);
    float innerPadY      = cardRec.height * (INNER_OFFSET_Y / CARD_H);
    float innerW         = cardRec.width  * (INNER_W / CARD_W);
    float innerH         = cardRec.height * (INNER_H / CARD_H);
    float innerRoundness = CalcRoundness(cardRec.width * (INNER_RADIUS / CARD_W), innerW, innerH);

    if (isSelected || isHovered) {
        float rimPad = std::max(1.5f, cardRec.width * 0.022f);
        Rectangle rimRec = { cardRec.x - rimPad, cardRec.y - rimPad, cardRec.width + rimPad * 2.0f, cardRec.height + rimPad * 2.0f };
        DrawRectangleRounded(rimRec, cardRoundness, 12, isSelected ? CARD_RIM_SELECTED : CARD_RIM_HOVER);
    }
    DrawRectangleRounded(cardRec, cardRoundness, 12, CARD_FRAME_COLOR);

    Rectangle innerRec = { cardRec.x + innerPadX, cardRec.y + innerPadY, innerW, innerH };
    DrawRectangleRounded(innerRec, innerRoundness, 10, isHovered ? CARD_CANVAS_HOVER : CARD_CANVAS_COLOR);

    Texture2D sprite = state.sprites.Get(p->id);
    if (sprite.id != 0) {
        float drawSize = std::min(innerRec.width, innerRec.height);
        if (SNAP_SPRITES_TO_NATIVE && drawSize >= (float)sprite.width) {
            drawSize = (float)sprite.width * (float)std::max(1, (int)(drawSize / (float)sprite.width));
        }
        Rectangle dst = { std::round(innerRec.x + (innerRec.width - drawSize) * 0.5f),
                          std::round(innerRec.y + (innerRec.height - drawSize) * 0.5f), drawSize, drawSize };
        DrawTexturePro(sprite, { 0, 0, (float)sprite.width, (float)sprite.height }, dst, { 0, 0 }, 0.0f, WHITE);
    }

    Rectangle textRec = { cardRec.x + cardRec.width * (TEXTBOX_OFFSET_X / CARD_W),
                          cardRec.y + cardRec.height * (TEXTBOX_OFFSET_Y / CARD_H),
                          cardRec.width * (TEXTBOX_W / CARD_W), cardRec.height * (TEXTBOX_H / CARD_H) };
    const char* label = TextFormat("%03d | %s", p->id, p->name.c_str());

    int fontSize = std::max(8, (int)std::round(textRec.height * 0.60f));
    Vector2 sz   = MeasureAppTextSize(state, label, fontSize);
    while (sz.x > (textRec.width - 6.0f) && fontSize > 8) { fontSize--; sz = MeasureAppTextSize(state, label, fontSize); }

    std::string displayLabel = label;
    while (MeasureAppTextSize(state, displayLabel.c_str(), fontSize).x > (textRec.width - 6.0f) && displayLabel.size() > 4) {
        displayLabel.pop_back();
    }
    if (displayLabel != label && displayLabel.size() > 3) displayLabel.replace(displayLabel.size() - 3, 3, "...");
    sz = MeasureAppTextSize(state, displayLabel.c_str(), fontSize);

    float tx = textRec.x + (textRec.width - sz.x) * 0.5f, ty = textRec.y + (textRec.height - sz.y) * 0.5f;
    DrawAppText(state, displayLabel.c_str(), tx + 1.0f, ty + 1.0f, fontSize, Color{ 0, 0, 0, 175 });
    DrawAppText(state, displayLabel.c_str(), tx, ty, fontSize, CARD_TEXT_COLOR);
}

static void DrawMoveOrBallCard(UIState& state, const MoveOrBallEntry& item, Rectangle cardRec,
                               bool isHovered, bool isSelected) {
    float sx = cardRec.width  / MCARD_NATIVE_W;
    float sy = cardRec.height / MCARD_NATIVE_H;

    if (state.moveCardTex.id != 0) {
        DrawTexturePro(state.moveCardTex, { 0, 0, (float)state.moveCardTex.width, (float)state.moveCardTex.height },
                       cardRec, { 0, 0 }, 0.0f, WHITE);
    } else {
        DrawRectangleRounded(cardRec, 0.22f, 10, Color{ 235, 115, 20, 245 });
        DrawRectangleRounded({ cardRec.x + MCARD_NAME_X * sx, cardRec.y + MCARD_NAME_Y * sy,
                               MCARD_NAME_W * sx, MCARD_NAME_H * sy }, 0.30f, 8, WHITE);
    }

    if (isSelected)     DrawRectangleRoundedLinesEx(cardRec, 0.24f, 10, 3.0f, GOLD);
    else if (isHovered) DrawRectangleRoundedLinesEx(cardRec, 0.24f, 10, 2.2f, MCARD_ORANGE_HOVER);

    Rectangle idRec   = { cardRec.x + MCARD_ID_X   * sx, cardRec.y + MCARD_ID_Y   * sy, MCARD_ID_W   * sx, MCARD_ID_H   * sy };
    Rectangle nameRec = { cardRec.x + MCARD_NAME_X * sx, cardRec.y + MCARD_NAME_Y * sy, MCARD_NAME_W * sx, MCARD_NAME_H * sy };
    Rectangle iconRec = { cardRec.x + MCARD_ICON_X * sx, cardRec.y + MCARD_ICON_Y * sy, MCARD_ICON_W * sx, MCARD_ICON_H * sy };
    Rectangle botRec  = { cardRec.x + MCARD_BOT_X  * sx, cardRec.y + MCARD_BOT_Y  * sy, MCARD_BOT_W  * sx, MCARD_BOT_H  * sy };

    float iconSz = std::min(iconRec.width, iconRec.height);
    Rectangle sqIcon = { iconRec.x + (iconRec.width - iconSz) * 0.5f, iconRec.y + (iconRec.height - iconSz) * 0.5f, iconSz, iconSz };

    if (!item.isBall && item.move != nullptr) {
        const Moves& m = *item.move;
        DrawCenteredFitText(state, TextFormat("%d", m.id), idRec, 0.85f, WHITE);
        DrawCenteredFitText(state, m.name.c_str(), nameRec, 0.50f, MCARD_NAME_COLOR);

        Texture2D typeIcon = GetTypeIcon(state, m.type);
        if (typeIcon.id != 0) DrawTexturePro(typeIcon, { 0, 0, (float)typeIcon.width, (float)typeIcon.height }, sqIcon, { 0, 0 }, 0.0f, WHITE);
        else                  DrawCenteredFitText(state, m.type.c_str(), iconRec, 0.35f, WHITE);

        const char* statsLine = TextFormat("Pow:%d  Acc:%d  PP:%d  Category: %s", m.power, m.accuracy, m.pp, m.category.c_str());
        DrawLeftFitText(state, statsLine, botRec, 0.72f, WHITE);
    } else if (item.isBall && item.ball != nullptr) {
        const Pokeballs& b = *item.ball;
        DrawCenteredFitText(state, TextFormat("%d", b.ball_id), idRec, 0.85f, WHITE);
        DrawCenteredFitText(state, b.ball_name.c_str(), nameRec, 0.50f, MCARD_NAME_COLOR);

        Texture2D ballTex = GetPokeballIcon(state, b.ball_name);
        if (ballTex.id != 0) DrawTexturePro(ballTex, { 0, 0, (float)ballTex.width, (float)ballTex.height }, sqIcon, { 0, 0 }, 0.0f, WHITE);
        else                 DrawFallbackPokeball(sqIcon);

        const char* rateLine = (b.conditional_multi > b.base_multi)
            ? TextFormat("Catch Rate: %.1fx  |  Cond: %.1fx", b.base_multi, b.conditional_multi)
            : TextFormat("Catch Rate: %.1fx", b.base_multi);
        DrawLeftFitText(state, rateLine, botRec, 0.72f, WHITE);
    }
}

// =========================================================================
// POKEDEX EVOLUTION TREE & RESULT PANEL RENDERERS
// =========================================================================
static void DrawDownArrow(float cx, float topY, float length, Color col) {
    float headLen = std::max(5.0f, length * 0.36f), halfW = std::max(4.0f, headLen * 0.72f), shaftEnd = topY + length - headLen;
    DrawLineEx({ cx, topY }, { cx, shaftEnd }, 2.5f, col);
    DrawTriangle({ cx - halfW, shaftEnd }, { cx, topY + length }, { cx + halfW, shaftEnd }, col);
}

static float DrawEvoPokemonNode(UIState& state, const Brain& app, int pokeId, const char* prefix,
                                float colX, float colW, float y, int selectedId,
                                float pScale, Vector2 localMouse, bool allowClick) {
    auto it = app.set.PokedexByid.find(pokeId);
    std::string label = (it != app.set.PokedexByid.end())
        ? ((prefix && prefix[0] != '\0') ? TextFormat("%s #%03d | %s", prefix, pokeId, it->second.name.c_str())
                                         : TextFormat("#%03d | %s", pokeId, it->second.name.c_str()))
        : TextFormat("#%03d", pokeId);

    bool isCurrent = (pokeId == selectedId);
    int fontSize   = std::max(9, (int)std::round((float)RESULT_FONT_SMALL * pScale));
    Vector2 sz     = MeasureAppTextSize(state, label.c_str(), fontSize);
    while (sz.x > colW - 10.0f && fontSize > 8) { fontSize--; sz = MeasureAppTextSize(state, label.c_str(), fontSize); }

    float sprSize = std::max(46.0f, std::min(colW - 12.0f, std::round(EVO_SPRITE_BASE_SIZE * pScale)));
    float boxW    = std::min(colW - 4.0f, std::max(sz.x + 14.0f, sprSize + 12.0f));
    Rectangle hitRec = { colX + (colW - boxW) * 0.5f, y - 3.0f, boxW, sz.y + sprSize + 12.0f };

    bool isHovered = allowClick && (it != app.set.PokedexByid.end()) && CheckCollisionPointRec(localMouse, hitRec);
    if (isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) state.selectedPokemon = &it->second;

    if (isHovered) {
        DrawRectangleRounded(hitRec, 0.18f, 10, Color{ 70, 200, 235, 55 });
        DrawRectangleRoundedLinesEx(hitRec, 0.18f, 10, 2.0f, RESULT_TEXT_ACCENT);
    } else if (isCurrent) {
        DrawRectangleRounded(hitRec, 0.18f, 10, Color{ 255, 220, 70, 50 });
        DrawRectangleRoundedLinesEx(hitRec, 0.18f, 10, 2.0f, RESULT_TEXT_GOLD);
    }

    DrawAppText(state, label.c_str(), colX + (colW - sz.x) * 0.5f, y, fontSize, isCurrent ? RESULT_TEXT_GOLD : RESULT_TEXT_MAIN);
    y += sz.y + 4.0f;

    Texture2D spr = state.sprites.Get(pokeId);
    if (spr.id != 0) {
        DrawTexturePro(spr, { 0, 0, (float)spr.width, (float)spr.height },
                       { std::round(colX + (colW - sprSize) * 0.5f), std::round(y), sprSize, sprSize }, { 0, 0 }, 0.0f, WHITE);
    }
    return y + sprSize + 8.0f;
}

static float DrawEvoStepHeader(UIState& state, const evo_tree& edge, float colX, float colW, float y, float pScale) {
    float cx = colX + colW * 0.5f;
    Texture2D itemTex = GetItemIcon(state, edge.item);
    if (itemTex.id != 0) {
        float itemSz = std::max(18.0f, std::round(32.0f * pScale));
        DrawTexturePro(itemTex, { 0, 0, (float)itemTex.width, (float)itemTex.height },
                       { std::round(cx - itemSz * 0.5f), std::round(y), itemSz, itemSz }, { 0, 0 }, 0.0f, WHITE);
        y += itemSz + 2.0f;
    } else if (!edge.item.empty()) {
        std::string itemFallback = FormatItemLabel(edge.item);
        int fsz = std::max(8, (int)std::round((float)(RESULT_FONT_SMALL - 2) * pScale));
        Vector2 isz = MeasureAppTextSize(state, itemFallback.c_str(), fsz);
        DrawAppText(state, itemFallback.c_str(), cx - isz.x * 0.5f, y, fsz, RESULT_TEXT_ACCENT);
        y += isz.y + 2.0f;
    }

    std::string reqText = !edge.conditions.empty() ? edge.conditions
                        : (edge.level_req > 0 ? ("Level " + std::to_string(edge.level_req))
                        : (!edge.catylist.empty() ? FormatItemLabel(edge.catylist) : ""));
    if (!reqText.empty()) {
        int fsz = std::max(8, (int)std::round((float)(RESULT_FONT_SMALL - 1) * pScale));
        Vector2 rsz = MeasureAppTextSize(state, reqText.c_str(), fsz);
        while (rsz.x > colW - 8.0f && fsz > 8) { fsz--; rsz = MeasureAppTextSize(state, reqText.c_str(), fsz); }
        DrawAppText(state, reqText.c_str(), cx - rsz.x * 0.5f, y, fsz, RESULT_TEXT_MUTED);
        y += rsz.y + 3.0f;
    }

    float arrowLen = std::max(12.0f, 20.0f * pScale);
    DrawDownArrow(cx, y, arrowLen, RESULT_TEXT_ACCENT);
    return y + arrowLen + 5.0f;
}

static float DrawEvoTreeTab(UIState& state, const Brain& app, const Pokemon& sel,
                            float padX, float curY, float innerW, int panelW,
                            float pScale, Vector2 localMouse, bool allowClick) {
    int fTitle = std::max(11, (int)std::round((float)RESULT_FONT_TITLE * pScale));
    int fBody  = std::max(10, (int)std::round((float)RESULT_FONT_BODY  * pScale));
    DrawAppText(state, "EVOLUTION TREE", padX, curY, fTitle, RESULT_TEXT_ACCENT);
    curY += (float)fTitle + 10.0f;

    auto tidIt = app.set.pokeToTreeId.find(sel.id);
    if (tidIt == app.set.pokeToTreeId.end()) {
        DrawAppText(state, "This Pokemon does not evolve.", padX, curY, fBody, RESULT_TEXT_MUTED);
        return DrawEvoPokemonNode(state, app, sel.id, "Base Form:", padX, innerW, curY + (float)fBody + 10.0f, sel.id, pScale, localMouse, allowClick);
    }
    auto treeIt = app.set.evotreeByTreeId.find(tidIt->second);
    if (treeIt == app.set.evotreeByTreeId.end() || treeIt->second.empty()) {
        DrawAppText(state, "No evolution data found.", padX, curY, fBody, RESULT_TEXT_MUTED);
        return curY + (float)fBody + 8.0f;
    }

    const auto& edges = treeIt->second;
    std::unordered_set<int> evolvedIds;
    for (const auto& e : edges) evolvedIds.insert(e.to_id);
    int baseId = edges[0].from_id;
    for (const auto& e : edges) { if (evolvedIds.count(e.from_id) == 0) { baseId = e.from_id; break; } }

    curY = DrawEvoPokemonNode(state, app, baseId, "Base Form:", padX, innerW, curY, sel.id, pScale, localMouse, allowClick) + 4.0f;
    std::vector<const evo_tree*> stage2;
    for (const auto& e : edges) if (e.from_id == baseId) stage2.push_back(&e);

    const size_t MAX_COLS = (panelW < 280) ? 2 : 3;
    for (size_t rowStart = 0; rowStart < stage2.size(); rowStart += MAX_COLS) {
        size_t rowCount = std::min(MAX_COLS, stage2.size() - rowStart);
        float colW = innerW / (float)rowCount, rowTopY = curY, maxRowEnd = rowTopY;

        for (size_t c = 0; c < rowCount; ++c) {
            const evo_tree* e2 = stage2[rowStart + c];
            float colX = padX + (float)c * colW;
            float y    = DrawEvoStepHeader(state, *e2, colX, colW, rowTopY, pScale);
            y          = DrawEvoPokemonNode(state, app, e2->to_id, "", colX, colW, y, sel.id, pScale, localMouse, allowClick);

            std::vector<const evo_tree*> stage3;
            for (const auto& e : edges) if (e.from_id == e2->to_id) stage3.push_back(&e);
            if (!stage3.empty()) {
                float subW = colW / (float)stage3.size(), subTopY = y + 4.0f, subEndY = subTopY;
                for (size_t s = 0; s < stage3.size(); ++s) {
                    float subX = colX + (float)s * subW;
                    float sy   = DrawEvoStepHeader(state, *stage3[s], subX, subW, subTopY, pScale);
                    sy         = DrawEvoPokemonNode(state, app, stage3[s]->to_id, "", subX, subW, sy, sel.id, pScale, localMouse, allowClick);
                    subEndY    = std::max(subEndY, sy);
                    if (s > 0) DrawLineEx({ subX, subTopY + 4.0f }, { subX, subEndY - 4.0f }, 1.5f, RESULT_DIVIDER_COLOR);
                }
                y = subEndY;
            }
            maxRowEnd = std::max(maxRowEnd, y);
        }
        for (size_t c = 1; c < rowCount; ++c) {
            float divX = padX + (float)c * colW;
            DrawLineEx({ divX, rowTopY + 6.0f }, { divX, maxRowEnd - 6.0f }, 1.5f, RESULT_DIVIDER_COLOR);
        }
        curY = maxRowEnd + 10.0f;
        if (rowStart + MAX_COLS < stage2.size()) {
            DrawLineEx({ padX + 14.0f, curY - 5.0f }, { padX + innerW - 14.0f, curY - 5.0f }, 1.0f, RESULT_DIVIDER_COLOR);
            curY += 6.0f;
        }
    }
    return curY;
}

static float DrawMatchupGroup(UIState& state, const char* title, const std::vector<std::string>& types,
                              float x, float y, float maxW, Color headerColor, float pScale) {
    if (types.empty()) return y;
    int fBody  = std::max(10, (int)std::round((float)RESULT_FONT_BODY  * pScale));
    int fSmall = std::max(8,  (int)std::round((float)RESULT_FONT_SMALL * pScale));
    DrawAppText(state, title, x, y, fBody, headerColor);
    y += (float)fBody + 5.0f;

    float iconSize = std::max(20.0f, std::round(34.0f * pScale));
    float cellW    = std::max(48.0f * pScale, MeasureAppTextSize(state, "Electric", fSmall).x + 10.0f);
    float cellH    = iconSize + (float)fSmall + 10.0f;
    float curX     = x;

    for (const std::string& t : types) {
        if (curX + cellW > x + maxW && curX > x) { curX = x; y += cellH; }
        Texture2D icon = GetTypeIcon(state, t);
        if (icon.id != 0) DrawTexturePro(icon, { 0, 0, (float)icon.width, (float)icon.height }, { curX + (cellW - iconSize) * 0.5f, y, iconSize, iconSize }, { 0, 0 }, 0.0f, WHITE);
        else              DrawCircle((int)(curX + cellW * 0.5f), (int)(y + iconSize * 0.5f), iconSize * 0.45f, LIGHTGRAY);
        float tw = MeasureAppTextSize(state, t.c_str(), fSmall).x;
        DrawAppText(state, t.c_str(), curX + (cellW - tw) * 0.5f, y + iconSize + 3.0f, fSmall, RESULT_TEXT_MAIN);
        curX += cellW;
    }
    return y + cellH + 5.0f;
}

static float DrawMoveCard(UIState& state, const Moves& m, const std::string& headerLeft, const std::string& headerRight,
                          float x, float y, float maxW, float pScale) {
    int fBody       = std::max(10, (int)std::round((float)RESULT_FONT_BODY  * pScale));
    int fSmall      = std::max(8,  (int)std::round((float)RESULT_FONT_SMALL * pScale));
    float rowStep   = (float)fBody + 5.0f, descLineH = (float)fSmall + 4.0f;
    float padIn     = std::max(6.0f, 12.0f * pScale);
    std::string descText = m.discription.empty() ? "No description available." : m.discription;
    auto descLines  = WrapTextLines(state, "Description: " + descText, maxW - padIn * 2.0f, fSmall);
    float cardH     = rowStep * 4.0f + std::max(1.0f, (float)descLines.size()) * descLineH + (float)fSmall + 24.0f;

    Rectangle cardRec = { x, y, maxW, cardH };
    DrawRectangleRounded(cardRec, 0.12f, 8, RESULT_MOVE_CARD_BG);
    DrawRectangleRoundedLinesEx(cardRec, 0.12f, 8, 1.5f, RESULT_MOVE_CARD_LINE);

    float px = x + padIn, midX = x + maxW * 0.54f, rowY = y + 7.0f;
    DrawAppText(state, TextFormat("%s  |  %s", headerLeft.c_str(), headerRight.c_str()), px, rowY, fBody, RESULT_TEXT_ACCENT);
    rowY += rowStep;

    DrawAppText(state, TextFormat("Name: %s", m.name.c_str()), px, rowY, fBody, RESULT_TEXT_MAIN);
    const char* typeTag = "| Type: ";
    DrawAppText(state, typeTag, midX, rowY, fBody, RESULT_TEXT_MUTED);
    Texture2D typeIcon = GetTypeIcon(state, m.type);
    if (typeIcon.id != 0) {
        float iconSz = (float)fBody + 4.0f;
        DrawTexturePro(typeIcon, { 0, 0, (float)typeIcon.width, (float)typeIcon.height },
                       { midX + MeasureAppTextSize(state, typeTag, fBody).x + 2.0f, rowY - 2.0f, iconSz, iconSz }, { 0, 0 }, 0.0f, WHITE);
    }
    rowY += rowStep;

    DrawAppText(state, TextFormat("Power: %d", m.power), px, rowY, fBody, RESULT_TEXT_MAIN);
    DrawAppText(state, TextFormat("| Acc: %d", m.accuracy), midX, rowY, fBody, RESULT_TEXT_MAIN);
    rowY += rowStep;

    DrawAppText(state, TextFormat("PP: %d", m.pp), px, rowY, fBody, RESULT_TEXT_MAIN);
    DrawAppText(state, TextFormat("| Rating: %.1f", m.rating), midX, rowY, fBody, RESULT_TEXT_GOLD);
    rowY += rowStep;

    const char* catTag = "Category: ";
    DrawAppText(state, catTag, px, rowY, fSmall, RESULT_TEXT_MUTED);
    float catX = px + MeasureAppTextSize(state, catTag, fSmall).x + 2.0f;
    Texture2D catIcon = GetCategoryIcon(state, m.category);
    if (catIcon.id != 0) {
        float catH = (float)fSmall + 4.0f;
        DrawTexturePro(catIcon, { 0, 0, (float)catIcon.width, (float)catIcon.height }, { catX, rowY - 2.0f, catH * 1.45f, catH }, { 0, 0 }, 0.0f, WHITE);
    } else {
        DrawAppText(state, m.category.c_str(), catX, rowY, fSmall, RESULT_WEAK2X_HEADER);
    }
    rowY += (float)fSmall + 6.0f;

    for (const auto& ln : descLines) { DrawAppText(state, ln.c_str(), px, rowY, fSmall, RESULT_TEXT_MAIN); rowY += descLineH; }
    return y + cardH + 8.0f;
}

static void RenderInfoPanel(UIState& state, Brain& app, const Pokemon& sel,
                            Rectangle panelRect, float clipRadiusPx, bool drawBackdrop,
                            Vector2 mouseScreen, bool blockInput) {
    float panelX = std::round(panelRect.x), panelY = std::round(panelRect.y);
    int   panelW = std::max(1, (int)std::round(panelRect.width)), panelH = std::max(1, (int)std::round(panelRect.height));

    if (panelRect.height <= COLLAPSE_THRESHOLD) {
        float r = CalcRoundness(clipRadiusPx, panelRect.width, panelRect.height);
        DrawRectangleRounded(panelRect, r, 10, RESULT_BOX_BG_COLOR);
        DrawRectangleRoundedLinesEx(panelRect, r, 10, PANEL_OUTLINE_THICKNESS, PANEL_OUTLINE_COLOR);
        DrawCenteredFitText(state, TextFormat("^  %s  (#%03d %s)  - Drag up or click", TAB_NAMES[(int)state.activeTab], sel.id, sel.name.c_str()),
                            panelRect, 0.56f, RESULT_TEXT_ACCENT);
        if (!blockInput && CheckCollisionPointRec(mouseScreen, panelRect) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) state.splitYRatio = DEFAULT_SPLIT_Y;
        return;
    }

    if (drawBackdrop) {
        float r = CalcRoundness(clipRadiusPx, panelRect.width, panelRect.height);
        DrawRectangleRounded(panelRect, r, 14, RESULT_BOX_BG_COLOR); // Alpha = 170 semi-transparent!
        DrawRectangleRoundedLinesEx(panelRect, r, 14, PANEL_OUTLINE_THICKNESS, PANEL_OUTLINE_COLOR);
    }

    if (state.infoPanelTarget.id == 0 || state.infoPanelTarget.texture.width != panelW || state.infoPanelTarget.texture.height != panelH) {
        if (state.infoPanelTarget.id != 0) UnloadRenderTexture(state.infoPanelTarget);
        state.infoPanelTarget = LoadRenderTexture(panelW, panelH);
        SetTextureFilter(state.infoPanelTarget.texture, TEXTURE_FILTER_POINT);
    }

    bool mouseInPanel  = !blockInput && IsPointInRoundedRect(mouseScreen, panelX, panelY, (float)panelW, (float)panelH, clipRadiusPx);
    Vector2 localMouse = { mouseScreen.x - panelX, mouseScreen.y - panelY };

    float wScale = (float)panelW / 460.0f, hScale = (float)panelH / 195.0f;
    float pScale = std::min(std::clamp(std::sqrt(std::max(0.05f, wScale * hScale)), 0.50f, 2.15f), std::max(0.50f, wScale * 1.35f));

    if (mouseInPanel) {
        float wheel = GetMouseWheelMove();
        if (wheel != 0.0f) state.infoScrollTargetY -= wheel * (INFO_SCROLL_SPD * std::max(0.65f, pScale));
    }
    state.infoScrollTargetY = std::clamp(state.infoScrollTargetY, 0.0f, std::max(0.0f, state.infoContentHeight - (float)panelH));
    state.infoScrollY += (state.infoScrollTargetY - state.infoScrollY) * std::min(1.0f, GetFrameTime() * 14.0f);

    if (state.activeTab == TAB_MATCHUP && state.cachedMatchupPokeId != sel.id) {
        state.cachedMatchup = app.pokemon_typematchup_calc(std::to_string(sel.id));
        state.cachedMatchupPokeId = sel.id;
    }

    int   fTitle = std::max(11, (int)std::round((float)RESULT_FONT_TITLE * pScale));
    int   fBody  = std::max(10, (int)std::round((float)RESULT_FONT_BODY  * pScale));
    int   fSmall = std::max(8,  (int)std::round((float)RESULT_FONT_SMALL * pScale));
    float padX   = std::max(12.0f, std::round(28.0f * std::min(1.4f, pScale)));
    float padY   = std::max(10.0f, std::round(16.0f * std::min(1.4f, pScale)));
    float innerW = std::max(40.0f, (float)panelW - padX * 2.0f);
    float titleStep = (float)fTitle + 7.0f, bodyStep = (float)fBody + 6.0f, startY = padY - state.infoScrollY, curY = startY;

    BeginTextureMode(state.infoPanelTarget);
        ClearBackground(BLANK);
        switch (state.activeTab) {
            case TAB_DESCRIPTION: {
                DrawAppText(state, "POKEDEX ENTRY", padX, curY, fTitle, RESULT_TEXT_ACCENT);
                curY = DrawWrappedText(state, sel.discription.empty() ? "No Pokedex entry available." : sel.discription,
                                       padX, curY + titleStep + 3.0f, innerW, fBody, RESULT_TEXT_MAIN);
                break;
            }
            case TAB_INFO: {
                DrawAppText(state, "POKEMON INFO", padX, curY, fTitle, RESULT_TEXT_ACCENT);
                curY += titleStep;
                curY = DrawWrappedText(state, TextFormat("Gen: %d  |  Legendary: %s", sel.gen, sel.legendary ? "Yes" : "No"), padX, curY, innerW, fBody, RESULT_TEXT_MAIN);
                curY = DrawWrappedText(state, TextFormat("Catch Rate: %d", sel.catch_rate), padX, curY, innerW, fBody, RESULT_TEXT_MAIN) + 3.0f;
                auto infoIt = app.set.infobyid.find(sel.id);
                if (infoIt != app.set.infobyid.end()) {
                    const Pkinfo& info = infoIt->second;
                    curY = DrawWrappedText(state, TextFormat("Category: %s", info.genus.c_str()), padX, curY, innerW, fBody, RESULT_TEXT_MAIN);
                    curY = DrawWrappedText(state, TextFormat("Height: %.2f m  |  Weight: %.2f kg", info.height, info.weight), padX, curY, innerW, fBody, RESULT_TEXT_MAIN);
                    curY = DrawWrappedText(state, TextFormat("Color: %s  |  Habitat: %s", info.color.c_str(), info.habitat.c_str()), padX, curY, innerW, fBody, RESULT_TEXT_MAIN);
                    curY = DrawWrappedText(state, TextFormat("Happiness: %d  |  Growth: %s", info.happiness, info.growth_rate.c_str()), padX, curY, innerW, fBody, RESULT_TEXT_MAIN);
                } else {
                    DrawAppText(state, "Extra species info not found.", padX, curY, fSmall, RESULT_TEXT_MUTED);
                    curY += bodyStep;
                }
                break;
            }
            case TAB_STATS: {
                DrawAppText(state, "BASE STATS", padX, curY, fTitle, RESULT_TEXT_ACCENT);
                curY += titleStep;
                struct StatRow { const char* name; int value; };
                StatRow rows[6] = { { "HP", sel.health }, { "Attack", sel.attack }, { "Defense", sel.defense },
                                    { "Sp. Atk", sel.sp_attack }, { "Sp. Def", sel.sp_defense }, { "Speed", sel.speed } };
                float labelW = MeasureAppTextSize(state, "Sp. Def: ", fBody).x + 6.0f;
                float valW   = MeasureAppTextSize(state, "| 255", fBody).x + 8.0f;
                float barX   = padX + labelW, barW = std::max(35.0f, innerW - labelW - valW - 8.0f), barH = std::max(7.0f, (float)fBody - 1.0f);
                for (const auto& r : rows) {
                    DrawAppText(state, TextFormat("%s:", r.name), padX, curY, fBody, RESULT_TEXT_MAIN);
                    DrawRectangleRounded({ barX, curY + 1.0f, barW, barH }, 0.8f, 10, RESULT_STAT_TRACK_BG);
                    DrawRectangleRounded({ barX, curY + 1.0f, barW * std::clamp((float)r.value / 180.0f, 0.04f, 1.0f), barH }, 0.8f, 10, GetStatBarColor(r.value));
                    DrawAppText(state, TextFormat("| %d", r.value), barX + barW + 6.0f, curY, fBody, RESULT_TEXT_MAIN);
                    curY += bodyStep;
                }
                DrawAppText(state, TextFormat("Total Stats: %d", sel.tot_stats), padX, curY + 4.0f, fTitle, RESULT_TEXT_GOLD);
                curY += titleStep + 4.0f;
                break;
            }
            case TAB_MATCHUP: {
                std::vector<std::string> qW, w, r, qR, imm;
                for (const auto& [atkType, mult] : state.cachedMatchup) {
                    if (mult == 0.0f)       imm.push_back(atkType);
                    else if (mult <= 0.26f) qR.push_back(atkType);
                    else if (mult <= 0.6f)  r.push_back(atkType);
                    else if (mult >= 3.9f)  qW.push_back(atkType);
                    else if (mult >= 1.9f)  w.push_back(atkType);
                }
                std::sort(qW.begin(), qW.end()); std::sort(w.begin(), w.end());
                std::sort(qR.begin(), qR.end()); std::sort(r.begin(), r.end()); std::sort(imm.begin(), imm.end());

                DrawAppText(state, "WEAKNESSES", padX, curY, fTitle, RESULT_WEAK_HEADER); curY += titleStep;
                if (qW.empty() && w.empty()) { DrawAppText(state, "None", padX, curY, fBody, RESULT_TEXT_MUTED); curY += bodyStep; }
                else { curY = DrawMatchupGroup(state, "4x", qW, padX, curY, innerW, RESULT_WEAK_HEADER, pScale);
                       curY = DrawMatchupGroup(state, "2x", w,  padX, curY, innerW, RESULT_WEAK2X_HEADER, pScale); }

                curY += 5.0f; DrawAppText(state, "RESISTANCES", padX, curY, fTitle, RESULT_RESIST_HEADER); curY += titleStep;
                if (qR.empty() && r.empty()) { DrawAppText(state, "None", padX, curY, fBody, RESULT_TEXT_MUTED); curY += bodyStep; }
                else { curY = DrawMatchupGroup(state, "4x Resist (0.25x)", qR, padX, curY, innerW, RESULT_RESIST_HEADER, pScale);
                       curY = DrawMatchupGroup(state, "2x Resist (0.5x)",  r,  padX, curY, innerW, RESULT_RESIST2X_HDR, pScale); }

                curY += 5.0f; DrawAppText(state, "IMMUNITIES", padX, curY, fTitle, RESULT_IMMUNE_HEADER); curY += titleStep;
                if (imm.empty()) { DrawAppText(state, "None", padX, curY, fBody, RESULT_TEXT_MUTED); curY += bodyStep; }
                else             { curY = DrawMatchupGroup(state, "0x", imm, padX, curY, innerW, RESULT_IMMUNE_HEADER, pScale); }
                break;
            }
            case TAB_EVOTREE: {
                curY = DrawEvoTreeTab(state, app, sel, padX, curY, innerW, panelW, pScale, localMouse, mouseInPanel);
                break;
            }
            case TAB_MOVES: {
                curY = DrawWrappedText(state, "The moveset for the pokemon with ID: " + std::to_string(sel.id) + " can learn the following moves:",
                                       padX, curY, innerW, fBody, RESULT_TEXT_GOLD) + 8.0f;
                auto it = app.set.movesetBypokeid.find(sel.id);
                if (it == app.set.movesetBypokeid.end() || it->second.empty()) {
                    DrawAppText(state, "No moves found for this Pokemon.", padX, curY, fBody, RESULT_TEXT_MUTED); curY += bodyStep;
                } else {
                    std::vector<Movesets> lvlMoves, otherMoves;
                    for (const Movesets& ms : it->second) (ms.level > 0 ? lvlMoves : otherMoves).push_back(ms);
                    std::sort(lvlMoves.begin(), lvlMoves.end(), [](const Movesets& a, const Movesets& b) { return a.level < b.level; });

                    if (!lvlMoves.empty()) {
                        DrawAppText(state, "Moves learned through leveling:", padX, curY, fTitle, RESULT_TEXT_ACCENT); curY += titleStep;
                        for (const Movesets& ms : lvlMoves) {
                            auto mIt = app.set.movesByid.find(ms.mid);
                            if (mIt != app.set.movesByid.end()) curY = DrawMoveCard(state, mIt->second, "At", "Level " + std::to_string(ms.level), padX, curY, innerW, pScale);
                        }
                    }
                    if (!otherMoves.empty()) {
                        curY += 6.0f; DrawAppText(state, "Other Moves (TM / HM / Egg / Tutor):", padX, curY, fTitle, RESULT_WEAK2X_HEADER); curY += titleStep;
                        for (const Movesets& ms : otherMoves) {
                            auto mIt = app.set.movesByid.find(ms.mid);
                            if (mIt != app.set.movesByid.end()) curY = DrawMoveCard(state, mIt->second, "Method", ms.learn_methord, padX, curY, innerW, pScale);
                        }
                    }
                }
                break;
            }
            case TAB_ABILITIES: {
                DrawAppText(state, "ABILITIES", padX, curY, fTitle, RESULT_TEXT_ACCENT); curY += titleStep;
                auto drawAb = [&](const std::string& abName) {
                    DrawAppText(state, TextFormat("%s:", abName.c_str()), padX, curY, fBody, RESULT_TEXT_GOLD); curY += bodyStep;
                    auto abIt = app.set.disbypid.find(abName);
                    std::string desc = (abIt != app.set.disbypid.end() && !abIt->second.discription.empty()) ? abIt->second.discription : "No description available.";
                    curY = DrawWrappedText(state, desc, padX + 8.0f, curY, innerW - 8.0f, fBody, RESULT_TEXT_MAIN) + 10.0f;
                };
                if (!sel.ability.empty() && ToLowerCopy(sel.ability) != "none") drawAb(sel.ability);
                if (!sel.second_ability.empty() && ToLowerCopy(sel.second_ability) != "none" && sel.second_ability != sel.ability) drawAb(sel.second_ability);
                break;
            }
        }
    EndTextureMode();

    state.infoContentHeight = (curY - startY) + padY * 2.0f;
    Rectangle infoSrc = { 0, 0, (float)panelW, -(float)panelH }, infoDst = { panelX, panelY, (float)panelW, (float)panelH };
    if (state.roundClipShader.id != 0) {
        float rectSize[2] = { (float)panelW, (float)panelH };
        SetShaderValue(state.roundClipShader, state.locClipRectSize, rectSize,      SHADER_UNIFORM_VEC2);
        SetShaderValue(state.roundClipShader, state.locClipRadius,   &clipRadiusPx, SHADER_UNIFORM_FLOAT);
        BeginShaderMode(state.roundClipShader);
            DrawTexturePro(state.infoPanelTarget.texture, infoSrc, infoDst, { 0, 0 }, 0.0f, WHITE);
        EndShaderMode();
    } else {
        DrawTexturePro(state.infoPanelTarget.texture, infoSrc, infoDst, { 0, 0 }, 0.0f, WHITE);
    }
}

// =========================================================================
// INITIALIZATION
// =========================================================================
void InitUI(UIState& state, const Brain& app) {
    state.bg0         = LoadBgTexture("bg0.png");
    state.bg0Pressed  = LoadBgTexture("bg0.1.png");
    state.bg1         = LoadBgTexture("bg1.png");
    state.bg1Resized  = LoadBgTexture("bg1.1.png");
    state.bg2         = LoadBgTexture("bg2.png");
    state.bg2Resized  = LoadBgTexture("bg2.1.png");
    state.moveCardTex = LoadBgTexture("card.png");

    state.isPinned     = IsWindowState(FLAG_WINDOW_TOPMOST);
    state.isBorderless = IsWindowState(FLAG_WINDOW_UNDECORATED);
    state.savedWinW    = GetScreenWidth();
    state.savedWinH    = GetScreenHeight();

    std::string fontPath = std::string("fonts/") + APP_FONT_FILE;
    if (FileExists(fontPath.c_str())) {
        state.appFont = LoadFontEx(fontPath.c_str(), 64, nullptr, 0);
        if (state.appFont.texture.id != 0) { SetTextureFilter(state.appFont.texture, TEXTURE_FILTER_BILINEAR); state.hasCustomFont = true; }
        state.appFontSmall = LoadFontEx(fontPath.c_str(), 24, nullptr, 0);
        if (state.appFontSmall.texture.id != 0) { SetTextureFilter(state.appFontSmall.texture, TEXTURE_FILTER_BILINEAR); state.hasCustomFontSmall = true; }
    } else {
        TraceLog(LOG_WARNING, "FONT NOT FOUND AT: %s", fontPath.c_str());
    }

    state.circleMaskShader  = LoadShaderFromMemory(nullptr, CIRCLE_MASK_FS);
    state.locTexSize        = GetShaderLocation(state.circleMaskShader, "texSize");
    state.locCircleCenter   = GetShaderLocation(state.circleMaskShader, "circleCenter");
    state.locCircleRadius   = GetShaderLocation(state.circleMaskShader, "circleRadius");
    state.locCircleMode     = GetShaderLocation(state.circleMaskShader, "circleMode");

    state.roundClipShader   = LoadShaderFromMemory(nullptr, ROUND_CLIP_FS);
    state.locClipRectSize   = GetShaderLocation(state.roundClipShader, "rectSize");
    state.locClipRadius     = GetShaderLocation(state.roundClipShader, "radius");

    state.whiteToGoldShader = LoadShaderFromMemory(nullptr, WHITE_TO_GOLD_FS);
    state.locTargetColor    = GetShaderLocation(state.whiteToGoldShader, "targetColor");
    state.locBtnUvMin       = GetShaderLocation(state.whiteToGoldShader, "btnUvMin");
    state.locBtnUvMax       = GetShaderLocation(state.whiteToGoldShader, "btnUvMax");
    state.locBtnSize        = GetShaderLocation(state.whiteToGoldShader, "btnSize");
    state.locBtnRadius      = GetShaderLocation(state.whiteToGoldShader, "btnRadius");
    state.locSwapGold       = GetShaderLocation(state.whiteToGoldShader, "swapGold");

    state.pokedexList.clear();
    state.pokedexList.reserve(app.set.PokedexByid.size());
    for (const auto& [id, pokemon] : app.set.PokedexByid) state.pokedexList.push_back(&pokemon);
    std::sort(state.pokedexList.begin(), state.pokedexList.end(), [](const Pokemon* a, const Pokemon* b) { return a->id < b->id; });
    if (!state.pokedexList.empty()) state.selectedPokemon = state.pokedexList[0];

    RefreshMovesAndBallsFilter(state, app);
}

// =========================================================================
// SCREEN 0: MAIN MENU (bg0.png + bg0.1.png)
// =========================================================================
static void RenderMainMenu(UIState& state) {
    SetMouseCursor(MOUSE_CURSOR_DEFAULT);
    if (state.bg0.width == 0 || state.bg0.height == 0) {
        DrawAppText(state, "ERROR: Could not load assets/bg/bg0.png", 40, 40, 24, RED);
        return;
    }

    float winW = (float)GetScreenWidth(), winH = (float)GetScreenHeight();
    float scaleX = winW / (float)state.bg0.width, scaleY = winH / (float)state.bg0.height;
    Vector2 mouseScreen = GetMousePosition(), mouseImg = { mouseScreen.x / scaleX, mouseScreen.y / scaleY };

    float centerR = CIRCLE_DIAMETER * 0.5f, centerX = CIRCLE_TOP_LEFT_X + centerR, centerY = CIRCLE_TOP_LEFT_Y + centerR;
    DrawTexturePro(state.bg0, { 0, 0, (float)state.bg0.width, (float)state.bg0.height }, { 0, 0, winW, winH }, { 0, 0 }, 0.0f, WHITE);

    float texSize[2] = { (float)state.bg0Pressed.width, (float)state.bg0Pressed.height }, circleCenter[2] = { centerX, centerY };
    if (state.circleMaskShader.id != 0) {
        SetShaderValue(state.circleMaskShader, state.locTexSize,      texSize,      SHADER_UNIFORM_VEC2);
        SetShaderValue(state.circleMaskShader, state.locCircleCenter, circleCenter, SHADER_UNIFORM_VEC2);
        SetShaderValue(state.circleMaskShader, state.locCircleRadius, &centerR,     SHADER_UNIFORM_FLOAT);
    }

    bool isCenterHovered = IsPointInCircle(mouseImg, centerX, centerY, centerR);
    if (isCenterHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) state.isCenterHeld = true;

    if (!isCenterHovered && !state.isCenterHeld) {
        for (const auto& btn : MAIN_MENU_BUTTONS) {
            if (IsPointInRoundedRect(mouseImg, btn.hitX, btn.hitY, btn.hitW, btn.hitH, btn.hitRadius)) {
                if (state.bg0Pressed.id != 0) {
                    Rectangle src = { btn.drawX, btn.drawY, btn.drawW, btn.drawH };
                    Rectangle dst = { btn.drawX * scaleX, btn.drawY * scaleY, btn.drawW * scaleX, btn.drawH * scaleY };
                    if (state.circleMaskShader.id != 0) {
                        float mode = 0.0f; SetShaderValue(state.circleMaskShader, state.locCircleMode, &mode, SHADER_UNIFORM_FLOAT);
                        BeginShaderMode(state.circleMaskShader); DrawTexturePro(state.bg0Pressed, src, dst, { 0, 0 }, 0.0f, WHITE); EndShaderMode();
                    } else DrawTexturePro(state.bg0Pressed, src, dst, { 0, 0 }, 0.0f, WHITE);
                }
                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) state.currentScreen = btn.targetScreen;
                break;
            }
        }
    }

    if (state.isCenterHeld && isCenterHovered && IsMouseButtonDown(MOUSE_BUTTON_LEFT) && state.bg0Pressed.id != 0) {
        float pad = 4.0f;
        Rectangle src = { centerX - centerR - pad, centerY - centerR - pad, (centerR + pad) * 2.0f, (centerR + pad) * 2.0f };
        Rectangle dst = { src.x * scaleX, src.y * scaleY, src.width * scaleX, src.height * scaleY };
        if (state.circleMaskShader.id != 0) {
            float mode = 1.0f; SetShaderValue(state.circleMaskShader, state.locCircleMode, &mode, SHADER_UNIFORM_FLOAT);
            BeginShaderMode(state.circleMaskShader); DrawTexturePro(state.bg0Pressed, src, dst, { 0, 0 }, 0.0f, WHITE); EndShaderMode();
        } else DrawTexturePro(state.bg0Pressed, src, dst, { 0, 0 }, 0.0f, WHITE);
    }

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        if (state.isCenterHeld && isCenterHovered) state.currentScreen = SCREEN_AUTOPILOT;
        state.isCenterHeld = false;
    }

    if (state.showDebugBoxes) {
        rlImGuiBegin();
        ImDrawList* fg = ImGui::GetForegroundDrawList();
        float avgScale = (scaleX + scaleY) * 0.5f;
        for (const auto& btn : MAIN_MENU_BUTTONS) {
            ImVec2 pMin(btn.hitX * scaleX, btn.hitY * scaleY), pMax((btn.hitX + btn.hitW) * scaleX, (btn.hitY + btn.hitH) * scaleY);
            fg->AddRect(pMin, pMax, IM_COL32(0, 255, 110, 255), btn.hitRadius * avgScale, ImDrawFlags_RoundCornersAll, 2.5f);
            fg->AddText(ImVec2(pMin.x + 12.0f, pMin.y + 10.0f), IM_COL32(255, 255, 0, 255), btn.label);
        }
        fg->AddCircle(ImVec2(centerX * scaleX, centerY * scaleY), centerR * avgScale, IM_COL32(255, 220, 0, 255), 64, 3.0f);
        rlImGuiEnd();
    }
}

// =========================================================================
// SCREEN 1: POKEDEX (bg1.png + bg1.1.png Resizable 3-Panel Layout)
// =========================================================================
static void RenderPokedexScreen(UIState& state, Brain& app) {
    if (state.bg1.width == 0 || state.bg1.height == 0) {
        DrawAppText(state, "ERROR: Could not load assets/bg/bg1.png", 40, 40, 24, RED);
        return;
    }

    float winW = (float)GetScreenWidth(), winH = (float)GetScreenHeight();
    float scaleX = winW / (float)state.bg1.width, scaleY = winH / (float)state.bg1.height, avgScale = (scaleX + scaleY) * 0.5f;
    Vector2 mouseScreen = GetMousePosition(), mouseImg = { mouseScreen.x / scaleX, mouseScreen.y / scaleY };
    bool inQuickBarZone = (mouseScreen.y < 32.0f && mouseScreen.x > winW - 285.0f);

    float margin       = std::max(6.0f, 10.0f * avgScale);
    float topSafeY     = state.customLayout ? 34.0f : (ID_BOX_Y * scaleY);
    float tabStripW    = state.customLayout ? std::clamp(winW * 0.055f, 28.0f, 54.0f) : (TAB_BTN_SIZE * scaleX + 12.0f * scaleX);
    float rightEdgeMax = winW - tabStripW - margin;

    float minSplitX = margin + MIN_SINGLE_LINE_PX + 6.0f, maxSplitX = std::max(minSplitX + 10.0f, rightEdgeMax - MIN_SINGLE_LINE_PX - 6.0f);
    float splitX    = std::clamp(state.splitXRatio * winW, minSplitX, maxSplitX);
    float minSplitY = topSafeY + MIN_SINGLE_LINE_PX + 6.0f, maxSplitY = std::max(minSplitY + 10.0f, winH - margin - MIN_SINGLE_LINE_PX - 6.0f);
    float splitY    = std::clamp(state.splitYRatio * winH, minSplitY, maxSplitY);

    float rightPanelX = splitX + 6.0f, rightPanelW = std::max(MIN_SINGLE_LINE_PX, rightEdgeMax - rightPanelX);
    bool rightCollapsed = state.customLayout && (rightPanelW <= COLLAPSE_THRESHOLD);

    float hHitX = state.customLayout ? rightPanelX : (INFO_BOX_X * scaleX);
    float hHitW = state.customLayout ? rightPanelW : (INFO_BOX_W * scaleX);
    float vEstTop  = state.customLayout ? (margin + std::clamp(winH * 0.068f, 28.0f, 54.0f) + 8.0f + 28.0f)
                                        : ((GRID_VIEW_Y + GRID_VIEW_RADIUS) * scaleY);
    float vEstBot  = state.customLayout ? (winH - margin - 28.0f)
                                        : ((GRID_VIEW_Y + GRID_VIEW_SIZE - GRID_VIEW_RADIUS) * scaleY);
    float vEstH    = std::max(24.0f, vEstBot - vEstTop);
    Rectangle vSplitHit = { splitX - SPLITTER_HIT_HALF, vEstTop, SPLITTER_HIT_HALF * 2.0f, vEstH };
    Rectangle hSplitHit = { hHitX, splitY - SPLITTER_HIT_HALF, hHitW, SPLITTER_HIT_HALF * 2.0f };

    bool hoverVSplit = !inQuickBarZone && !state.draggingSplitY && CheckCollisionPointRec(mouseScreen, vSplitHit);
    bool hoverHSplit = !inQuickBarZone && !rightCollapsed && !state.draggingSplitX && !hoverVSplit && CheckCollisionPointRec(mouseScreen, hSplitHit);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        double now = GetTime();
        if (hoverVSplit) {
            if (now - state.lastSplitXClick < 0.30) ResetPokedexLayout(state);
            else { state.draggingSplitX = true; state.customLayout = true; }
            state.lastSplitXClick = now;
        } else if (hoverHSplit) {
            if (now - state.lastSplitYClick < 0.30) ResetPokedexLayout(state);
            else { state.draggingSplitY = true; state.customLayout = true; }
            state.lastSplitYClick = now;
        }
    }
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) { state.draggingSplitX = state.draggingSplitY = false; }

    if (state.draggingSplitX) {
        splitX = std::clamp(mouseScreen.x, minSplitX, maxSplitX);
        state.splitXRatio = splitX / winW;
        if (std::fabs(state.splitXRatio - DEFAULT_SPLIT_X) < 0.012f && std::fabs(state.splitYRatio - DEFAULT_SPLIT_Y) < 0.012f) {
            state.splitXRatio = DEFAULT_SPLIT_X; state.splitYRatio = DEFAULT_SPLIT_Y;
        }
    }
    if (state.draggingSplitY) { splitY = std::clamp(mouseScreen.y, minSplitY, maxSplitY); state.splitYRatio = splitY / winH; }

    if (state.draggingSplitX || hoverVSplit)      SetMouseCursor(MOUSE_CURSOR_RESIZE_EW);
    else if (state.draggingSplitY || hoverHSplit) SetMouseCursor(MOUSE_CURSOR_RESIZE_NS);
    else                                          SetMouseCursor(MOUSE_CURSOR_DEFAULT);

    bool splitterBusy = state.draggingSplitX || state.draggingSplitY || hoverVSplit || hoverHSplit || inQuickBarZone;

    topSafeY       = state.customLayout ? 34.0f : (ID_BOX_Y * scaleY);
    tabStripW      = state.customLayout ? std::clamp(winW * 0.055f, 28.0f, 54.0f) : (TAB_BTN_SIZE * scaleX + 12.0f * scaleX);
    rightEdgeMax   = winW - tabStripW - margin;
    rightPanelX    = splitX + 6.0f;
    rightPanelW    = std::max(MIN_SINGLE_LINE_PX, rightEdgeMax - rightPanelX);
    float leftW    = std::max(MIN_SINGLE_LINE_PX, splitX - margin - 6.0f);
    bool leftCollapsed = state.customLayout && (leftW <= COLLAPSE_THRESHOLD);
    rightCollapsed     = state.customLayout && (rightPanelW <= COLLAPSE_THRESHOLD);

    Rectangle searchScreenRec, gridViewRect, mainRect, resultRect;
    float searchRadiusPx, gridRadiusPx, resultRadiusPx;
    if (!state.customLayout) {
        searchScreenRec = { SEARCH_BOX_X * scaleX, SEARCH_BOX_Y * scaleY, SEARCH_BOX_W * scaleX, SEARCH_BOX_H * scaleY };
        searchRadiusPx  = SEARCH_BOX_RADIUS * avgScale;
        gridViewRect    = { std::round(GRID_VIEW_X * scaleX), std::round(GRID_VIEW_Y * scaleY),
                            std::max(1.0f, std::round(GRID_VIEW_SIZE * scaleX)), std::max(1.0f, std::round(GRID_VIEW_SIZE * scaleY)) };
        gridRadiusPx    = GRID_VIEW_RADIUS * avgScale;
        mainRect        = { INFO_BOX_X * scaleX, ID_BOX_Y * scaleY, INFO_BOX_W * scaleX, (ARENA_BOX_Y + ARENA_BOX_H - ID_BOX_Y) * scaleY };
        resultRect      = { INFO_BOX_X * scaleX, INFO_BOX_Y * scaleY, INFO_BOX_W * scaleX, INFO_BOX_H * scaleY };
        resultRadiusPx  = INFO_BOX_RADIUS * avgScale;
    } else {
        float searchH   = std::clamp(winH * 0.068f, 28.0f, 54.0f);
        searchScreenRec = { margin, margin, leftW, searchH };
        searchRadiusPx  = searchH * 0.48f;
        gridViewRect    = { margin, margin + searchH + 8.0f, leftW, std::max(30.0f, winH - (margin + searchH + 8.0f) - margin) };
        gridRadiusPx    = std::min(28.0f, std::min(gridViewRect.width, gridViewRect.height) * 0.14f);
        mainRect        = { rightPanelX, topSafeY, rightPanelW, std::max(MIN_SINGLE_LINE_PX, splitY - topSafeY - 6.0f) };
        resultRect      = { rightPanelX, splitY + 6.0f, rightPanelW, std::max(MIN_SINGLE_LINE_PX, winH - (splitY + 6.0f) - margin) };
        resultRadiusPx  = std::min(26.0f, std::min(resultRect.width, resultRect.height) * 0.22f);
    }

    Rectangle clearRec{}; bool mouseInSearch = false, mouseInClear = false;
    if (UpdateSearchBarInput(state.searchText, state.searchFocused, searchScreenRec, searchRadiusPx,
                             clearRec, mouseInSearch, mouseInClear, mouseScreen, leftCollapsed || splitterBusy)) {
        RefreshPokedexFilter(state, app);
    }

    int targetW = std::max(1, (int)std::round(gridViewRect.width)), targetH = std::max(1, (int)std::round(gridViewRect.height));
    if (!leftCollapsed) {
        if (state.pokedexGridTarget.id == 0 || state.pokedexGridTarget.texture.width != targetW || state.pokedexGridTarget.texture.height != targetH) {
            if (state.pokedexGridTarget.id != 0) UnloadRenderTexture(state.pokedexGridTarget);
            state.pokedexGridTarget = LoadRenderTexture(targetW, targetH);
            SetTextureFilter(state.pokedexGridTarget.texture, TEXTURE_FILTER_POINT);
        }
        bool mouseInViewport = !splitterBusy && IsPointInRoundedRect(mouseScreen, gridViewRect.x, gridViewRect.y, gridViewRect.width, gridViewRect.height, gridRadiusPx);

        if (!state.customLayout) {
            int totalRows = ((int)state.pokedexList.size() + 3) / 4;
            float maxScrollY = std::max(0.0f, (GRID_START_Y + std::max(0, totalRows - 1) * GRID_ROW_STEP + CARD_H) - (GRID_VIEW_Y + GRID_VIEW_SIZE - 60.0f));
            if (mouseInViewport) { float wheel = GetMouseWheelMove(); if (wheel != 0.0f) state.pokedexScrollTargetY -= wheel * SCROLL_SPEED; }
            state.pokedexScrollTargetY = std::clamp(state.pokedexScrollTargetY, 0.0f, maxScrollY);
            state.pokedexScrollY += (state.pokedexScrollTargetY - state.pokedexScrollY) * std::min(1.0f, GetFrameTime() * 14.0f);

            BeginTextureMode(state.pokedexGridTarget);
                ClearBackground(BLANK);
                if (state.pokedexList.empty()) DrawCenteredFitText(state, "No matching Pokemon found", { 20.0f, 40.0f, (float)targetW - 40.0f, 50.0f }, 0.45f, WHITE);
                for (size_t idx = 0; idx < state.pokedexList.size(); ++idx) {
                    float cardX = GRID_COL_X[idx % 4], cardY = GRID_START_Y + (int)(idx / 4) * GRID_ROW_STEP - state.pokedexScrollY;
                    if (cardY + CARD_H < GRID_VIEW_Y || cardY > GRID_VIEW_Y + GRID_VIEW_SIZE) continue;
                    const Pokemon* p = state.pokedexList[idx];
                    bool isHovered   = mouseInViewport && IsPointInRoundedRect(mouseImg, cardX, cardY, CARD_W, CARD_H, CARD_RADIUS);
                    bool isSelected  = (state.selectedPokemon == p);
                    if (isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        if (state.selectedPokemon != p) { state.selectedPokemon = p; state.infoScrollY = state.infoScrollTargetY = 0.0f; }
                        isSelected = true;
                    }
                    DrawPokemonGridCard(state, p, { (cardX - GRID_VIEW_X) * scaleX, (cardY - GRID_VIEW_Y) * scaleY, CARD_W * scaleX, CARD_H * scaleY },
                                        CARD_RADIUS * avgScale, isHovered, isSelected);
                }
            EndTextureMode();
        } else {
            int cols = (gridViewRect.width < 130.0f) ? 1 : (gridViewRect.width < 225.0f ? 2 : (gridViewRect.width < 325.0f ? 3 : 4));
            float pad = std::clamp(gridViewRect.width * 0.025f, 6.0f, 16.0f), gap = std::clamp(gridViewRect.width * 0.018f, 5.0f, 14.0f);
            float cardW = std::max(36.0f, ((float)targetW - pad * 2.0f - gap * (float)(cols - 1)) / (float)cols);
            float cardH = cardW * (CARD_H / CARD_W), rowStep = cardH + gap;
            int totalRows = ((int)state.pokedexList.size() + cols - 1) / cols;
            float maxScrollY = std::max(0.0f, (pad * 2.0f + std::max(0, totalRows) * rowStep) - (float)targetH);

            if (mouseInViewport) { float wheel = GetMouseWheelMove(); if (wheel != 0.0f) state.pokedexScrollTargetY -= wheel * (cardH * 0.55f); }
            state.pokedexScrollTargetY = std::clamp(state.pokedexScrollTargetY, 0.0f, maxScrollY);
            state.pokedexScrollY += (state.pokedexScrollTargetY - state.pokedexScrollY) * std::min(1.0f, GetFrameTime() * 14.0f);

            Vector2 localMouse = { mouseScreen.x - gridViewRect.x, mouseScreen.y - gridViewRect.y };
            float cardRadPx = cardW * (CARD_RADIUS / CARD_W);
            BeginTextureMode(state.pokedexGridTarget);
                ClearBackground(BLANK);
                if (state.pokedexList.empty()) DrawCenteredFitText(state, "No matches", { 10.0f, 24.0f, (float)targetW - 20.0f, 44.0f }, 0.45f, WHITE);
                for (size_t idx = 0; idx < state.pokedexList.size(); ++idx) {
                    float lx = pad + (float)(idx % cols) * (cardW + gap), ly = pad + (float)(idx / cols) * rowStep - state.pokedexScrollY;
                    if (ly + cardH < 0.0f || ly > (float)targetH) continue;
                    const Pokemon* p = state.pokedexList[idx];
                    Rectangle cardRec = { lx, ly, cardW, cardH };
                    bool isHovered = mouseInViewport && CheckCollisionPointRec(localMouse, cardRec), isSelected = (state.selectedPokemon == p);
                    if (isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                        if (state.selectedPokemon != p) { state.selectedPokemon = p; state.infoScrollY = state.infoScrollTargetY = 0.0f; }
                        isSelected = true;
                    }
                    DrawPokemonGridCard(state, p, cardRec, cardRadPx, isHovered, isSelected);
                }
            EndTextureMode();
        }
    }

    if (state.customLayout) {
        if (state.bg1Resized.id != 0) DrawTexturePro(state.bg1Resized, { 0, 0, (float)state.bg1Resized.width, (float)state.bg1Resized.height }, { 0, 0, winW, winH }, { 0, 0 }, 0.0f, WHITE);
        else                          DrawRectangle(0, 0, (int)winW, (int)winH, Color{ 0, 188, 251, 255 });
    } else {
        DrawTexturePro(state.bg1, { 0, 0, (float)state.bg1.width, (float)state.bg1.height }, { 0, 0, winW, winH }, { 0, 0 }, 0.0f, WHITE);
    }

    if (leftCollapsed) {
        Rectangle leftStrip = { margin, margin, leftW, winH - margin * 2.0f };
        DrawRectangleRounded(leftStrip, 0.35f, 8, Color{ 16, 48, 72, 245 });
        DrawRectangleRoundedLinesEx(leftStrip, 0.35f, 8, PANEL_OUTLINE_THICKNESS, PANEL_OUTLINE_COLOR);
        DrawCenteredFitText(state, ">", { leftStrip.x, leftStrip.y + 8.0f, leftStrip.width, 28.0f }, 0.70f, GOLD);
        const char* vLetters = "GRID"; int vfSize = std::max(10, (int)(leftStrip.width * 0.48f));
        float vy = leftStrip.y + leftStrip.height * 0.5f - (float)(4 * (vfSize + 4)) * 0.5f;
        for (int k = 0; k < 4; ++k) {
            char ch[2] = { vLetters[k], '\0' }; Vector2 csz = MeasureAppTextSize(state, ch, vfSize);
            DrawAppText(state, ch, leftStrip.x + (leftStrip.width - csz.x) * 0.5f, vy + (float)k * (vfSize + 4), vfSize, WHITE);
        }
        if (!splitterBusy && CheckCollisionPointRec(mouseScreen, leftStrip) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) state.splitXRatio = DEFAULT_SPLIT_X;
    } else {
        DrawSearchBarVisual(state, state.searchText, state.searchFocused, searchScreenRec, searchRadiusPx, clearRec,
                            mouseInSearch, mouseInClear, state.customLayout, "Search Pokemon...", PANEL_OUTLINE_COLOR, Color{ 120, 230, 255, 230 });
        if (state.customLayout) {
            float gr = CalcRoundness(gridRadiusPx, gridViewRect.width, gridViewRect.height);
            DrawRectangleRounded(gridViewRect, gr, 14, Color{ 0, 188, 255, 0 });
            DrawRectangleRoundedLinesEx(gridViewRect, gr, 14, PANEL_OUTLINE_THICKNESS, PANEL_OUTLINE_COLOR);
        }
        Rectangle gridSrc = { 0, 0, (float)targetW, -(float)targetH }, gridDst = { gridViewRect.x, gridViewRect.y, (float)targetW, (float)targetH };
        if (state.roundClipShader.id != 0) {
            float rectSize[2] = { (float)targetW, (float)targetH };
            SetShaderValue(state.roundClipShader, state.locClipRectSize, rectSize, SHADER_UNIFORM_VEC2);
            SetShaderValue(state.roundClipShader, state.locClipRadius, &gridRadiusPx, SHADER_UNIFORM_FLOAT);
            BeginShaderMode(state.roundClipShader); DrawTexturePro(state.pokedexGridTarget.texture, gridSrc, gridDst, { 0, 0 }, 0.0f, WHITE); EndShaderMode();
        } else DrawTexturePro(state.pokedexGridTarget.texture, gridSrc, gridDst, { 0, 0 }, 0.0f, WHITE);
    }

    for (int i = 0; i < 7; ++i) {
        Rectangle srcRec = { TAB_BTN_X, TAB_BTN_Y[i], TAB_BTN_SIZE, TAB_BTN_SIZE };
        Rectangle btnRec;
        if (!state.customLayout) btnRec = { TAB_BTN_X * scaleX, TAB_BTN_Y[i] * scaleY, TAB_BTN_SIZE * scaleX, TAB_BTN_SIZE * scaleY };
        else {
            float availH = std::max(140.0f, winH - topSafeY - margin), gap = 6.0f;
            float btnSz = std::min(tabStripW - 4.0f, (availH - gap * 6.0f) / 7.0f);
            float startY = topSafeY + (availH - (btnSz * 7.0f + gap * 6.0f)) * 0.5f;
            btnRec = { winW - margin - btnSz, startY + (float)i * (btnSz + gap), btnSz, btnSz };
        }
        bool hovered = !splitterBusy && CheckCollisionPointRec(mouseScreen, btnRec), active = ((int)state.activeTab == i);
        if (hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            if ((int)state.activeTab != i) { state.activeTab = (PokedexTab)i; state.infoScrollY = state.infoScrollTargetY = 0.0f; }
            if (state.customLayout && resultRect.height <= COLLAPSE_THRESHOLD) state.splitYRatio = DEFAULT_SPLIT_Y;
            active = true;
        }
        if (active) {
            DrawRoundedBgSlice(state, state.bg1, srcRec, btnRec, TAB_BTN_ROUNDNESS, true);
            DrawRectangleRoundedLinesEx(btnRec, TAB_BTN_ROUNDNESS, 10, 2.5f, GOLD);
        } else {
            if (state.customLayout) DrawRoundedBgSlice(state, state.bg1, srcRec, btnRec, TAB_BTN_ROUNDNESS, false);
            if (hovered) { DrawRectangleRounded(btnRec, TAB_BTN_ROUNDNESS, 10, Color{ 160, 245, 255, 40 });
                           DrawRectangleRoundedLinesEx(btnRec, TAB_BTN_ROUNDNESS, 10, 2.0f, Color{ 160, 245, 255, 210 }); }
        }
    }

    if (rightCollapsed) {
        Rectangle rightStrip = { rightPanelX, topSafeY, rightPanelW, winH - topSafeY - margin };
        DrawRectangleRounded(rightStrip, 0.35f, 8, Color{ 16, 48, 72, 245 });
        DrawRectangleRoundedLinesEx(rightStrip, 0.35f, 8, PANEL_OUTLINE_THICKNESS, PANEL_OUTLINE_COLOR);
        DrawCenteredFitText(state, "<", { rightStrip.x, rightStrip.y + 8.0f, rightStrip.width, 28.0f }, 0.70f, GOLD);
        const char* vLetters = "INFO"; int vfSize = std::max(10, (int)(rightStrip.width * 0.48f));
        float vy = rightStrip.y + rightStrip.height * 0.5f - (float)(4 * (vfSize + 4)) * 0.5f;
        for (int k = 0; k < 4; ++k) {
            char ch[2] = { vLetters[k], '\0' }; Vector2 csz = MeasureAppTextSize(state, ch, vfSize);
            DrawAppText(state, ch, rightStrip.x + (rightStrip.width - csz.x) * 0.5f, vy + (float)k * (vfSize + 4), vfSize, WHITE);
        }
        if (!splitterBusy && CheckCollisionPointRec(mouseScreen, rightStrip) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) state.splitXRatio = DEFAULT_SPLIT_X;
    } else if (state.selectedPokemon != nullptr) {
        const Pokemon& sel = *state.selectedPokemon;
        if (state.selectedHdSpriteId != sel.id || state.selectedHdSpriteIsShiny != state.showShiny) {
            if (state.selectedHdSprite.id != 0) { UnloadTexture(state.selectedHdSprite); state.selectedHdSprite = {}; }
            std::string normalPath = "assets/sprites_hd/" + std::to_string(sel.id) + ".png";
            std::string shinyPath  = "assets/shiny/"      + std::to_string(sel.id) + ".png";
            std::string targetPath = (state.showShiny && FileExists(shinyPath.c_str())) ? shinyPath : normalPath;
            if (FileExists(targetPath.c_str())) {
                state.selectedHdSprite = LoadTexture(targetPath.c_str());
                if (state.selectedHdSprite.id != 0) SetTextureFilter(state.selectedHdSprite, TEXTURE_FILTER_BILINEAR);
            }
            state.selectedHdSpriteId = sel.id; state.selectedHdSpriteIsShiny = state.showShiny;
        }

        std::vector<std::string> activeTypes;
        if (!sel.type.empty() && sel.type != "None") activeTypes.push_back(sel.type);
        if (!sel.second_type.empty() && sel.second_type != "None" && sel.second_type != sel.type) activeTypes.push_back(sel.second_type);

        if (!state.customLayout) {
            Rectangle shinyRec = { SHINY_BTN_X * scaleX, SHINY_BTN_Y * scaleY, SHINY_BTN_W * scaleX, SHINY_BTN_H * scaleY };
            bool shinyHovered  = !splitterBusy && CheckCollisionPointRec(mouseScreen, shinyRec);
            if (shinyHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) state.showShiny = !state.showShiny;
            if (state.showShiny) { DrawRectangleRounded(shinyRec, SHINY_BTN_ROUNDNESS, 8, Color{ 255, 215, 0, 45 }); DrawRectangleRoundedLinesEx(shinyRec, SHINY_BTN_ROUNDNESS, 8, 2.5f, GOLD); }
            else if (shinyHovered) { DrawRectangleRounded(shinyRec, SHINY_BTN_ROUNDNESS, 8, Color{ 255, 255, 255, 35 }); DrawRectangleRoundedLinesEx(shinyRec, SHINY_BTN_ROUNDNESS, 8, 2.0f, Color{ 255, 240, 150, 200 }); }

            DrawCenteredFitText(state, TextFormat("#%03d", sel.id), { ID_BOX_X * scaleX, ID_BOX_Y * scaleY, ID_BOX_W * scaleX, ID_BOX_H * scaleY }, 0.80f, INFO_TEXT_COLOR);
            DrawCenteredFitText(state, sel.name.c_str(), { NAME_BOX_X * scaleX, NAME_BOX_Y * scaleY, NAME_BOX_W * scaleX, NAME_BOX_H * scaleY }, 0.90f, INFO_TEXT_COLOR);

            Rectangle typeBoxRec = { TYPE_BOX_X * scaleX, TYPE_BOX_Y * scaleY, TYPE_BOX_W * scaleX, TYPE_BOX_H * scaleY };
            if (!activeTypes.empty()) {
                float gap = 18.0f * scaleX;
                float iconSize = std::min(typeBoxRec.height * 0.90f, (typeBoxRec.width - gap * (float)(activeTypes.size() - 1)) / (float)activeTypes.size());
                float totalW = iconSize * (float)activeTypes.size() + gap * (float)(activeTypes.size() - 1);
                float startX = typeBoxRec.x + (typeBoxRec.width - totalW) * 0.5f, startY = typeBoxRec.y + (typeBoxRec.height - iconSize) * 0.5f;
                for (size_t i = 0; i < activeTypes.size(); ++i) {
                    Texture2D icon = GetTypeIcon(state, activeTypes[i]);
                    if (icon.id != 0) DrawTexturePro(icon, { 0, 0, (float)icon.width, (float)icon.height }, { startX + (float)i * (iconSize + gap), startY, iconSize, iconSize }, { 0, 0 }, 0.0f, WHITE);
                }
            }
            Texture2D arenaTex = PickArenaForPokemon(state, sel);
            if (arenaTex.id != 0) DrawTexturePro(arenaTex, { 0, 0, (float)arenaTex.width, (float)arenaTex.height },
                                                 { ARENA_BOX_X * scaleX, ARENA_BOX_Y * scaleY, ARENA_BOX_W * scaleX, ARENA_BOX_H * scaleY }, { 0, 0 }, 0.0f, WHITE);
            if (state.selectedHdSprite.id != 0) {
                float boxX = HD_BOX_X * scaleX, boxY = HD_BOX_Y * scaleY, boxW = HD_BOX_SIZE * scaleX, boxH = HD_BOX_SIZE * scaleY;
                float imgW = (float)state.selectedHdSprite.width, imgH = (float)state.selectedHdSprite.height, fit = std::min(boxW / imgW, boxH / imgH);
                DrawTexturePro(state.selectedHdSprite, { 0, 0, imgW, imgH },
                               { boxX + (boxW - imgW * fit) * 0.5f, boxY + (boxH - imgH * fit) * 0.5f, imgW * fit, imgH * fit }, { 0, 0 }, 0.0f, WHITE);
            }
        } else if (mainRect.height <= COLLAPSE_THRESHOLD) {
            DrawRectangleRounded(mainRect, 0.35f, 10, Color{ 16, 48, 72, 245 });
            DrawRectangleRoundedLinesEx(mainRect, 0.35f, 10, PANEL_OUTLINE_THICKNESS, PANEL_OUTLINE_COLOR);
            float pad = 8.0f, iconSz = std::max(14.0f, mainRect.height - 8.0f);
            float typesW = activeTypes.empty() ? 0.0f : ((iconSz + 4.0f) * (float)activeTypes.size() + 6.0f);
            DrawCenteredFitText(state, TextFormat("v  #%03d | %s%s", sel.id, sel.name.c_str(), state.showShiny ? " [SHINY]" : ""),
                                { mainRect.x + pad, mainRect.y, std::max(40.0f, mainRect.width - typesW - pad * 2.0f), mainRect.height }, 0.60f, WHITE);
            for (size_t i = 0; i < activeTypes.size(); ++i) {
                Texture2D icon = GetTypeIcon(state, activeTypes[i]);
                if (icon.id != 0) DrawTexturePro(icon, { 0, 0, (float)icon.width, (float)icon.height },
                                                 { mainRect.x + mainRect.width - typesW + (float)i * (iconSz + 4.0f), mainRect.y + (mainRect.height - iconSz) * 0.5f, iconSz, iconSz }, { 0, 0 }, 0.0f, WHITE);
            }
            if (!splitterBusy && CheckCollisionPointRec(mouseScreen, mainRect) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) state.splitYRatio = DEFAULT_SPLIT_Y;
        } else {
            float mr = CalcRoundness(24.0f, mainRect.width, mainRect.height);
            DrawRectangleRounded(mainRect, mr, 14, Color{ 6, 229, 255, 0 });
            DrawRectangleRoundedLinesEx(mainRect, mr, 14, PANEL_OUTLINE_THICKNESS, PANEL_OUTLINE_COLOR);

            float pad = std::clamp(std::min(mainRect.width, mainRect.height) * 0.035f, 6.0f, 16.0f);
            float headerH = std::clamp(mainRect.height * 0.14f, 22.0f, 64.0f), idW = std::clamp(mainRect.width * 0.24f, 48.0f, 150.0f);
            Rectangle idRec = { mainRect.x + pad, mainRect.y + pad, idW, headerH };
            Rectangle nameRec = { idRec.x + idRec.width + 6.0f, mainRect.y + pad, std::max(40.0f, mainRect.width - idW - pad * 2.0f - 6.0f), headerH };
            DrawRectangleRounded(idRec, 0.35f, 8, Color{ 22, 62, 94, 220 }); DrawRectangleRounded(nameRec, 0.35f, 8, Color{ 22, 62, 94, 220 });
            DrawCenteredFitText(state, TextFormat("#%03d", sel.id), idRec, 0.83f, WHITE); DrawCenteredFitText(state, sel.name.c_str(), nameRec, 0.83f, WHITE);

            float ctrlY = mainRect.y + pad + headerH + 6.0f, iconSz = std::min(std::clamp(mainRect.height * 0.13f, 20.0f, 54.0f), mainRect.width * 0.14f);
            for (size_t i = 0; i < activeTypes.size(); ++i) {
                Texture2D icon = GetTypeIcon(state, activeTypes[i]);
                if (icon.id != 0) DrawTexturePro(icon, { 0, 0, (float)icon.width, (float)icon.height }, { mainRect.x + pad + (float)i * (iconSz + 6.0f), ctrlY, iconSz, iconSz }, { 0, 0 }, 0.0f, WHITE);
            }
            Rectangle shinyRec = { mainRect.x + mainRect.width - pad - iconSz * 1.15f, ctrlY, iconSz * 1.15f, iconSz };
            bool shinyHovered  = !splitterBusy && CheckCollisionPointRec(mouseScreen, shinyRec);
            if (shinyHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) state.showShiny = !state.showShiny;
            DrawRoundedBgSlice(state, state.bg1, { SHINY_BTN_X, SHINY_BTN_Y, SHINY_BTN_W, SHINY_BTN_H }, shinyRec, SHINY_BTN_ROUNDNESS, false);
            if (state.showShiny) { DrawRectangleRounded(shinyRec, SHINY_BTN_ROUNDNESS, 8, Color{ 255, 215, 0, 55 }); DrawRectangleRoundedLinesEx(shinyRec, SHINY_BTN_ROUNDNESS, 8, 2.5f, GOLD); }
            else if (shinyHovered) DrawRectangleRoundedLinesEx(shinyRec, SHINY_BTN_ROUNDNESS, 8, 2.0f, Color{ 255, 240, 150, 220 });

            float stageTop = ctrlY + iconSz + 4.0f, stageH = std::max(10.0f, (mainRect.y + mainRect.height - pad) - stageTop), stageW = mainRect.width - pad * 2.0f;
            if (stageH > 20.0f) {
                Texture2D arenaTex = PickArenaForPokemon(state, sel);
                if (arenaTex.id != 0) {
                    float arenaW = std::min(stageW, stageH * 2.75f), arenaH = std::min(stageH * 0.56f, arenaW * (ARENA_BOX_H / ARENA_BOX_W));
                    DrawTexturePro(arenaTex, { 0, 0, (float)arenaTex.width, (float)arenaTex.height },
                                   { mainRect.x + (mainRect.width - arenaW) * 0.5f, stageTop + stageH - arenaH, arenaW, arenaH }, { 0, 0 }, 0.0f, WHITE);
                }
                if (state.selectedHdSprite.id != 0) {
                    float imgW = (float)state.selectedHdSprite.width, imgH = (float)state.selectedHdSprite.height;
                    float fit = std::min((stageW * 0.90f) / imgW, (stageH * 0.96f) / imgH);
                    DrawTexturePro(state.selectedHdSprite, { 0, 0, imgW, imgH },
                                   { mainRect.x + (mainRect.width - imgW * fit) * 0.5f, stageTop + (stageH - imgH * fit) * 0.52f, imgW * fit, imgH * fit }, { 0, 0 }, 0.0f, WHITE);
                }
            }
        }
        RenderInfoPanel(state, app, sel, resultRect, resultRadiusPx, state.customLayout, mouseScreen, splitterBusy);
    }

    {
        bool vActive = state.draggingSplitX || hoverVSplit;
        Color vCol   = vActive ? GOLD : (state.customLayout ? Color{ 120, 215, 240, 140 } : Color{ 160, 235, 255, 45 });
        float vW     = vActive ? 5.0f : 3.0f;
        float vTop   = gridViewRect.y + gridRadiusPx;
        float vBot   = gridViewRect.y + gridViewRect.height - gridRadiusPx;
        float vLen   = std::max(24.0f, vBot - vTop);
        float vGripH = std::min(vLen, std::clamp(winH * 0.14f, 36.0f, 110.0f));
        if (state.customLayout || vActive) {
            DrawRectangleRounded({ splitX - vW * 0.5f, vTop, vW, vLen }, 1.0f, 4,
                                 vActive ? Color{ 255, 215, 0, 120 } : Color{ 120, 215, 240, 55 });
        }
        DrawRectangleRounded({ splitX - (vW + 1.0f) * 0.5f, vTop + (vLen - vGripH) * 0.5f, vW + 1.0f, vGripH }, 1.0f, 6, vCol);

        if (!rightCollapsed) {
            bool hActive = state.draggingSplitY || hoverHSplit;
            Color hCol   = hActive ? GOLD : (state.customLayout ? Color{ 120, 215, 240, 140 } : Color{ 160, 235, 255, 45 });
            float hH = hActive ? 5.0f : 3.0f, hGripW = std::clamp(resultRect.width * 0.22f, 36.0f, 110.0f);
            if (state.customLayout || hActive) DrawRectangleRounded({ resultRect.x, splitY - hH * 0.5f, std::max(10.0f, resultRect.width), hH }, 1.0f, 4, hActive ? Color{ 255, 215, 0, 120 } : Color{ 140, 241, 255, 55 });
            DrawRectangleRounded({ resultRect.x + (resultRect.width - hGripW) * 0.5f, splitY - (hH + 1.0f) * 0.5f, hGripW, hH + 1.0f }, 1.0f, 6, hCol);
        }
    }

    rlImGuiBegin();
    ImGui::SetNextWindowPos(ImVec2(winW - 6.0f, 6.0f), ImGuiCond_Always, ImVec2(1.0f, 0.0f));
    ImGui::Begin("PokedexQuickBar", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove);
        if (ImGui::SmallButton(state.isPinned ? "Pinned" : "Pin")) ToggleWindowPin(state);
        ImGui::SameLine(); if (ImGui::SmallButton(state.isNdsCompact ? "Full" : "NDS")) ToggleNdsCompactSize(state);
        ImGui::SameLine(); if (ImGui::SmallButton(state.isBorderless ? "Bar" : "NoBar")) ToggleWindowBorderless(state);
        if (state.customLayout) { ImGui::SameLine(); if (ImGui::SmallButton("Reset")) ResetPokedexLayout(state); }
        ImGui::SameLine(); if (ImGui::SmallButton("Menu")) state.currentScreen = SCREEN_MAIN_MENU;
    ImGui::End();
    if (state.showDebugBoxes) {
        ImDrawList* fg = ImGui::GetForegroundDrawList();
        auto drawGuide = [&](Rectangle r, ImU32 col, const char* tag, float rad = 0.0f) {
            fg->AddRect(ImVec2(r.x, r.y), ImVec2(r.x + r.width, r.y + r.height), col, rad, rad > 0.0f ? ImDrawFlags_RoundCornersAll : 0, 2.0f);
            fg->AddText(ImVec2(r.x + 4.0f, r.y + 2.0f), col, tag);
        };
        drawGuide(searchScreenRec, IM_COL32(80, 255, 220, 255), "SEARCH BAR", searchRadiusPx);
        drawGuide(gridViewRect,    IM_COL32(255, 60, 60, 255),  "4x4 GRID",   gridRadiusPx);
        drawGuide(mainRect,        IM_COL32(255, 80, 255, 255), "MAIN DISPLAY");
        drawGuide(resultRect,      IM_COL32(255, 100, 180, 255),"RESULT BOX", resultRadiusPx);
    }
    rlImGuiEnd();
}

// =========================================================================
// SCREEN 2: MOVES & POKEBALLS (bg2.png + bg2.1.png + card.png 240x67!)
// =========================================================================
static void RenderMovesScreen(UIState& state, Brain& app) {
    if (state.bg2.width == 0 || state.bg2.height == 0) {
        DrawAppText(state, "ERROR: Could not load assets/bg/bg2.png", 40, 40, 24, RED);
        rlImGuiBegin();
        ImGui::SetNextWindowPos(ImVec2(40, 90));
        ImGui::Begin("Bg2Missing", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar);
            if (ImGui::Button("<< Main Menu", ImVec2(160, 36))) state.currentScreen = SCREEN_MAIN_MENU;
        ImGui::End();
        rlImGuiEnd();
        return;
    }

    float winW = (float)GetScreenWidth(), winH = (float)GetScreenHeight();
    float scaleX = winW / (float)state.bg2.width, scaleY = winH / (float)state.bg2.height, avgScale = (scaleX + scaleY) * 0.5f;
    Vector2 mouseScreen = GetMousePosition();
    bool inQuickBarZone = (mouseScreen.y < 32.0f && mouseScreen.x > winW - 285.0f);

    float margin = std::max(6.0f, 10.0f * avgScale), rightEdgeMax = winW - margin;
    float minSplitX = margin + MIN_SINGLE_LINE_PX + 6.0f, maxSplitX = std::max(minSplitX + 10.0f, rightEdgeMax - MIN_SINGLE_LINE_PX - 6.0f);
    float splitX = std::clamp(state.movesSplitXRatio * winW, minSplitX, maxSplitX);

    float mvTopEst = state.movesCustomLayout
        ? (margin + std::clamp(winH * 0.068f, 28.0f, 54.0f) + 8.0f + 28.0f)
        : (std::max(MOVES_LEFT_Y + MOVES_LEFT_RADIUS, MOVES_RIGHT_Y + MOVES_RIGHT_RADIUS) * scaleY);
    float mvBotEst = state.movesCustomLayout
        ? (winH - margin - 28.0f)
        : (std::min(MOVES_LEFT_Y + MOVES_LEFT_H - MOVES_LEFT_RADIUS, MOVES_RIGHT_Y + MOVES_RIGHT_H - MOVES_RIGHT_RADIUS) * scaleY);
    Rectangle vSplitHit = { splitX - SPLITTER_HIT_HALF, mvTopEst, SPLITTER_HIT_HALF * 2.0f, std::max(24.0f, mvBotEst - mvTopEst) };
    bool hoverVSplit = !inQuickBarZone && CheckCollisionPointRec(mouseScreen, vSplitHit);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && hoverVSplit) {
        double now = GetTime();
        if (now - state.lastMovesSplitXClick < 0.30) ResetMovesLayout(state);
        else { state.draggingMovesSplitX = true; state.movesCustomLayout = true; }
        state.lastMovesSplitXClick = now;
    }
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) state.draggingMovesSplitX = false;
    if (state.draggingMovesSplitX) {
        splitX = std::clamp(mouseScreen.x, minSplitX, maxSplitX);
        state.movesSplitXRatio = splitX / winW;
        if (std::fabs(state.movesSplitXRatio - MOVES_DEFAULT_SPLIT_X) < 0.012f) state.movesSplitXRatio = MOVES_DEFAULT_SPLIT_X;
    }

    SetMouseCursor((state.draggingMovesSplitX || hoverVSplit) ? MOUSE_CURSOR_RESIZE_EW : MOUSE_CURSOR_DEFAULT);
    bool splitterBusy = state.draggingMovesSplitX || hoverVSplit || inQuickBarZone;

    float topSafeY    = state.movesCustomLayout ? 34.0f : (MOVES_RIGHT_Y * scaleY);
    float leftW         = std::max(MIN_SINGLE_LINE_PX, splitX - margin - 6.0f);
    float rightPanelX   = splitX + 6.0f;
    float rightPanelW   = std::max(MIN_SINGLE_LINE_PX, rightEdgeMax - rightPanelX);
    bool leftCollapsed  = state.movesCustomLayout && (leftW <= COLLAPSE_THRESHOLD);
    bool rightCollapsed = state.movesCustomLayout && (rightPanelW <= COLLAPSE_THRESHOLD);

    Rectangle searchScreenRec, leftPanelRect, rightPanelRect;
    float     searchRadiusPx,  leftRadiusPx,  rightRadiusPx;

    if (!state.movesCustomLayout) {
        searchScreenRec = { SEARCH_BOX_X * scaleX, SEARCH_BOX_Y * scaleY, SEARCH_BOX_W * scaleX, SEARCH_BOX_H * scaleY };
        searchRadiusPx  = SEARCH_BOX_RADIUS * avgScale;

        leftPanelRect   = { std::round(MOVES_LEFT_X * scaleX), std::round(MOVES_LEFT_Y * scaleY),
                            std::max(1.0f, std::round(MOVES_LEFT_W * scaleX)), std::max(1.0f, std::round(MOVES_LEFT_H * scaleY)) };
        leftRadiusPx    = MOVES_LEFT_RADIUS * avgScale;

        rightPanelRect  = { std::round(MOVES_RIGHT_X * scaleX), std::round(MOVES_RIGHT_Y * scaleY),
                            std::max(1.0f, std::round(MOVES_RIGHT_W * scaleX)), std::max(1.0f, std::round(MOVES_RIGHT_H * scaleY)) };
        rightRadiusPx   = MOVES_RIGHT_RADIUS * avgScale;
    } else {
        float searchH   = std::clamp(winH * 0.068f, 28.0f, 54.0f);
        searchScreenRec = { margin, margin, leftW, searchH };
        searchRadiusPx  = searchH * 0.48f;

        leftPanelRect   = { std::round(margin), std::round(margin + searchH + 8.0f),
                            std::max(1.0f, std::round(leftW)), std::max(30.0f, std::round(winH - (margin + searchH + 8.0f) - margin)) };
        leftRadiusPx    = std::min(28.0f, std::min(leftPanelRect.width, leftPanelRect.height) * 0.14f);

        rightPanelRect  = { std::round(rightPanelX), std::round(topSafeY),
                            std::max(1.0f, std::round(rightPanelW)), std::max(30.0f, std::round(winH - topSafeY - margin)) };
        rightRadiusPx   = std::min(28.0f, std::min(rightPanelRect.width, rightPanelRect.height) * 0.14f);
    }

    // ---------------------------------------------------------------------
    // 1. LIVE SEARCH BAR INPUT
    // ---------------------------------------------------------------------
    Rectangle clearRec{};
    bool mouseInSearch = false;
    bool mouseInClear  = false;
    if (UpdateSearchBarInput(state.movesSearchText, state.movesSearchFocused, searchScreenRec, searchRadiusPx,
                             clearRec, mouseInSearch, mouseInClear, mouseScreen, leftCollapsed || splitterBusy)) {
        RefreshMovesAndBallsFilter(state, app);
    }

    // ---------------------------------------------------------------------
    // 2. RENDER LEFT PANEL (2-Column card.png Grid + ALL/MOVES/POKEBALLS Pills)
    // ---------------------------------------------------------------------
    int listW = std::max(1, (int)std::round(leftPanelRect.width));
    int listH = std::max(1, (int)std::round(leftPanelRect.height));

    if (!leftCollapsed) {
        if (state.movesListTarget.id == 0 ||
            state.movesListTarget.texture.width  != listW ||
            state.movesListTarget.texture.height != listH) {
            if (state.movesListTarget.id != 0) UnloadRenderTexture(state.movesListTarget);
            state.movesListTarget = LoadRenderTexture(listW, listH);
            SetTextureFilter(state.movesListTarget.texture, TEXTURE_FILTER_POINT);
        }

        bool mouseInList = !splitterBusy &&
                           IsPointInRoundedRect(mouseScreen, leftPanelRect.x, leftPanelRect.y,
                                                leftPanelRect.width, leftPanelRect.height, leftRadiusPx);
        Vector2 localMouse = { mouseScreen.x - leftPanelRect.x, mouseScreen.y - leftPanelRect.y };

        float baseLeftW   = MOVES_LEFT_W * scaleX;
        bool  stackPills  = state.movesCustomLayout && ((float)listW <= baseLeftW * 0.52f || (float)listW < 220.0f);
        bool  singleCol   = state.movesCustomLayout && ((float)listW < baseLeftW - 8.0f || (float)listW < 420.0f);

        float padX        = std::clamp((float)listW * 0.042f, 8.0f, 34.0f);
        float padTop      = std::clamp((float)listH * 0.025f, 10.0f, 26.0f);
        float filterBtnH  = std::clamp((float)listH * 0.052f, 22.0f, 34.0f);
        float pillGap     = 6.0f;
        float filterAreaH = stackPills ? (filterBtnH * 3.0f + pillGap * 2.0f) : filterBtnH;
        float cardsTopY   = padTop + filterAreaH + 10.0f;

        // Single vertical column when left panel is resized smaller; 2 side-by-side at normal size (3 if super wide!)
        int   cols    = singleCol ? 1 : (((float)listW > 880.0f) ? 3 : 2);
        float gapX    = std::clamp((float)listW * 0.024f, 6.0f, 22.0f);
        float gapY    = std::clamp((float)listW * 0.020f, 6.0f, 18.0f);
        float cardW   = std::max(40.0f, ((float)listW - padX * 2.0f - gapX * (float)(cols - 1)) / (float)cols);
        float cardH   = cardW * (MCARD_NATIVE_H / MCARD_NATIVE_W);
        float rowStep = cardH + gapY;

        int totalRows       = ((int)state.movesList.size() + cols - 1) / cols;
        float totalContentH = cardsTopY + (float)totalRows * rowStep + padTop * 2.0f;
        float maxScrollY    = std::max(0.0f, totalContentH - (float)listH);

        if (mouseInList) {
            float wheel = GetMouseWheelMove();
            if (wheel != 0.0f) state.movesListScrollTargetY -= wheel * (cardH * 1.15f);
        }
        state.movesListScrollTargetY = std::clamp(state.movesListScrollTargetY, 0.0f, maxScrollY);
        state.movesListScrollY += (state.movesListScrollTargetY - state.movesListScrollY) * std::min(1.0f, GetFrameTime() * 14.0f);

        bool filterChanged = false;
        BeginTextureMode(state.movesListTarget);
            ClearBackground(BLANK);

            if (state.movesList.empty()) {
                Rectangle msgBox = { padX, cardsTopY + 30.0f, (float)listW - padX * 2.0f, 44.0f };
                DrawCenteredFitText(state, "No matching Moves or Pokeballs", msgBox, 0.45f, WHITE);
            }

            for (size_t idx = 0; idx < state.movesList.size(); ++idx) {
                int row = (int)(idx / cols);
                int col = (int)(idx % cols);

                float lx = padX + (float)col * (cardW + gapX);
                float ly = cardsTopY + (float)row * rowStep - state.movesListScrollY;
                if (ly + cardH < cardsTopY - 6.0f || ly > (float)listH) continue;

                const MoveOrBallEntry& item = state.movesList[idx];
                Rectangle cardRec = { lx, ly, cardW, cardH };

                bool underFilterBar = (localMouse.y < cardsTopY - 2.0f);
                bool isHovered      = mouseInList && !underFilterBar && CheckCollisionPointRec(localMouse, cardRec);
                bool isSelected     = (item.isBall == state.selectedMoveOrBall.isBall &&
                                       item.move   == state.selectedMoveOrBall.move &&
                                       item.ball   == state.selectedMoveOrBall.ball);

                if (isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    state.selectedMoveOrBall     = item;
                    state.movesInfoScrollY       = 0.0f;
                    state.movesInfoScrollTargetY = 0.0f;
                    isSelected = true;
                }

                DrawMoveOrBallCard(state, item, cardRec, isHovered, isSelected);
            }

            // Sticky filter pills: Horizontal row normally -> Vertical stack at <=50% panel width!
            const char* filterLabels[3] = { "ALL", "MOVES", "POKEBALLS" };
            float pillW = stackPills
                ? ((float)listW - padX * 2.0f)
                : (((float)listW - padX * 2.0f - pillGap * 2.0f) / 3.0f);

            for (int f = 0; f < 3; ++f) {
                Rectangle pillRec = stackPills
                    ? Rectangle{ padX, padTop + (float)f * (filterBtnH + pillGap), pillW, filterBtnH }
                    : Rectangle{ padX + (float)f * (pillW + pillGap), padTop, pillW, filterBtnH };

                bool pHov = mouseInList && CheckCollisionPointRec(localMouse, pillRec);
                bool pAct = ((int)state.movesFilterMode == f);

                if (pHov && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !pAct) {
                    state.movesFilterMode = (MovesFilterMode)f;
                    filterChanged         = true;
                    pAct                  = true;
                }

                Color bgCol = pAct ? MCARD_ORANGE_ACC : (pHov ? Color{ 255, 165, 65, 220 } : Color{ 70, 35, 10, 195 });
                DrawRectangleRounded(pillRec, 0.45f, 8, bgCol);
                DrawRectangleRoundedLinesEx(pillRec, 0.45f, 8, pAct ? 2.0f : 1.2f, pAct ? GOLD : MCARD_ORANGE_HOVER);
                DrawCenteredFitText(state, filterLabels[f], pillRec, 0.56f, WHITE);
            }
        EndTextureMode();
        
        if (filterChanged) {
            RefreshMovesAndBallsFilter(state, app);
        }
    }

    // ---------------------------------------------------------------------
    // 3. RENDER RIGHT PANEL (Full Move / Pokéball Details — Scrollable & Scaled!)
    // ---------------------------------------------------------------------
    int infoW = std::max(1, (int)std::round(rightPanelRect.width));
    int infoH = std::max(1, (int)std::round(rightPanelRect.height));

    if (!rightCollapsed) {
        if (state.movesInfoTarget.id == 0 ||
            state.movesInfoTarget.texture.width  != infoW ||
            state.movesInfoTarget.texture.height != infoH) {
            if (state.movesInfoTarget.id != 0) UnloadRenderTexture(state.movesInfoTarget);
            state.movesInfoTarget = LoadRenderTexture(infoW, infoH);
            SetTextureFilter(state.movesInfoTarget.texture, TEXTURE_FILTER_POINT);
        }

        bool mouseInInfo = !splitterBusy &&
                           IsPointInRoundedRect(mouseScreen, rightPanelRect.x, rightPanelRect.y,
                                                rightPanelRect.width, rightPanelRect.height, rightRadiusPx);

        float wScale = (float)infoW / 460.0f;
        float hScale = (float)infoH / 380.0f;
        float pScale = std::clamp(std::sqrt(std::max(0.05f, wScale * hScale)), 0.50f, 1.95f);
        pScale       = std::min(pScale, std::max(0.50f, wScale * 1.35f));

        if (mouseInInfo) {
            float wheel = GetMouseWheelMove();
            if (wheel != 0.0f) state.movesInfoScrollTargetY -= wheel * (INFO_SCROLL_SPD * std::max(0.65f, pScale));
        }

        float maxScroll = std::max(0.0f, state.movesInfoContentHeight - (float)infoH);
        state.movesInfoScrollTargetY = std::clamp(state.movesInfoScrollTargetY, 0.0f, maxScroll);
        state.movesInfoScrollY += (state.movesInfoScrollTargetY - state.movesInfoScrollY) * std::min(1.0f, GetFrameTime() * 14.0f);

        int   fHeader   = std::max(14, (int)std::round(32.0f * pScale));
        int   fTitle    = std::max(11, (int)std::round((float)RESULT_FONT_TITLE * pScale));
        int   fBody     = std::max(10, (int)std::round((float)RESULT_FONT_BODY  * pScale));
        float padX      = std::max(16.0f, std::round(38.0f * std::min(1.4f, pScale)));
        float padY      = std::max(14.0f, std::round(32.0f * std::min(1.4f, pScale)));
        float innerW    = std::max(40.0f, (float)infoW - padX * 2.0f);
        float titleStep = (float)fTitle + 8.0f;
        float bodyStep  = (float)fBody  + 8.0f;
        float startY    = padY - state.movesInfoScrollY;
        float curY      = startY;

        BeginTextureMode(state.movesInfoTarget);
            ClearBackground(BLANK);

            if (!state.selectedMoveOrBall.isBall && state.selectedMoveOrBall.move != nullptr) {
                const Moves& m = *state.selectedMoveOrBall.move;

                float bigIcon = std::clamp(64.0f * pScale, 34.0f, 92.0f);
                Texture2D typeIcon = GetTypeIcon(state, m.type);
                if (typeIcon.id != 0) {
                    DrawTexturePro(typeIcon, { 0, 0, (float)typeIcon.width, (float)typeIcon.height },
                                   { padX, curY, bigIcon, bigIcon }, { 0, 0 }, 0.0f, WHITE);
                }

                float headX = padX + bigIcon + 14.0f;
                DrawAppText(state, TextFormat("MOVE #%03d", m.id), headX, curY, fBody, MCARD_ORANGE_ACC);
                DrawWrappedText(state, m.name, headX, curY + (float)fBody + 4.0f, std::max(40.0f, innerW - bigIcon - 14.0f), fHeader, RESULT_TEXT_MAIN);
                curY += std::max(bigIcon, (float)fBody + (float)fHeader + 10.0f) + 14.0f;

                DrawLineEx({ padX, curY }, { padX + innerW, curY }, 2.0f, MOVES_OUTLINE_COLOR);
                curY += 14.0f;

                DrawAppText(state, TextFormat("Type:      %s", m.type.c_str()), padX, curY, fBody, RESULT_TEXT_MAIN);
                curY += bodyStep;

                const char* catLabel = "Category:  ";
                DrawAppText(state, catLabel, padX, curY, fBody, RESULT_TEXT_MAIN);
                float catX = padX + MeasureAppTextSize(state, catLabel, fBody).x + 2.0f;
                Texture2D catIcon = GetCategoryIcon(state, m.category);
                if (catIcon.id != 0) {
                    float catH = (float)fBody + 8.0f;
                    DrawTexturePro(catIcon, { 0, 0, (float)catIcon.width, (float)catIcon.height },
                                   { catX, curY - 3.0f, catH * 1.45f, catH }, { 0, 0 }, 0.0f, WHITE);
                } else {
                    DrawAppText(state, m.category.c_str(), catX, curY, fBody, MCARD_ORANGE_ACC);
                }
                curY += bodyStep + 6.0f;

                DrawAppText(state, "MOVE STATS", padX, curY, fTitle, MCARD_ORANGE_ACC);
                curY += titleStep;

                curY = DrawWrappedText(state, TextFormat("Power:     %d    |    Accuracy:  %d%%", m.power, m.accuracy), padX, curY, innerW, fBody, RESULT_TEXT_MAIN);
                curY = DrawWrappedText(state, TextFormat("PP:        %d    |    Priority:  %d",   m.pp, m.priority),    padX, curY, innerW, fBody, RESULT_TEXT_MAIN);
                curY = DrawWrappedText(state, TextFormat("Rating:    %.1f", m.rating), padX, curY, innerW, fBody, RESULT_TEXT_GOLD);
                curY += 12.0f;

                DrawAppText(state, "DESCRIPTION", padX, curY, fTitle, MCARD_ORANGE_ACC);
                curY += titleStep;
                std::string desc = m.discription.empty() ? "No description available." : m.discription;
                curY = DrawWrappedText(state, desc, padX, curY, innerW, fBody, RESULT_TEXT_MAIN);
            } else if (state.selectedMoveOrBall.isBall && state.selectedMoveOrBall.ball != nullptr) {
                const Pokeballs& b = *state.selectedMoveOrBall.ball;

                float bigIcon = std::clamp(70.0f * pScale, 36.0f, 96.0f);
                Rectangle ballDst = { padX, curY, bigIcon, bigIcon };
                Texture2D ballTex = GetPokeballIcon(state, b.ball_name);
                if (ballTex.id != 0) {
                    DrawTexturePro(ballTex, { 0, 0, (float)ballTex.width, (float)ballTex.height }, ballDst, { 0, 0 }, 0.0f, WHITE);
                } else {
                    DrawFallbackPokeball(ballDst);
                }

                float headX = padX + bigIcon + 14.0f;
                DrawAppText(state, TextFormat("POKEBALL #%02d", b.ball_id), headX, curY, fBody, MCARD_ORANGE_ACC);
                DrawWrappedText(state, b.ball_name, headX, curY + (float)fBody + 4.0f, std::max(40.0f, innerW - bigIcon - 14.0f), fHeader, RESULT_TEXT_MAIN);
                curY += std::max(bigIcon, (float)fBody + (float)fHeader + 10.0f) + 14.0f;

                DrawLineEx({ padX, curY }, { padX + innerW, curY }, 2.0f, MOVES_OUTLINE_COLOR);
                curY += 14.0f;

                DrawAppText(state, "CATCH RATE & MULTIPLIERS", padX, curY, fTitle, MCARD_ORANGE_ACC);
                curY += titleStep;

                curY = DrawWrappedText(state, TextFormat("Base Catch Rate:         %.1fx", b.base_multi),          padX, curY, innerW, fBody, RESULT_TEXT_MAIN);
                curY = DrawWrappedText(state, TextFormat("Conditional Catch Rate:  %.1fx", b.conditional_multi),   padX, curY, innerW, fBody, RESULT_TEXT_GOLD);
                curY = DrawWrappedText(state, TextFormat("Effect Type:             %s",    b.effect_type.c_str()), padX, curY, innerW, fBody, RESULT_TEXT_MAIN);
                curY += 12.0f;

                DrawAppText(state, "CONDITION / EFFECT", padX, curY, fTitle, MCARD_ORANGE_ACC);
                curY += titleStep;
                std::string cond = b.condition.empty() ? "Standard catch rate." : b.condition;
                curY = DrawWrappedText(state, cond, padX, curY, innerW, fBody, RESULT_TEXT_MAIN);
            } else {
                DrawAppText(state, "Select a Move or Pokeball card on the left.", padX, curY, fBody, RESULT_TEXT_MUTED);
                curY += bodyStep;
            }
        EndTextureMode();

        state.movesInfoContentHeight = (curY - startY) + padY * 2.0f;
    }

    // ---------------------------------------------------------------------
    // 4. DRAW BACKGROUND (bg2.png normally; bg2.1.png when resizing!)
    // ---------------------------------------------------------------------
    if (state.movesCustomLayout) {
        Texture2D resizedBg = (state.bg2Resized.id != 0) ? state.bg2Resized : state.bg1Resized;
        if (resizedBg.id != 0) {
            DrawTexturePro(resizedBg,
                           { 0, 0, (float)resizedBg.width, (float)resizedBg.height },
                           { 0, 0, winW, winH }, { 0, 0 }, 0.0f, WHITE);
        } else {
            DrawRectangle(0, 0, (int)winW, (int)winH, Color{ 245, 145, 45, 255 });
        }
    } else {
        DrawTexturePro(state.bg2,
                       { 0, 0, (float)state.bg2.width, (float)state.bg2.height },
                       { 0, 0, winW, winH }, { 0, 0 }, 0.0f, WHITE);
    }

    // ---------------------------------------------------------------------
    // 5. BLIT LEFT PANEL (Search Bar + Rounded-Clipped Card List)
    // ---------------------------------------------------------------------
    if (leftCollapsed) {
        Rectangle leftStrip = { margin, margin, leftW, winH - margin * 2.0f };
        DrawRectangleRounded(leftStrip, 0.35f, 8, Color{ 95, 42, 8, 245 });
        DrawRectangleRoundedLinesEx(leftStrip, 0.35f, 8, PANEL_OUTLINE_THICKNESS, MOVES_OUTLINE_COLOR);

        DrawCenteredFitText(state, ">", { leftStrip.x, leftStrip.y + 8.0f, leftStrip.width, 28.0f }, 0.70f, GOLD);
        const char* vLetters = "LIST";
        int vfSize = std::max(10, (int)(leftStrip.width * 0.48f));
        float vy   = leftStrip.y + leftStrip.height * 0.5f - (float)(4 * (vfSize + 4)) * 0.5f;
        for (int k = 0; k < 4; ++k) {
            char ch[2] = { vLetters[k], '\0' };
            Vector2 csz = MeasureAppTextSize(state, ch, vfSize);
            DrawAppText(state, ch, leftStrip.x + (leftStrip.width - csz.x) * 0.5f, vy + (float)k * (vfSize + 4), vfSize, WHITE);
        }

        if (!splitterBusy && CheckCollisionPointRec(mouseScreen, leftStrip) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            state.movesSplitXRatio = MOVES_DEFAULT_SPLIT_X;
        }
    } else {
        DrawSearchBarVisual(state, state.movesSearchText, state.movesSearchFocused,
                            searchScreenRec, searchRadiusPx, clearRec,
                            mouseInSearch, mouseInClear, state.movesCustomLayout,
                            "Search Moves & Pokeballs...", MOVES_OUTLINE_COLOR, MCARD_ORANGE_HOVER);

        if (state.movesCustomLayout) {
            float lr = CalcRoundness(leftRadiusPx, leftPanelRect.width, leftPanelRect.height);
            DrawRectangleRounded(leftPanelRect, lr, 14, Color{ 245, 130, 35, 0 });
            DrawRectangleRoundedLinesEx(leftPanelRect, lr, 14, PANEL_OUTLINE_THICKNESS, MOVES_OUTLINE_COLOR);
        }

        Rectangle listSrc = { 0, 0, (float)listW, -(float)listH };
        Rectangle listDst = { leftPanelRect.x, leftPanelRect.y, (float)listW, (float)listH };

        if (state.roundClipShader.id != 0) {
            float rectSize[2] = { (float)listW, (float)listH };
            SetShaderValue(state.roundClipShader, state.locClipRectSize, rectSize,      SHADER_UNIFORM_VEC2);
            SetShaderValue(state.roundClipShader, state.locClipRadius,   &leftRadiusPx, SHADER_UNIFORM_FLOAT);

            BeginShaderMode(state.roundClipShader);
                DrawTexturePro(state.movesListTarget.texture, listSrc, listDst, { 0, 0 }, 0.0f, WHITE);
            EndShaderMode();
        } else {
            DrawTexturePro(state.movesListTarget.texture, listSrc, listDst, { 0, 0 }, 0.0f, WHITE);
        }
    }

    // ---------------------------------------------------------------------
    // 6. BLIT RIGHT PANEL (Semi-Transparent 170 Result Box + Orange Border!)
    // ---------------------------------------------------------------------
    if (rightCollapsed) {
        Rectangle rightStrip = { rightPanelX, topSafeY, rightPanelW, winH - topSafeY - margin };
        DrawRectangleRounded(rightStrip, 0.35f, 8, Color{ 95, 42, 8, 245 });
        DrawRectangleRoundedLinesEx(rightStrip, 0.35f, 8, PANEL_OUTLINE_THICKNESS, MOVES_OUTLINE_COLOR);

        DrawCenteredFitText(state, "<", { rightStrip.x, rightStrip.y + 8.0f, rightStrip.width, 28.0f }, 0.70f, GOLD);
        const char* vLetters = "VIEW";
        int vfSize = std::max(10, (int)(rightStrip.width * 0.48f));
        float vy   = rightStrip.y + rightStrip.height * 0.5f - (float)(4 * (vfSize + 4)) * 0.5f;
        for (int k = 0; k < 4; ++k) {
            char ch[2] = { vLetters[k], '\0' };
            Vector2 csz = MeasureAppTextSize(state, ch, vfSize);
            DrawAppText(state, ch, rightStrip.x + (rightStrip.width - csz.x) * 0.5f, vy + (float)k * (vfSize + 4), vfSize, WHITE);
        }

        if (!splitterBusy && CheckCollisionPointRec(mouseScreen, rightStrip) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            state.movesSplitXRatio = MOVES_DEFAULT_SPLIT_X;
        }
    } else {
        if (state.movesCustomLayout) {
            float rr = CalcRoundness(rightRadiusPx, rightPanelRect.width, rightPanelRect.height);
            DrawRectangleRounded(rightPanelRect, rr, 14, RESULT_BOX_BG_COLOR); // Alpha = 170 semi-transparent!
            DrawRectangleRoundedLinesEx(rightPanelRect, rr, 14, PANEL_OUTLINE_THICKNESS, MOVES_OUTLINE_COLOR);
        }

        Rectangle infoSrc = { 0, 0, (float)infoW, -(float)infoH };
        Rectangle infoDst = { rightPanelRect.x, rightPanelRect.y, (float)infoW, (float)infoH };

        if (state.roundClipShader.id != 0) {
            float rectSize[2] = { (float)infoW, (float)infoH };
            SetShaderValue(state.roundClipShader, state.locClipRectSize, rectSize,       SHADER_UNIFORM_VEC2);
            SetShaderValue(state.roundClipShader, state.locClipRadius,   &rightRadiusPx, SHADER_UNIFORM_FLOAT);

            BeginShaderMode(state.roundClipShader);
                DrawTexturePro(state.movesInfoTarget.texture, infoSrc, infoDst, { 0, 0 }, 0.0f, WHITE);
            EndShaderMode();
        } else {
            DrawTexturePro(state.movesInfoTarget.texture, infoSrc, infoDst, { 0, 0 }, 0.0f, WHITE);
        }
    }

    // ---------------------------------------------------------------------
    // 7. ORANGE VERTICAL SPLITTER HANDLE
    // ---------------------------------------------------------------------
    {
        bool vActive = state.draggingMovesSplitX || hoverVSplit;
        Color vCol   = vActive ? GOLD : (state.movesCustomLayout ? Color{ 255, 170, 70, 175 } : Color{ 255, 200, 110, 65 });
        float vW     = vActive ? 5.0f : 3.0f;

        float vTop   = std::max(leftPanelRect.y + leftRadiusPx, rightPanelRect.y + rightRadiusPx);
        float vBot   = std::min(leftPanelRect.y + leftPanelRect.height - leftRadiusPx,
                                rightPanelRect.y + rightPanelRect.height - rightRadiusPx);
        float vLen   = std::max(24.0f, vBot - vTop);
        float vGripH = std::min(vLen, std::clamp(winH * 0.14f, 36.0f, 110.0f));

        if (state.movesCustomLayout || vActive) {
            DrawRectangleRounded({ splitX - vW * 0.5f, vTop, vW, vLen }, 1.0f, 4,
                                 vActive ? Color{ 255, 215, 0, 130 } : Color{ 215, 95, 10, 95 });
        }
        DrawRectangleRounded({ splitX - (vW + 1.0f) * 0.5f, vTop + (vLen - vGripH) * 0.5f, vW + 1.0f, vGripH }, 1.0f, 6, vCol);
    }

    // ---------------------------------------------------------------------
    // 8. COMPACT TOP-RIGHT QUICK BAR + F1 DEBUG GUIDES
    // ---------------------------------------------------------------------
    rlImGuiBegin();

    ImGui::SetNextWindowPos(ImVec2(winW - 6.0f, 6.0f), ImGuiCond_Always, ImVec2(1.0f, 0.0f));
    ImGui::Begin("MovesQuickBar", nullptr,
                 ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove);
        if (ImGui::SmallButton(state.isPinned ? "Pinned" : "Pin"))          ToggleWindowPin(state);
        ImGui::SameLine(); if (ImGui::SmallButton(state.isNdsCompact ? "Full" : "NDS")) ToggleNdsCompactSize(state);
        ImGui::SameLine(); if (ImGui::SmallButton(state.isBorderless ? "Bar" : "NoBar")) ToggleWindowBorderless(state);
        if (state.movesCustomLayout) {
            ImGui::SameLine();
            if (ImGui::SmallButton("Reset")) ResetMovesLayout(state);
        }
        ImGui::SameLine();
        if (ImGui::SmallButton("Menu")) state.currentScreen = SCREEN_MAIN_MENU;
    ImGui::End();

    if (state.showDebugBoxes) {
        ImDrawList* fg = ImGui::GetForegroundDrawList();
        auto drawGuide = [&](Rectangle r, ImU32 col, const char* tag, float rad = 0.0f) {
            fg->AddRect(ImVec2(r.x, r.y), ImVec2(r.x + r.width, r.y + r.height), col, rad, rad > 0.0f ? ImDrawFlags_RoundCornersAll : 0, 2.0f);
            fg->AddText(ImVec2(r.x + 4.0f, r.y + 2.0f), col, tag);
        };
        drawGuide(searchScreenRec, IM_COL32(80, 255, 220, 255),  "SEARCH BAR",          searchRadiusPx);
        drawGuide(leftPanelRect,   IM_COL32(255, 60, 60, 255),   "LEFT CARDS PANEL",    leftRadiusPx);
        drawGuide(rightPanelRect,  IM_COL32(255, 100, 180, 255), "RIGHT DISPLAY PANEL", rightRadiusPx);
    }

    rlImGuiEnd();
}

// =========================================================================
// PLACEHOLDER FOR SCREENS 3-5
// =========================================================================
static void RenderPlaceholderScreen(UIState& state, const char* screenName) {
    SetMouseCursor(MOUSE_CURSOR_DEFAULT);
    rlImGuiBegin();
    ImGui::SetNextWindowPos(ImVec2(40, 40));
    ImGui::Begin("ScreenTest", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        ImGui::Text("Opened: %s", screenName);
        ImGui::Spacing();
        if (ImGui::Button("<< Back to Main Menu", ImVec2(220, 45))) {
            state.currentScreen = SCREEN_MAIN_MENU;
        }
    ImGui::End();
    rlImGuiEnd();
}

// =========================================================================
// ROUTER & CLEANUP
// =========================================================================
void RenderUI(UIState& state, Brain& app) {
    if (IsKeyPressed(KEY_F1)) state.showDebugBoxes = !state.showDebugBoxes;
    if (IsKeyPressed(KEY_F2)) ToggleWindowPin(state);
    if (IsKeyPressed(KEY_F3)) ToggleNdsCompactSize(state);
    if (IsKeyPressed(KEY_F4)) ToggleWindowBorderless(state);
    if (IsKeyPressed(KEY_F5)) ResetCurrentScreenLayout(state);

    switch (state.currentScreen) {
        case SCREEN_MAIN_MENU:    RenderMainMenu(state); break;
        case SCREEN_POKEDEX:      RenderPokedexScreen(state, app); break;
        case SCREEN_MOVES:        RenderMovesScreen(state, app); break;
        case SCREEN_MOVESET_CALC: RenderPlaceholderScreen(state, "Best Moveset Calc (bg3.png)"); break;
        case SCREEN_PARTY_CALC:   RenderPlaceholderScreen(state, "Party Calc (bg4.png)"); break;
        case SCREEN_AUTOPILOT:    RenderPlaceholderScreen(state, "Autopilot (bg5.png)"); break;
    }
}

void CleanupUI(UIState& state) {
    UnloadTexture(state.bg0);
    UnloadTexture(state.bg0Pressed);
    UnloadTexture(state.bg1);
    if (state.bg1Resized.id  != 0) UnloadTexture(state.bg1Resized);
    if (state.bg2.id         != 0) UnloadTexture(state.bg2);
    if (state.bg2Resized.id  != 0) UnloadTexture(state.bg2Resized);
    if (state.moveCardTex.id != 0) UnloadTexture(state.moveCardTex);
    state.sprites.UnloadAll();

    if (state.hasCustomFont)      { UnloadFont(state.appFont);      state.hasCustomFont = false; }
    if (state.hasCustomFontSmall) { UnloadFont(state.appFontSmall); state.hasCustomFontSmall = false; }

    if (state.selectedHdSprite.id != 0) UnloadTexture(state.selectedHdSprite);
    for (auto& [key, tex] : state.typeIcons)     if (tex.id != 0) UnloadTexture(tex);
    for (auto& [key, tex] : state.categoryIcons) if (tex.id != 0) UnloadTexture(tex);
    for (auto& [key, tex] : state.itemIcons)     if (tex.id != 0) UnloadTexture(tex);
    for (auto& [key, tex] : state.arenaTextures) if (tex.id != 0) UnloadTexture(tex);
    state.typeIcons.clear();
    state.categoryIcons.clear();
    state.itemIcons.clear();
    state.arenaTextures.clear();

    if (state.pokedexGridTarget.id != 0) UnloadRenderTexture(state.pokedexGridTarget);
    if (state.infoPanelTarget.id   != 0) UnloadRenderTexture(state.infoPanelTarget);
    if (state.movesListTarget.id   != 0) UnloadRenderTexture(state.movesListTarget);
    if (state.movesInfoTarget.id   != 0) UnloadRenderTexture(state.movesInfoTarget);

    if (state.circleMaskShader.id  != 0) UnloadShader(state.circleMaskShader);
    if (state.roundClipShader.id   != 0) UnloadShader(state.roundClipShader);
    if (state.whiteToGoldShader.id != 0) UnloadShader(state.whiteToGoldShader);
}