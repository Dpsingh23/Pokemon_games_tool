#include "ui.h"
#include "imgui.h"
#include "rlImGui.h"
#include <algorithm>
#include <cmath>
#include <string>

// =========================================================================
// 🎛️ MAIN MENU CONSTANTS (bg0.png Pixel Space)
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
// 🎛️ POKEDEX 4x4 GRID CONSTANTS (bg1.png — 2752 x 1536 Pixel Space)
// =========================================================================
static const bool SNAP_SPRITES_TO_NATIVE = true; // true = exact 80x80 crisp pixels!

// 📦 Outer Rounded Viewport (Everything outside this 1310x1310 rounded box disappears!)
static const float GRID_VIEW_X      = 48.0f;
static const float GRID_VIEW_Y      = 187.0f;
static const float GRID_VIEW_SIZE   = 1310.0f;
static const float GRID_VIEW_RADIUS = 210.0f;

// 🗂️ 4x4 Card Layout
static const float GRID_COL_X[4]    = { 91.0f, 402.0f, 712.0f, 1024.0f };
static const float GRID_START_Y     = 258.0f;
static const float GRID_ROW_STEP    = 298.0f; // 258 -> 556 -> 854 -> 1152

// 🟦 Outer Card Frame (Dark text-frame color)
static const float CARD_W           = 293.0f;
static const float CARD_H           = 283.0f;
static const float CARD_RADIUS      = 47.0f;

// 🩵 Inner Cyan Sprite Canvas (109, 276 inside 91, 258 -> exact +18, +18 border!)
static const float INNER_OFFSET_X   = 18.0f;  // 109 - 91
static const float INNER_OFFSET_Y   = 18.0f;  // 276 - 258
static const float INNER_W          = 257.0f;
static const float INNER_H          = 201.0f;
static const float INNER_RADIUS     = 28.0f;

// 🏷️ Bottom Text Area (Starts right below the cyan canvas at Y = 477!)
static const float TEXTBOX_OFFSET_X = 9.0f;   // 100 - 91
static const float TEXTBOX_OFFSET_Y = 219.0f; // 477 - 258
static const float TEXTBOX_W        = 274.0f;
static const float TEXTBOX_H        = 64.0f;

// 🎨 Card Colors (Replace R, G, B with your exact GIMP picker values anytime!)
static const Color CARD_FRAME_COLOR       = { 16, 48, 72, 255 };    // Outer card + bottom text frame
static const Color CARD_CANVAS_COLOR      = { 45, 195, 215, 255 };  // Inner 257x201 cyan sprite area
static const Color CARD_CANVAS_HOVER      = { 75, 220, 238, 255 };  // Brighter cyan when hovering
static const Color CARD_RIM_HOVER         = { 160, 250, 255, 255 }; // Hover outline glow
static const Color CARD_RIM_SELECTED      = { 255, 225, 70, 255 };  // Selected gold outline

static const float SCROLL_SPEED           = 150.0f;

// =========================================================================
// ✨ GPU SHADERS
// =========================================================================

// Shader 1: Main Menu Center Circle Cutout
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

// Shader 2: Smooth Rounded-Square Viewport Clipping (Radius 210!)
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

// =========================================================================
// 📐 GEOMETRY & LOADING HELPERS
// =========================================================================
static bool IsPointInRoundedRect(Vector2 p, float x, float y, float w, float h, float radius) {
    float cx = x + w * 0.5f;
    float cy = y + h * 0.5f;
    float hx = w * 0.5f;
    float hy = h * 0.5f;
    float r  = std::min(radius, std::min(hx, hy));

    float dx   = std::fabs(p.x - cx) - (hx - r);
    float dy   = std::fabs(p.y - cy) - (hy - r);
    float outX = std::max(dx, 0.0f);
    float outY = std::max(dy, 0.0f);

    float dist = std::sqrt(outX * outX + outY * outY) + std::min(std::max(dx, dy), 0.0f) - r;
    return dist <= 0.0f;
}

static bool IsPointInCircle(Vector2 p, float cx, float cy, float r) {
    float dx = p.x - cx;
    float dy = p.y - cy;
    return (dx * dx + dy * dy) <= (r * r);
}

static float CalcRoundness(float radiusPx, float boxW, float boxH) {
    float minSide = std::min(boxW, boxH);
    if (minSide <= 0.0f) return 0.0f;
    return std::min(1.0f, (2.0f * radiusPx) / minSide);
}

