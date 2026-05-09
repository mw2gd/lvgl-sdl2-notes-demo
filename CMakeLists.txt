#======== Set Project Information ========
cmake_minimum_required(VERSION 3.16)
project(notes LANGUAGES C CXX)
include(FetchContent)

# Set C++ standard (C++17)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#======== Dependencies ========
set(NOTES_SDL_VERSION "3.2.0" CACHE STRING "SDL3 version to fetch")
set(NOTES_LVGL_VERSION "9.3.0" CACHE STRING "LVGL version to fetch")

set(SDL_SHARED OFF CACHE BOOL "Build SDL shared library" FORCE)
set(SDL_STATIC ON CACHE BOOL "Build SDL static library" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "Build SDL test library" FORCE)
set(SDL_TESTS OFF CACHE BOOL "Build SDL tests" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "Build SDL examples" FORCE)
set(SDL_DISABLE_INSTALL ON CACHE BOOL "Disable SDL install targets" FORCE)

set(LV_CONF_PATH "${CMAKE_CURRENT_SOURCE_DIR}/lv_conf.h" CACHE STRING "LVGL configuration header" FORCE)
set(LV_BUILD_CONF_PATH "${CMAKE_CURRENT_SOURCE_DIR}/lv_conf.h" CACHE STRING "LVGL build configuration header" FORCE)
set(LV_CONF_BUILD_DISABLE_EXAMPLES ON CACHE BOOL "Disable LVGL examples" FORCE)
set(LV_CONF_BUILD_DISABLE_DEMOS ON CACHE BOOL "Disable LVGL demos" FORCE)
set(LV_CONF_BUILD_DISABLE_THORVG_INTERNAL ON CACHE BOOL "Disable LVGL ThorVG library" FORCE)
set(CONFIG_LV_BUILD_EXAMPLES OFF CACHE BOOL "Disable LVGL examples" FORCE)
set(CONFIG_LV_BUILD_DEMOS OFF CACHE BOOL "Disable LVGL demos" FORCE)
set(CONFIG_LV_USE_THORVG_INTERNAL OFF CACHE BOOL "Disable LVGL internal ThorVG library" FORCE)

FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-${NOTES_SDL_VERSION}
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    lvgl
    GIT_REPOSITORY https://github.com/lvgl/lvgl.git
    GIT_TAG v${NOTES_LVGL_VERSION}
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(SDL3 lvgl)

#======== CREATE EXECUTABLE FROM SOURCE FILES ========
add_executable(notes
    ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/app.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/event.cpp
)

#======== INCLUDE HEADERS ========
target_include_directories(notes PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

#======== Link Libraries ========
target_link_libraries(notes PRIVATE
    SDL3::SDL3-static
    lvgl::lvgl
)
