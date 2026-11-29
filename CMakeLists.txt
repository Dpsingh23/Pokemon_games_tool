cmake_minimum_required(VERSION 3.16)
project(Pokemon_games_tool LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

# ⚠️ CHECK THESE TWO PATHS against the exact folder names inside your include/ folder!
set(RLIMGUI_DIR "${CMAKE_SOURCE_DIR}/include/rlImGui-main")
set(IMGUI_DIR   "${CMAKE_SOURCE_DIR}/include/rlImGui-main/imgui-master")

add_executable(Pokemon_games_tool
    main.cpp
    ui.cpp
    brain.cpp
    ${RLIMGUI_DIR}/rlImGui.cpp
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
)

target_include_directories(Pokemon_games_tool PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${RLIMGUI_DIR}
    ${IMGUI_DIR}
)

target_link_libraries(Pokemon_games_tool PRIVATE raylib)
