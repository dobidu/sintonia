cmake_minimum_required(VERSION 3.20)
project(sintonia VERSION 0.1.0 LANGUAGES CXX)

# ── Padrão C++ ──────────────────────────────────────────────────────────────
set(CMAKE_CXX_STANDARD          17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)   # desativa extensões GNU não-padrão

# ── Opções de build ──────────────────────────────────────────────────────────
option(SINTONIA_BUILD_TESTS    "Compilar testes Catch2"   ON)
option(SINTONIA_BUILD_EXAMPLES "Compilar exemplos"        ON)

# ── Flags de compilação ──────────────────────────────────────────────────────
add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wno-unused-parameter   # silencia parâmetros não usados em stubs
)

# Sanitizers apenas no modo Debug
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-fsanitize=address,undefined -g -O0)
    add_link_options   (-fsanitize=address,undefined)
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    add_compile_options(-O2 -DNDEBUG)
endif()

# ── Dependências externas (FetchContent) ─────────────────────────────────────
include(FetchContent)

# Catch2 v3 — framework de testes
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.5.2
)

# nlohmann/json — serialização JSON
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG        v3.11.3
)

FetchContent_MakeAvailable(Catch2 nlohmann_json)

# ── Biblioteca principal: sintonia_core ──────────────────────────────────────
add_library(sintonia_core
    src/sample.cpp
    src/audio_buffer.cpp
    src/track.cpp
    src/project.cpp
    src/effects/effect.cpp
    src/effects/gain_effect.cpp
    src/effects/reverb_effect.cpp
    src/effects/delay_effect.cpp
    src/effects/effect_chain.cpp
    src/effects/effect_decorator.cpp
    src/effects/effect_group.cpp
    src/patterns/transport.cpp
    src/patterns/effect_factory.cpp
    src/patterns/audio_config.cpp
    src/io/json_repository.cpp
)

target_include_directories(sintonia_core
    PUBLIC  include
    PRIVATE src
)

target_link_libraries(sintonia_core
    PUBLIC nlohmann_json::nlohmann_json
)

# ── Testes ───────────────────────────────────────────────────────────────────
if(SINTONIA_BUILD_TESTS)
    enable_testing()
    include(CTest)
    add_subdirectory(tests)
endif()

# ── Exemplos ─────────────────────────────────────────────────────────────────
if(SINTONIA_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
