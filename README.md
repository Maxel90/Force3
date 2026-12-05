Linux : 

sudo apt install build-essential cmake git pkg-config python3-dev librsvg2-dev libcairo2-dev libx11-dev libxrandr-dev libxcursor-dev libxi-dev libgl1-mesa-dev libudev-dev libopenal-dev libvorbis-dev libflac-dev libfreetype-dev
cmake -B build && cmake --build build -j
./build/Force3

Windows : 

pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-pkgconf mingw-w64-x86_64-librsvg mingw-w64-x86_64-python
cmake -B build -G "MinGW Makefiles" && cmake --build build -j

