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

    InitWindow(1280, 720, "Pokemon Companion Tool");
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