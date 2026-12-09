#include <raylib.h>
#include "rlImGui.h"
#include "brain.h"
#include "ui.h"

int main() {
    // 1. Boot the Brain & load all 5 CSV files!
    Brain app;
    if (!app.init()) {
        return 1;
    }

    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_TOPMOST | FLAG_MSAA_4X_HINT);
    InitWindow(1376, 768, "Pokemon Games Tool");
    SetWindowMinSize(380, 300);
    SetExitKey(KEY_ESCAPE);
    SetTargetFPS(60);
    rlImGuiSetup(true);

    UIState ui;
    InitUI(ui , app);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);

        RenderUI(ui , app);

        EndDrawing();
    }

    CleanupUI(ui);
    rlImGuiShutdown();
    CloseWindow();
    return 0;
}