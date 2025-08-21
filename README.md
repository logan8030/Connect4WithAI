# Logan's Connect 4

A C-based implementation of the classic Connect 4 game with SDL2 graphics.

### Features:
- Animated disc drops
- 4 AI difficulty levels (from Recruit to Veteran)
- Win visualization with glowing highlights
- Reset and difficulty selection buttons
- Optional command-line mode for terminal-based play

---

## Requirements

Install these dependencies first:

- [SDL2](https://www.libsdl.org/)
- SDL2_gfx
- SDL2_ttf
- Clang or GCC
- A TTF font file (included: `Roboto-VariableFont_wdth,wght.ttf`)

### Install on macOS (via Homebrew):

If not installed via Homebrew, please adjust Makefile

```bash
brew install sdl2 sdl2_gfx sdl2_ttf


---

## Project Structure

connect4/
├── main.c                  # SDL2 visual game
├── main_cl.c               # Command-line fallback version
├── connect4.c              # Game logic, rendering, AI
├── connect4.h             
├── Roboto-VariableFont_wdth,wght.ttf   # Font file for UI text
├── Makefile
└── README.md
