# Meteor Dodge

Game arcade 2D berbasis **C++23** dan **Raylib** tanpa aset eksternal. Seluruh visual dirender memakai primitive shapes Raylib dengan palet warna modern dan efek partikel.

## Fitur
- State machine (`MENU`, `PLAYING`, `GAME_OVER`)
- Kontrol gerak mulus delta-time (`WASD` / `Arrow Keys`) dengan normalisasi diagonal
- Rintangan meteor prosedural dengan tingkat kesulitan meningkat seiring waktu
- Efek partikel thruster & ledakan tabrakan
- Sistem skor, best score per sesi, level progresif, dan restart instan (`R` / `SPACE`)

## Prasyarat
- Compiler C++23 (`g++` atau `clang++`)
- `cmake` (>= 3.20)
- `raylib` terpasang di sistem

## Build & Jalankan

```bash
cmake -S . -B build
cmake --build build -j
./build/meteor_dodge
```

## Menjalankan Self-Test

```bash
ctest --test-dir build --output-on-failure
```

## Kontrol
- `WASD` / `Arrow Keys`: Gerakkan pesawat
- `SPACE` / `ENTER`: Mulai game (dari menu)
- `R` / `SPACE`: Restart instan (saat Game Over)
- `ESC`: Keluar

## Struktur Proyek

```text
.
├── CMakeLists.txt
├── include/
│   ├── Config.hpp
│   ├── Game.hpp
│   ├── Hazard.hpp
│   ├── ParticleSystem.hpp
│   └── Player.hpp
├── src/
│   ├── Game.cpp
│   ├── Hazard.cpp
│   ├── ParticleSystem.cpp
│   ├── Player.cpp
│   └── main.cpp
└── tests/
    └── self_test.cpp
```