static Texture2D LoadBgTexture(const char* filename) {
    std::string path = std::string("/home/dp/Project/Pokemon_games_tool/assets/bg/") + filename;
    Texture2D tex = LoadTexture(path.c_str());
    if (tex.id != 0) {
        SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
    }
    return tex;
}

// =========================================================================
// 🚀 INITIALIZATION
// =========================================================================
void InitUI(UIState& state, const Brain& app) {
    state.bg0        = LoadBgTexture("bg0.png");
    state.bg0Pressed = LoadBgTexture("bg0.1.png");
    state.bg1        = LoadBgTexture("bg1.png");

    // Compile Main Menu circle cutout shader
    state.circleMaskShader = LoadShaderFromMemory(nullptr, CIRCLE_MASK_FS);
    state.locTexSize       = GetShaderLocation(state.circleMaskShader, "texSize");
    state.locCircleCenter  = GetShaderLocation(state.circleMaskShader, "circleCenter");
    state.locCircleRadius  = GetShaderLocation(state.circleMaskShader, "circleRadius");
    state.locCircleMode    = GetShaderLocation(state.circleMaskShader, "circleMode");

    // Compile Pokédex rounded-container clipping shader
    state.roundClipShader  = LoadShaderFromMemory(nullptr, ROUND_CLIP_FS);
    state.locClipRectSize  = GetShaderLocation(state.roundClipShader, "rectSize");
    state.locClipRadius    = GetShaderLocation(state.roundClipShader, "radius");

    // Sort all loaded Pokémon #001 -> #493
    state.pokedexList.clear();
    state.pokedexList.reserve(app.set.PokedexByid.size());
    for (const auto& [id, pokemon] : app.set.PokedexByid) {
        state.pokedexList.push_back(&pokemon);
    }
    std::sort(state.pokedexList.begin(), state.pokedexList.end(),
        [](const Pokemon* a, const Pokemon* b) {
            return a->id < b->id;
        }
    );

    if (!state.pokedexList.empty()) {
        state.selectedPokemon = state.pokedexList[0];
    }
}

