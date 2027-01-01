<p align="center">
  <img src="assets/icon.png" alt="Force 3 Logo" width="120" />
</p>

<h1 align="center">Force 3</h1>

<p align="center">
  An open-source two-player abstract strategy game combining pawn placement and a sliding board, developed by students at <strong>UTBM (Université de Technologie de Belfort-Montbéliard)</strong> for the IA41 course (with the help of AI for the UI).
</p>

---

## Overview

**Force 3** pairs a **C++ graphical interface** (built with SFML and librsvg) with a **Python game engine and Artificial Intelligence** (MinMax algorithm with Alpha-Beta pruning), connected through `pybind11`.

## Game Rules

### Objective
Be the first player to align **3 of your pawns** horizontally, vertically, or diagonally on the 3x3 board.

### Setup
* The board consists of **8 movable tiles** and **1 empty space** (initially located at the center).
* Each player starts with a reserve of **3 pawns** (White and Black).

### Turn Actions
On each turn, the active player performs **one single action** from the following:

1. **Place a pawn:** Place one pawn from your reserve onto any unoccupied tile on the board.
2. **Move a pawn:** Move one of your already placed pawns to any unoccupied tile.
3. **Slide a tile (single slide):** Slide one adjacent tile (empty or carrying a pawn) into the empty space.
4. **Double slide:** Slide two aligned tiles together into the empty space in a single move.

**Anti-repetition rule:** You cannot immediately undo the sliding move your opponent just made on the previous turn.

### Game Modes
* **Player vs Player** (local)
* **Player vs AI** (3 difficulty levels: Easy, Medium, Hard)
* **AI vs AI** (watch two AI agents compete)

## Direct Download (Releases)

Pre-built standalone releases are available in the **[Releases](https://github.com/Maxel90/Force3/releases)** section:
* **Windows:** Download and run `Force3-Setup-Windows-x64.exe` (or extract `Force3-Windows-x64.zip` and run `Force3.exe`).
* **macOS:** Open `Force3-macOS.dmg` and drag **Force 3** into your **Applications** folder (or extract `Force3-macOS.zip`).
* **Linux:** Extract `Force3-Linux-x64.tar.gz` and run `./play.sh`.

## Build and Run from Source

### Common Prerequisites
* Git
* CMake (version 3.16 or higher) and Ninja
* A C++17 compiler (GCC or Clang)
* Python 3 (with development headers)
* librsvg 2.0 and Cairo

SFML 2.6.1 and pybind11 are automatically downloaded and built by CMake.

### Linux (Ubuntu / Debian)

1. Install system dependencies:
```bash
sudo apt update
sudo apt install -y build-essential cmake ninja-build pkg-config \
  python3-dev librsvg2-dev libcairo2-dev \
  libx11-dev libxrandr-dev libxcursor-dev libxi-dev libgl1-mesa-dev \
  libopenal-dev libflac-dev libvorbis-dev libudev-dev libfreetype-dev
```

2. Clone the repository and build in Release mode:
```bash
git clone https://github.com/Maxel90/Force3.git
cd Force3
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

3. Run the game:
```bash
cd build
./Force3
```

### Windows (MSYS2 / UCRT64)

1. Open the MSYS2 UCRT64 terminal and install the required packages:
```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake \
    mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-pkgconf \
    mingw-w64-ucrt-x86_64-librsvg mingw-w64-ucrt-x86_64-cairo \
    mingw-w64-ucrt-x86_64-python mingw-w64-ucrt-x86_64-freetype \
    mingw-w64-ucrt-x86_64-flac mingw-w64-ucrt-x86_64-libvorbis
```

2. Clone the repository and build in Release mode:
```bash
git clone https://github.com/Maxel90/Force3.git
cd Force3
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DPython3_ROOT_DIR=/ucrt64 -DCMAKE_PREFIX_PATH=/ucrt64
cmake --build build -j
```

3. Run the game:
Double-click `build/Force3.exe` (all required DLLs, assets, and the Python standard library are copied automatically into `build/`).

### macOS

1. Install dependencies using Homebrew:
```bash
brew install cmake ninja pkg-config librsvg cairo python@3.14
```

2. Clone the repository and build in Release mode:
```bash
git clone https://github.com/Maxel90/Force3.git
cd Force3
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

3. Run the game:
```bash
cd build
./Force3
```

## Project Structure

```text
├── src/            C++ source code (SFML interface, SVG rendering, Python bridge)
├── ia/             Python game engine (projet.py) and AI logic (algo_ia.py)
├── assets/         Graphical assets (icons, SVG files, fonts, audio)
├── CMakeLists.txt  Cross-platform build configuration
└── copy_deps.cmake Windows runtime dependency copy script
```

## License and Credits

<p align="center">
  <img src="assets/utbm.png" alt="UTBM Logo" width="180" />
</p>

<p align="center">
  Developed by students at <strong>UTBM (Université de Technologie de Belfort-Montbéliard)</strong> as part of the IA41 project.<br />
  This project is open source and licensed under the <strong>MIT License</strong>.
</p>
