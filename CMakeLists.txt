cmake_minimum_required(VERSION 3.16)
project(Force3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Détection de librsvg et cairo (Windows MSYS2 & Linux)
find_package(PkgConfig REQUIRED)
pkg_check_modules(RSVG REQUIRED IMPORTED_TARGET librsvg-2.0 cairo)

# Détection de Python 3 (pour exécuter le moteur de jeu Python)
set(Python3_ROOT_DIR "C:/msys64/mingw64")
find_package(Python3 COMPONENTS Interpreter Development REQUIRED)

# Téléchargement automatique de SFML 2.6.1
include(FetchContent)
FetchContent_Declare(
        SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.6.1
)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_AUDIO ON)
set(SFML_BUILD_NETWORK OFF)

FetchContent_Declare(
        pybind11
        GIT_REPOSITORY https://github.com/pybind/pybind11.git
        GIT_TAG v2.13.6
)
set(PYBIND11_FINDPYTHON ON)

FetchContent_MakeAvailable(SFML pybind11)

# Création de ton programme
add_executable(Force3
        src/main.cpp
        src/button.cpp
        src/button.h
        src/boardUI.cpp
        src/boardUI.h
        src/text.cpp
        src/text.h
        src/menuUI.cpp
        src/menuUI.h
        src/selectModeUI.cpp
        src/selectModeUI.h
        src/screen.h
        src/pvpOptionsUI.cpp
        src/pvpOptionsUI.h
        src/pvAIOptionsUI.cpp
        src/pvAIOptionsUI.h
        src/AIvAIOptionsUI.cpp
        src/AIvAIOptionsUI.h
        src/svg.cpp
        src/svg.h
        src/theme.h
        src/pythonEngine.cpp
        src/pythonEngine.h
)

target_link_libraries(Force3 PRIVATE
        sfml-graphics
        sfml-window
        sfml-system
        sfml-audio
        PkgConfig::RSVG
        pybind11::embed
)

# Copie automatique de assets et ia à côté du jeu compilé
add_custom_command(TARGET Force3 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:Force3>/assets
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/ia $<TARGET_FILE_DIR:Force3>/ia
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "C:/msys64/mingw64/bin/libpython${Python3_VERSION_MAJOR}.${Python3_VERSION_MINOR}.dll" $<TARGET_FILE_DIR:Force3>
)