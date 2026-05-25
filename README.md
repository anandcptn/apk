# CppFlappyBird → WebAssembly

This folder contains the game ported to compile with **Emscripten** so it runs
in any modern browser as a `.wasm` file.

## What changed from the original

| Area | Original | WASM port |
|---|---|---|
| Main loop | `while(window.isOpen())` | `emscripten_set_main_loop()` |
| Highscore storage | `highscore.ini` (file I/O) | `localStorage` (JS interop) |
| Touch/click input | Keyboard only | Added mouse/touch events |
| Font loading | File path | Embedded with `--embed-file` |
| Build system | VS solution | CMake + Emscripten toolchain |

---

## Prerequisites

Install **Emscripten** once on your machine:

```bash
git clone https://github.com/emscripten-core/emsdk.git ~/emsdk
cd ~/emsdk
./emsdk install latest
./emsdk activate latest
source ~/emsdk/emsdk_env.sh   # add to ~/.bashrc for convenience
```

---

## Build

```bash
cd FlappyBirdWASM
chmod +x build_wasm.sh
./build_wasm.sh
```

This produces three files inside `build_wasm/`:

```
FlappyBird.html   ← open this in a browser
FlappyBird.js     ← Emscripten glue
FlappyBird.wasm   ← the actual WebAssembly binary
```

---

## Run locally

Browsers block WebAssembly on `file://`. Use a tiny local server:

```bash
python3 -m http.server 8080
# open http://localhost:8080/build_wasm/FlappyBird.html
```

---

## Controls

| Action | Input |
|---|---|
| Flap / Start | Space, Click, or Tap |
| Restart | Space / Click / Tap (after death delay) |
| Force restart | R |

---

## Deploy

Upload the three files (`FlappyBird.html`, `.js`, `.wasm`) to any static host
(GitHub Pages, Netlify, itch.io, Vercel…). Keep them in the same directory.
