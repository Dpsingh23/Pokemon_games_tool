#include <iostream>
#include <raylib.h>
#include "rlImGui.h"
#include "brain.h"
#include "ui.h"

// Auto-locate the project root so relative paths ("data/", "assets/", "fonts/")
// work on EVERY PC — whether run from the project folder, from build/, or double-clicked!
static void EnsureProjectWorkingDirectory() {
    if (DirectoryExists("assets") && DirectoryExists("data")) {
        return;
    }
    if (DirectoryExists("../assets") && DirectoryExists("../data")) {
        ChangeDirectory("..");
        return;
    }

    const char* appDir = GetApplicationDirectory();
    if (appDir && appDir[0] != '\0') {
        ChangeDirectory(appDir);
        if (!DirectoryExists("assets") && DirectoryExists("../assets")) {
            ChangeDirectory("..");
        }
    }
}

int main() {
    EnsureProjectWorkingDirectory();

    Brain app;
    if (!app.init()) {
        std::cerr << "ERROR: Failed to initialize Brain / load CSV files from data/!" << std::endl;
        return 1;
    }

    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_TOPMOST | FLAG_MSAA_4X_HINT);
    InitWindow(1376, 768, "Pokemon Games Tool");
    SetWindowMinSize(380, 300);
    SetTargetFPS(60);
    SetExitKey(KEY_NULL); // Keeps ESC from closing the app when unfocusing a search bar

    rlImGuiSetup(true);

    UIState ui;
    InitUI(ui, app);

    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(BLACK);
            RenderUI(ui, app);
        EndDrawing();
    }

    CleanupUI(ui);
    rlImGuiShutdown();
    CloseWindow();

    return 0;
}