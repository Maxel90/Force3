cmake_minimum_required(VERSION 3.16)
project(Force3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Détection de librsvg et cairo (Windows MSYS2 & Linux)
find_package(PkgConfig REQUIRED)
pkg_check_modules(RSVG REQUIRED IMPORTED_TARGET librsvg-2.0 cairo)

# Détection de Python 3 (pour exécuter le moteur de jeu Python)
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

set(APP_ICON_RESOURCE "")
if(WIN32)
    set(APP_ICON_RESOURCE "app.rc")
endif()

# Création de ton programme
add_executable(Force3
        ${APP_ICON_RESOURCE}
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

# Copie automatique de assets et ia à chaque build (Windows, Linux, macOS)
add_custom_target(copy_resources ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/assets ${CMAKE_CURRENT_BINARY_DIR}/assets
        COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/ia ${CMAKE_CURRENT_BINARY_DIR}/ia
)
add_dependencies(Force3 copy_resources)

# Sous Windows uniquement : copie de openal32.dll (pour sfml-audio) et de la DLL Python
if(WIN32)
    if(EXISTS "${sfml_SOURCE_DIR}/extlibs/bin/x64/openal32.dll")
        add_custom_command(TARGET Force3 POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${sfml_SOURCE_DIR}/extlibs/bin/x64/openal32.dll"
                $<TARGET_FILE_DIR:Force3>
        )
    endif()

    get_filename_component(MINGW_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
    add_custom_command(TARGET Force3 POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E env "PATH=${MINGW_BIN_DIR};$ENV{PATH}"
            ${CMAKE_COMMAND} -DEXE_PATH=$<TARGET_FILE:Force3>
            -DDEST_DIR=$<TARGET_FILE_DIR:Force3>
            -DMINGW_DIR=${MINGW_BIN_DIR}
            -P ${CMAKE_SOURCE_DIR}/copy_deps.cmake
    )

    # 3. Copie de la bibliothèque standard Python (version détectée automatiquement)
    get_filename_component(MINGW_ROOT "${MINGW_BIN_DIR}" DIRECTORY)
    set(PY_VER_DIR "python${Python3_VERSION_MAJOR}.${Python3_VERSION_MINOR}")
    add_custom_command(TARGET Force3 POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${MINGW_ROOT}/lib/${PY_VER_DIR}"
            "$<TARGET_FILE_DIR:Force3>/lib/${PY_VER_DIR}"
    )

    # Masquer la fenêtre console CMD au lancement sous Windows
    target_link_options(Force3 PRIVATE -mwindows)

endif()