// =========================================================================
// 🏠 SCREEN 0: MAIN MENU (bg0.png + bg0.1.png)
// =========================================================================
static void RenderMainMenu(UIState& state) {
    if (state.bg0.width == 0 || state.bg0.height == 0) {
        DrawText("ERROR: Could not load bg0.png", 40, 40, 24, RED);
        return;
    }

    if (IsKeyPressed(KEY_F1)) {
        state.showDebugBoxes = !state.showDebugBoxes;
    }

    float winW   = (float)GetScreenWidth();
    float winH   = (float)GetScreenHeight();
    float scaleX = winW / (float)state.bg0.width;
    float scaleY = winH / (float)state.bg0.height;

    Vector2 mouseScreen = GetMousePosition();
    Vector2 mouseImg    = { mouseScreen.x / scaleX, mouseScreen.y / scaleY };

    float centerR = CIRCLE_DIAMETER * 0.5f;
    float centerX = CIRCLE_TOP_LEFT_X + centerR;
    float centerY = CIRCLE_TOP_LEFT_Y + centerR;

    DrawTexturePro(
        state.bg0,
        { 0, 0, (float)state.bg0.width, (float)state.bg0.height },
        { 0, 0, winW, winH },
        { 0, 0 }, 0.0f, WHITE
    );

    float texSize[2]      = { (float)state.bg0Pressed.width, (float)state.bg0Pressed.height };
    float circleCenter[2] = { centerX, centerY };
    if (state.circleMaskShader.id != 0) {
        SetShaderValue(state.circleMaskShader, state.locTexSize,      texSize,      SHADER_UNIFORM_VEC2);
        SetShaderValue(state.circleMaskShader, state.locCircleCenter, circleCenter, SHADER_UNIFORM_VEC2);
        SetShaderValue(state.circleMaskShader, state.locCircleRadius, &centerR,     SHADER_UNIFORM_FLOAT);
    }

    bool isCenterHovered = IsPointInCircle(mouseImg, centerX, centerY, centerR);

    if (isCenterHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        state.isCenterHeld = true;
    }

    if (!isCenterHovered && !state.isCenterHeld) {
        for (const auto& btn : MAIN_MENU_BUTTONS) {
            bool isHovered = IsPointInRoundedRect(mouseImg, btn.hitX, btn.hitY, btn.hitW, btn.hitH, btn.hitRadius);

            if (isHovered) {
                if (state.bg0Pressed.id != 0) {
                    Rectangle src = { btn.drawX, btn.drawY, btn.drawW, btn.drawH };
                    Rectangle dst = { btn.drawX * scaleX, btn.drawY * scaleY, btn.drawW * scaleX, btn.drawH * scaleY };

                    if (state.circleMaskShader.id != 0) {
                        float mode = 0.0f;
                        SetShaderValue(state.circleMaskShader, state.locCircleMode, &mode, SHADER_UNIFORM_FLOAT);

                        BeginShaderMode(state.circleMaskShader);
                            DrawTexturePro(state.bg0Pressed, src, dst, { 0, 0 }, 0.0f, WHITE);
                        EndShaderMode();
                    } else {
                        DrawTexturePro(state.bg0Pressed, src, dst, { 0, 0 }, 0.0f, WHITE);
                    }
                }

                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    state.currentScreen = btn.targetScreen;
                }
                break;
            }
        }
    }

    if (state.isCenterHeld && isCenterHovered && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        if (state.bg0Pressed.id != 0) {
            float pad = 4.0f;
            Rectangle src = { centerX - centerR - pad, centerY - centerR - pad, (centerR + pad) * 2.0f, (centerR + pad) * 2.0f };
            Rectangle dst = { src.x * scaleX, src.y * scaleY, src.width * scaleX, src.height * scaleY };

            if (state.circleMaskShader.id != 0) {
                float mode = 1.0f;
                SetShaderValue(state.circleMaskShader, state.locCircleMode, &mode, SHADER_UNIFORM_FLOAT);

                BeginShaderMode(state.circleMaskShader);
                    DrawTexturePro(state.bg0Pressed, src, dst, { 0, 0 }, 0.0f, WHITE);
                EndShaderMode();
            } else {
                DrawTexturePro(state.bg0Pressed, src, dst, { 0, 0 }, 0.0f, WHITE);
            }
        }
    }

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        if (state.isCenterHeld && isCenterHovered) {
            state.currentScreen = SCREEN_AUTOPILOT;
        }
        state.isCenterHeld = false;
    }

    if (state.showDebugBoxes) {
        rlImGuiBegin();
        ImDrawList* fg = ImGui::GetForegroundDrawList();
        float avgScale = (scaleX + scaleY) * 0.5f;

        for (const auto& btn : MAIN_MENU_BUTTONS) {
            fg->AddRect(
                ImVec2(btn.drawX * scaleX, btn.drawY * scaleY),
                ImVec2((btn.drawX + btn.drawW) * scaleX, (btn.drawY + btn.drawH) * scaleY),
                IM_COL32(0, 210, 255, 160), 0.0f, 0, 1.5f
            );
            ImVec2 pMin(btn.hitX * scaleX, btn.hitY * scaleY);
            ImVec2 pMax((btn.hitX + btn.hitW) * scaleX, (btn.hitY + btn.hitH) * scaleY);
            fg->AddRect(pMin, pMax, IM_COL32(0, 255, 110, 255), btn.hitRadius * avgScale, ImDrawFlags_RoundCornersAll, 2.5f);
            fg->AddText(ImVec2(pMin.x + 12.0f, pMin.y + 10.0f), IM_COL32(255, 255, 0, 255), btn.label);
        }

        fg->AddCircle(ImVec2(centerX * scaleX, centerY * scaleY), centerR * avgScale, IM_COL32(255, 220, 0, 255), 64, 3.0f);
        fg->AddText(ImVec2((centerX - 55.0f) * scaleX, (centerY - 12.0f) * scaleY), IM_COL32(255, 220, 0, 255), "Autopilot");
        rlImGuiEnd();
    }
}

