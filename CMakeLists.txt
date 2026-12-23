cmake_minimum_required(VERSION 3.21)
project(moteur LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

if(MINGW)
  add_compile_options(-Wa,-mbig-obj)
endif()

# ============================================================
#  Dépendances
# ============================================================

# --- SDL3 ---
FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG        release-3.4.4
)
set(SDL_SHARED ON  CACHE BOOL "")
set(SDL_STATIC OFF CACHE BOOL "")
set(SDL_TEST_LIBRARY OFF CACHE BOOL "")
set(SDL_PIPEWIRE OFF CACHE BOOL "")
FetchContent_MakeAvailable(SDL3)

# --- SDL3_ttf ---
FetchContent_Declare(
    SDL3_ttf
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf.git
    GIT_TAG        release-3.2.2
)
set(SDLTTF_VENDORED ON CACHE BOOL "")
FetchContent_MakeAvailable(SDL3_ttf)

# --- SDL3_MIXER ---
FetchContent_Declare(
    SDL3_mixer
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_mixer.git
    GIT_TAG        release-3.2.4
)
set(SDL_SHARED ON  CACHE BOOL "")
set(SDL_STATIC OFF CACHE BOOL "")
set(SDLIMAGE_VENDORED OFF CACHE BOOL "")
FetchContent_MakeAvailable(SDL3_mixer)

# --- SDL3_image ---
FetchContent_Declare(
    SDL3_image
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
    GIT_TAG        release-3.4.2
)
set(SDLIMAGE_AVIF OFF CACHE BOOL "")
set(SDLIMAGE_WEBP OFF CACHE BOOL "")
set(SDLIMAGE_JXL  OFF CACHE BOOL "")
set(SDLIMAGE_TIF  OFF CACHE BOOL "")
set(SDLIMAGE_XCF  OFF CACHE BOOL "")
set(SDLIMAGE_XPM  OFF CACHE BOOL "")
set(SDLIMAGE_XCUR OFF CACHE BOOL "")
set(SDLIMAGE_SVG  OFF CACHE BOOL "")
set(SDLIMAGE_PNM  OFF CACHE BOOL "")
set(SDLIMAGE_QOI  OFF CACHE BOOL "")
set(SDLIMAGE_LBM  OFF CACHE BOOL "")
set(SDLIMAGE_PCX  OFF CACHE BOOL "")
set(SDLIMAGE_TGA  OFF CACHE BOOL "")

# Formats conservés
set(SDLIMAGE_PNG  ON  CACHE BOOL "")
set(SDLIMAGE_JPG  ON  CACHE BOOL "")
set(SDLIMAGE_BMP  ON  CACHE BOOL "")
set(SDLIMAGE_VENDORED OFF CACHE BOOL "")
FetchContent_MakeAvailable(SDL3_image)

# --- nlohmann/json (header-only) ---
FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG        v3.11.3
)
set(JSON_BuildTests OFF CACHE BOOL "")
FetchContent_MakeAvailable(json)

#Executable
add_executable(shooter
    main.cpp
    src/Game.cpp
    src/Start_menu.cpp
    src/Level.cpp   
)

target_include_directories(shooter PRIVATE ${CMAKE_SOURCE_DIR}/includes)

target_link_libraries(shooter PRIVATE
    SDL3::SDL3
    SDL3_ttf::SDL3_ttf
    SDL3_mixer::SDL3_mixer
    SDL3_image::SDL3_image
    nlohmann_json::nlohmann_json
)

# ============================================================
#  Executable
# ============================================================
add_custom_command(TARGET shooter POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:shooter>/assets
    COMMENT "Copie des Assets à côté de l'exécutable"
)

# Sous Windows : copier les DLL à côté de l'exécutable
if(WIN32)
    add_custom_command(TARGET shooter POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:shooter>
            $<TARGET_FILE_DIR:shooter>
        COMMAND_EXPAND_LISTS
        COMMENT "Copie des DLL SDL/SDL_ttf/SDL_image"
    )
endif()
