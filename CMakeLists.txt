cmake_minimum_required(VERSION 3.22.1)
project(VeerGuardianOfIndia VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(VEER_BUILD_TESTS "Build standalone C++17 unit & integration tests" ON)
option(VEER_ENABLE_SDL_APP "Build SDL2 Android/Desktop game executable" ON)

add_library(veer_game_core STATIC
    src/core/JsonValue.cpp
    src/core/DisplayLayout.cpp
    src/core/Localization.cpp
    src/core/SaveSystem.cpp
    src/world/CustomMapLoader.cpp
    src/gameplay/GameWorld.cpp
)
target_include_directories(veer_game_core PUBLIC src)
target_compile_features(veer_game_core PUBLIC cxx_std_17)

if(VEER_BUILD_TESTS)
    enable_testing()
    foreach(t test_display_layout test_localization test_all_25_levels test_gameplay_simulation)
        add_executable(${t} tests/${t}.cpp)
        target_link_libraries(${t} PRIVATE veer_game_core)
        add_test(NAME ${t} COMMAND ${t} WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
    endforeach()
endif()

if(VEER_ENABLE_SDL_APP)
    set(SDL_SHARED ON CACHE BOOL "" FORCE)
    set(SDL_STATIC OFF CACHE BOOL "" FORCE)
    set(SDL_TEST OFF CACHE BOOL "" FORCE)

    set(SDL2IMAGE_VENDORED ON CACHE BOOL "" FORCE)
    set(SDL2IMAGE_PNG ON CACHE BOOL "" FORCE)
    set(SDL2IMAGE_JPG OFF CACHE BOOL "" FORCE)
    set(SDL2IMAGE_SAMPLES OFF CACHE BOOL "" FORCE)

    set(SDL2MIXER_VENDORED ON CACHE BOOL "" FORCE)
    set(SDL2MIXER_OGG ON CACHE BOOL "" FORCE)
    set(SDL2MIXER_VORBIS "STB" CACHE STRING "" FORCE)
    set(SDL2MIXER_FLAC OFF CACHE BOOL "" FORCE)
    set(SDL2MIXER_MOD OFF CACHE BOOL "" FORCE)
    set(SDL2MIXER_MP3 OFF CACHE BOOL "" FORCE)
    set(SDL2MIXER_OPUS OFF CACHE BOOL "" FORCE)
    set(SDL2MIXER_SAMPLES OFF CACHE BOOL "" FORCE)

    set(SDL2TTF_VENDORED ON CACHE BOOL "" FORCE)
    set(SDL2TTF_HARFBUZZ ON CACHE BOOL "" FORCE)
    set(SDL2TTF_FREETYPE ON CACHE BOOL "" FORCE)
    set(SDL2TTF_SAMPLES OFF CACHE BOOL "" FORCE)

    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/SDL2/CMakeLists.txt")
        add_subdirectory(third_party/SDL2 EXCLUDE_FROM_ALL)
        add_subdirectory(third_party/SDL2_image EXCLUDE_FROM_ALL)
        add_subdirectory(third_party/SDL2_mixer EXCLUDE_FROM_ALL)
        add_subdirectory(third_party/SDL2_ttf EXCLUDE_FROM_ALL)
    else()
        message(FATAL_ERROR "Missing third_party/SDL2 sources. See DEPENDENCIES.md or run GitHub Actions CI.")
    endif()

    if(ANDROID)
        set(VEER_APP_TARGET main)
        add_library(main SHARED src/main.cpp)
        target_link_libraries(main PRIVATE
            veer_game_core
            SDL2::SDL2
            SDL2_image::SDL2_image
            SDL2_mixer::SDL2_mixer
            SDL2_ttf::SDL2_ttf
            android
            log
            GLESv2
        )
    else()
        set(VEER_APP_TARGET veer_guardian_of_india)
        add_executable(veer_guardian_of_india src/main.cpp)
        target_link_libraries(veer_guardian_of_india PRIVATE
            veer_game_core
            SDL2::SDL2main
            SDL2::SDL2
            SDL2_image::SDL2_image
            SDL2_mixer::SDL2_mixer
            SDL2_ttf::SDL2_ttf
        )
    endif()
endif()