// =========================================================================
// 📱 SCREEN 1: POKEDEX — 4x4 SCROLLABLE GRID IN ROUNDED 1310x1310 VIEWPORT
// =========================================================================
static void RenderPokedexScreen(UIState& state, Brain& app) {
    (void)app;

    if (state.bg1.width == 0 || state.bg1.height == 0) {
        DrawText("ERROR: Could not load bg1.png", 40, 40, 24, RED);
        return;
    }

    if (IsKeyPressed(KEY_F1)) {
        state.showDebugBoxes = !state.showDebugBoxes;
    }

    float winW     = (float)GetScreenWidth();
    float winH     = (float)GetScreenHeight();
    float scaleX   = winW / (float)state.bg1.width;
    float scaleY   = winH / (float)state.bg1.height;
    float avgScale = (scaleX + scaleY) * 0.5f;

    Vector2 mouseScreen = GetMousePosition();
    Vector2 mouseImg    = { mouseScreen.x / scaleX, mouseScreen.y / scaleY };

    // Exact screen pixel bounds of the 1310 x 1310 rounded container
    float viewScreenX = std::round(GRID_VIEW_X * scaleX);
    float viewScreenY = std::round(GRID_VIEW_Y * scaleY);
    int   targetW     = std::max(1, (int)std::round(GRID_VIEW_SIZE * scaleX));
    int   targetH     = std::max(1, (int)std::round(GRID_VIEW_SIZE * scaleY));

    // Create (or resize) the off-screen canvas once
    if (state.pokedexGridTarget.id == 0 ||
        state.pokedexGridTarget.texture.width  != targetW ||
        state.pokedexGridTarget.texture.height != targetH) {
        if (state.pokedexGridTarget.id != 0) {
            UnloadRenderTexture(state.pokedexGridTarget);
        }
        state.pokedexGridTarget = LoadRenderTexture(targetW, targetH);
        // POINT keeps 80x80 sprites & text razor-sharp at 1:1 screen pixels!
        SetTextureFilter(state.pokedexGridTarget.texture, TEXTURE_FILTER_POINT);
    }

    // 1️⃣ SMOOTH SCROLLING (Only when mouse is inside the rounded 1310x1310 container!)
    float clipTopY    = GRID_VIEW_Y;
    float clipBottomY = GRID_VIEW_Y + GRID_VIEW_SIZE;

    int totalRows        = ((int)state.pokedexList.size() + 3) / 4;
    float lastCardBottom = GRID_START_Y + std::max(0, totalRows - 1) * GRID_ROW_STEP + CARD_H;
    float maxScrollY     = std::max(0.0f, lastCardBottom - (clipBottomY - 60.0f));

    bool mouseInViewport = IsPointInRoundedRect(
        mouseImg, GRID_VIEW_X, GRID_VIEW_Y, GRID_VIEW_SIZE, GRID_VIEW_SIZE, GRID_VIEW_RADIUS
    );

    if (mouseInViewport) {
        float wheel = GetMouseWheelMove();
        if (wheel != 0.0f) {
            state.pokedexScrollTargetY -= wheel * SCROLL_SPEED;
        }
    }

    state.pokedexScrollTargetY = std::clamp(state.pokedexScrollTargetY, 0.0f, maxScrollY);
    float lerpFactor = std::min(1.0f, GetFrameTime() * 14.0f);
    state.pokedexScrollY += (state.pokedexScrollTargetY - state.pokedexScrollY) * lerpFactor;

    // 2️⃣ DRAW ALL VISIBLE CARDS INTO THE OFF-SCREEN CANVAS (Transparent background!)
    float cardRoundness  = CalcRoundness(CARD_RADIUS, CARD_W, CARD_H);
    float innerRoundness = CalcRoundness(INNER_RADIUS, INNER_W, INNER_H);

    BeginTextureMode(state.pokedexGridTarget);
        ClearBackground(BLANK);

        for (size_t idx = 0; idx < state.pokedexList.size(); ++idx) {
            int row = (int)(idx / 4);
            int col = (int)(idx % 4);

            float cardX = GRID_COL_X[col];
            float cardY = GRID_START_Y + row * GRID_ROW_STEP - state.pokedexScrollY;

            // Skip cards completely outside the 1310x1310 box
            if (cardY + CARD_H < clipTopY || cardY > clipBottomY) {
                continue;
            }

            const Pokemon* p = state.pokedexList[idx];

            bool isHovered = mouseInViewport &&
                             IsPointInRoundedRect(mouseImg, cardX, cardY, CARD_W, CARD_H, CARD_RADIUS);
            bool isSelected = (state.selectedPokemon == p);

            if (isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                state.selectedPokemon = p;
                isSelected = true;
            }

            // Convert bg1 coords -> local coords inside our 1310x1310 canvas
            float localCardX = (cardX - GRID_VIEW_X) * scaleX;
            float localCardY = (cardY - GRID_VIEW_Y) * scaleY;

            Rectangle cardRec = {
                localCardX,
                localCardY,
                CARD_W * scaleX,
                CARD_H * scaleY
            };

            // ✨ Hover / Selected outer rim
            if (isSelected || isHovered) {
                Rectangle rimRec = { cardRec.x - 2.5f, cardRec.y - 2.5f, cardRec.width + 5.0f, cardRec.height + 5.0f };
                DrawRectangleRounded(rimRec, cardRoundness, 14, isSelected ? CARD_RIM_SELECTED : CARD_RIM_HOVER);
            }

            // 🟦 LAYER A: Outer Card Frame (Same color as bottom text area!)
            DrawRectangleRounded(cardRec, cardRoundness, 14, CARD_FRAME_COLOR);

            // 🩵 LAYER B: Inner Cyan Sprite Window (257 x 201, pos +18/+18, radius 28)
            Rectangle innerRec = {
                localCardX + INNER_OFFSET_X * scaleX,
                localCardY + INNER_OFFSET_Y * scaleY,
                INNER_W * scaleX,
                INNER_H * scaleY
            };
            DrawRectangleRounded(innerRec, innerRoundness, 12, isHovered ? CARD_CANVAS_HOVER : CARD_CANVAS_COLOR);

            // 🐾 LAYER C: Crisp 80x80 Pokémon Sprite centered inside the cyan window!
            Texture2D sprite = state.sprites.Get(p->id);
            if (sprite.id != 0) {
                float drawSize = std::min(innerRec.width, innerRec.height);
                if (SNAP_SPRITES_TO_NATIVE) {
                    int mult = std::max(1, (int)(drawSize / (float)sprite.width));
                    drawSize = (float)sprite.width * (float)mult;
                }

                Rectangle src = { 0, 0, (float)sprite.width, (float)sprite.height };
                Rectangle dst = {
                    std::round(innerRec.x + (innerRec.width  - drawSize) * 0.5f),
                    std::round(innerRec.y + (innerRec.height - drawSize) * 0.5f),
                    drawSize,
                    drawSize
                };
                DrawTexturePro(sprite, src, dst, { 0, 0 }, 0.0f, WHITE);
            }

            // 🏷️ LAYER D: "001 | Bulbasaur" directly in the dark bottom frame strip!
            Rectangle textRec = {
                localCardX + TEXTBOX_OFFSET_X * scaleX,
                localCardY + TEXTBOX_OFFSET_Y * scaleY,
                TEXTBOX_W * scaleX,
                TEXTBOX_H * scaleY
            };

            const char* label = TextFormat("%03d | %s", p->id, p->name.c_str());

            int fontSize = std::max(10, (int)std::round(32.0f * scaleY));
            int textW    = MeasureText(label, fontSize);
            while (textW > (int)(textRec.width - 10.0f) && fontSize > 9) {
                fontSize--;
                textW = MeasureText(label, fontSize);
            }

            int textX = (int)std::round(textRec.x + (textRec.width  - (float)textW) * 0.5f);
            int textY = (int)std::round(textRec.y + (textRec.height - (float)fontSize) * 0.5f);
            DrawText(label, textX, textY, fontSize, WHITE);
        }
    EndTextureMode();

    // 3️⃣ DRAW MAIN SCREEN: bg1.png + Rounded-Clipped 4x4 Grid Canvas!
    DrawTexturePro(
        state.bg1,
        { 0, 0, (float)state.bg1.width, (float)state.bg1.height },
        { 0, 0, winW, winH },
        { 0, 0 }, 0.0f, WHITE
    );

    Rectangle gridSrc = { 0, 0, (float)targetW, -(float)targetH }; // Negative height flips OpenGL FBO right-side-up!
    Rectangle gridDst = { viewScreenX, viewScreenY, (float)targetW, (float)targetH };

    if (state.roundClipShader.id != 0) {
        float rectSize[2] = { (float)targetW, (float)targetH };
        float scaledR     = GRID_VIEW_RADIUS * avgScale;

        SetShaderValue(state.roundClipShader, state.locClipRectSize, rectSize, SHADER_UNIFORM_VEC2);
        SetShaderValue(state.roundClipShader, state.locClipRadius,   &scaledR, SHADER_UNIFORM_FLOAT);

        BeginShaderMode(state.roundClipShader);
            DrawTexturePro(state.pokedexGridTarget.texture, gridSrc, gridDst, { 0, 0 }, 0.0f, WHITE);
        EndShaderMode();
    } else {
        DrawTexturePro(state.pokedexGridTarget.texture, gridSrc, gridDst, { 0, 0 }, 0.0f, WHITE);
    }

    // 4️⃣ TEMPORARY TEST BAR + OPTIONAL F1 DEBUG GUIDES
    rlImGuiBegin();

    ImGui::SetNextWindowPos(ImVec2(winW - 250.0f, 12.0f));
    ImGui::Begin("PokedexQuickBar", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoTitleBar);
        if (ImGui::Button("<< Main Menu", ImVec2(120, 28))) {
            state.currentScreen = SCREEN_MAIN_MENU;
        }
        if (state.selectedPokemon != nullptr) {
            ImGui::Text("Selected: #%03d | %s", state.selectedPokemon->id, state.selectedPokemon->name.c_str());
        }
    ImGui::End();

    if (state.showDebugBoxes) {
        ImDrawList* fg = ImGui::GetForegroundDrawList();

        // 🔴 Red rounded container (48, 187 | 1310x1310 | radius 210)
        fg->AddRect(
            ImVec2(viewScreenX, viewScreenY),
            ImVec2(viewScreenX + (float)targetW, viewScreenY + (float)targetH),
            IM_COL32(255, 60, 60, 255),
            GRID_VIEW_RADIUS * avgScale,
            ImDrawFlags_RoundCornersAll,
            3.0f
        );

        // 🟢 Inner 257x201 cyan boxes + 🟡 text strips on visible cards
        for (size_t idx = 0; idx < state.pokedexList.size(); ++idx) {
            int row = (int)(idx / 4);
            int col = (int)(idx % 4);
            float cardX = GRID_COL_X[col];
            float cardY = GRID_START_Y + row * GRID_ROW_STEP - state.pokedexScrollY;
            if (cardY + CARD_H < clipTopY || cardY > clipBottomY) continue;

            fg->AddRect(
                ImVec2((cardX + INNER_OFFSET_X) * scaleX, (cardY + INNER_OFFSET_Y) * scaleY),
                ImVec2((cardX + INNER_OFFSET_X + INNER_W) * scaleX, (cardY + INNER_OFFSET_Y + INNER_H) * scaleY),
                IM_COL32(0, 255, 110, 220),
                INNER_RADIUS * avgScale,
                ImDrawFlags_RoundCornersAll,
                1.5f
            );
            fg->AddRect(
                ImVec2((cardX + TEXTBOX_OFFSET_X) * scaleX, (cardY + TEXTBOX_OFFSET_Y) * scaleY),
                ImVec2((cardX + TEXTBOX_OFFSET_X + TEXTBOX_W) * scaleX, (cardY + TEXTBOX_OFFSET_Y + TEXTBOX_H) * scaleY),
                IM_COL32(255, 220, 0, 220),
                0.0f, 0, 1.5f
            );
        }
    }

    rlImGuiEnd();
}

