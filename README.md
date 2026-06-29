# BRICK-BREAKER-GAME-
Classic arcade Brick Breaker built with C++ &amp; Raylib - smash 60 bricks across 6 colorful rows, control ball angle with paddle physics, and survive 3 lives. Features OOP design (Ball, Paddle, Brick classes), sprite rendering, delta-time movement &amp; a clean game-state machine.  C++17  Raylib  OOP  Game Dev  2nd Sem 2nd Project
<div align="center">

# 🧱 Brick Breaker

**A classic arcade-style Brick Breaker game built with C++ & Raylib**

![C++](https://img.shields.io/badge/C++-17-blue?style=flat-square&logo=cplusplus)
![Raylib](https://img.shields.io/badge/Raylib-5.0-red?style=flat-square)
![OOP](https://img.shields.io/badge/OOP-2nd%20Semester-green?style=flat-square)
![Status](https://img.shields.io/badge/Status-Complete-brightgreen?style=flat-square)

> 2nd Project · 2nd Semester · Object-Oriented Programming  
> Roll No: **BSAI25033**

</div>

---

## 🎮 Game Preview

```
┌──────────────────────────────────────────────────────────────────────┐
│  Score: 850            ♥ ♥ ♥              Level: 1                   │
├──────────────────────────────────────────────────────────────────────┤
│  ████████  ████████  ████████  ████████  ████████  ████████  (RED)   │
│  ████████  ████████  ████████  ████████  ████████  ████████  (RED)   │
│  ████████  ████████        ██  ████████  ████████  ████████  (ORANGE)│
│  ████████  ████████  ████████  ████████        ██  ████████  (ORANGE)│
│  ████████  ████████  ████████  ████████  ████████  ████████  (GREEN) │
│  ████████        ██  ████████  ████████  ████████  ████████  (GREEN) │
│                                                                      │
│                          ● (ball)                                    │
│                                                                      │
│                       [══ PADDLE ══]                                 │
└──────────────────────────────────────────────────────────────────────┘
         SPACE to launch  |  A/D or ←/→ to move  |  Q to quit
```

---

## ✨ Features

- **Three-layer brick grid** — 6 rows × 10 columns (60 bricks total)
- **Multi-hit bricks** — top two rows require 2 hits; lower rows break in one
- **Physics-accurate bouncing** — angle-based reflection off walls, paddle, and bricks
- **Paddle spin control** — hit position on the paddle affects the ball's exit angle
- **Sprite rendering** — all game objects use PNG textures via Raylib
- **4 game states** — Menu → Playing → Win / Game Over
- **Score system** — 10 pts for single-HP bricks, 25 pts for 2-HP bricks
- **3 lives** — lose one each time the ball falls below the paddle
- **60 FPS** fixed frame rate with `GetFrameTime()` delta-time movement
- **Keyboard controls** for both WASD and arrow key layouts

---

## 🗂️ Project Structure

```
brick_breaker/
│
├── BSAI25033-main.cpp              # Game loop, collision logic, state machine
│
├── BSAI25033-Ball.h         # Ball class — declaration
├── BSAI25033-Ball.cpp       # Ball class — movement, bounce, launch
│
├── BSAI25033-Brick.h        # Brick class — declaration
├── BSAI25033-Brick.cpp             # Brick class — HP, hit, drawing
│
├── BSAI25033-Paddle.h       # Paddle class — declaration
├── BSAI25033-Paddle.cpp     # Paddle class — movement, boundary clamping
│
├── background.png                  # Background texture
├── ball.png                        # Ball sprite
├── brick.png                       # Brick sprite (recolored at draw time)
└── paddle.png                      # Paddle sprite
```

---

## 🧠 OOP Design

This project demonstrates core Object-Oriented Programming principles:

### Classes

| Class    | Responsibility |
|----------|---------------|
| `Ball`   | Stores position, velocity, radius, launch state. Handles movement, wall bouncing, and sprite rendering. |
| `Brick`  | Stores position, HP, alive state. Supports multi-hit logic and colored rendering. |
| `Paddle` | Stores position and dimensions. Handles horizontal movement with screen-edge clamping. |

### Principles Applied

- **Encapsulation** — All class data is `private`; exposed through clean `get*()` accessor methods
- **Abstraction** — Game loop in `main()` calls only high-level `.update()`, `.draw()`, `.hit()` methods
- **Separation of Concerns** — Physics, rendering, and state management are cleanly separated
- **Single Responsibility** — Each class manages exactly one game entity

### State Machine

```
          ENTER / 1
MENU ─────────────────► PLAYING
 ▲                         │
 │   M                     │ all bricks destroyed
 │◄─────── WIN ◄───────────┤
 │                         │ lives == 0
 │◄─────── GAMEOVER ◄──────┘
              │
              └── R to Restart
```

---

## 🕹️ Controls

| Key | Action |
|-----|--------|
| `ENTER` / `1` | Start game from menu |
| `A` / `←` | Move paddle left |
| `D` / `→` | Move paddle right |
| `SPACE` | Launch ball |
| `R` | Restart after win/game over |
| `M` | Return to main menu |
| `Q` | Quit game |

---

## 🏆 Scoring

| Brick Type | Points |
|------------|--------|
| Single-HP brick (rows 3–6) | **10 pts** |
| Double-HP brick destroyed (rows 1–2) | **25 pts** |

---

## 🛠️ Build & Run

### Prerequisites

- [Raylib 5.0+](https://www.raylib.com/) installed
- A C++17 compatible compiler (g++, clang++, MSVC)

### Linux / macOS

```bash
git clone https://github.com/<your-username>/brick-breaker.git
cd brick-breaker

g++ BSAI25033-main.cpp \
    BSAI25033-Eval-Ball.cpp \
    BSAI25033-Brick.cpp \
    BSAI25033-Paddle.cpp \
    -o BrickBreaker \
    -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

./BrickBreaker
```

### Windows (MinGW)

```bash
g++ BSAI25033-main.cpp BSAI25033-Ball.cpp BSAI25033-Brick.cpp BSAI25033-Paddle.cpp ^
    -o BrickBreaker.exe -lraylib -lopengl32 -lgdi32 -lwinmm
BrickBreaker.exe
```

> ⚠️ Make sure `background.png`, `ball.png`, `brick.png`, and `paddle.png` are in the **same directory** as the executable.

---

## 📐 Technical Details

- **Window size:** 800 × 600 px
- **Brick grid:** 6 rows × 10 columns, each 77.5 × 20.5 px
- **Ball speed:** 350 px/s
- **Paddle speed:** 400 px/s
- **Paddle dimensions:** 130 × 20 px
- **Delta-time movement** for frame-rate-independent physics
- **Overlap-based collision** — resolves X/Y overlap separately for accurate corner bounces

---

## 👨‍💻 Author

| Field | Info |
|-------|------|
| Name | *NUMAN AMJAD* |
| Roll No | BSAI25033 |
| Course | Object-Oriented Programming (2nd Semester) |
| Project | PROJECT 2 — Brick Breaker |

---

<div align="center">

Made with ❤️ using **C++** and **Raylib**


</div>