// =========================================================================
// 🚧 PLACEHOLDER FOR SCREENS 2-5
// =========================================================================
static void RenderPlaceholderScreen(UIState& state, const char* screenName) {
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
// 🚦 ROUTER & CLEANUP
// =========================================================================
void RenderUI(UIState& state, Brain& app) {
    switch (state.currentScreen) {
        case SCREEN_MAIN_MENU:    RenderMainMenu(state); break;
        case SCREEN_POKEDEX:      RenderPokedexScreen(state, app); break;
        case SCREEN_MOVES:        RenderPlaceholderScreen(state, "Moves & Etc (bg2.png)"); break;
        case SCREEN_MOVESET_CALC: RenderPlaceholderScreen(state, "Best Moveset Calc (bg3.png)"); break;
        case SCREEN_PARTY_CALC:   RenderPlaceholderScreen(state, "Party Calc (bg4.png)"); break;
        case SCREEN_AUTOPILOT:    RenderPlaceholderScreen(state, "Autopilot (bg5.png)"); break;
    }
}

void CleanupUI(UIState& state) {
    UnloadTexture(state.bg0);
    UnloadTexture(state.bg0Pressed);
    UnloadTexture(state.bg1);
    state.sprites.UnloadAll();
    if (state.pokedexGridTarget.id != 0) {
        UnloadRenderTexture(state.pokedexGridTarget);
    }
    if (state.circleMaskShader.id != 0) {
        UnloadShader(state.circleMaskShader);
    }
    if (state.roundClipShader.id != 0) {
        UnloadShader(state.roundClipShader);
    }
}