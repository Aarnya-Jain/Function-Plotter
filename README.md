# Function Plotter and Visualizer

A mathematical function plotter written in C that visualizes single-variable functions using SDL2.

## Features

* Plots graphs of single-variable functions ( f(x) ) in an SDL window
* Visualizes the discreteness of sampled points
* Supports custom scaling
* Accepts arbitrary mathematical expressions in terms of `x`

**Example functions:**
`sin(x)`, `log10(sin(x^10))`, etc.

## Dependencies

* **SDL2**
  Repository: [https://github.com/libsdl-org/SDL](https://github.com/libsdl-org/SDL)

## Installing Dependencies

```bash
sudo apt install libsdl2-2.0-0 libsdl2-dev
```

## Build Instructions

```bash
cd Function-Plotter

gcc -Wall -Wextra fp.c tinyexpr.c -o fp `sdl2-config --cflags --libs` -lm
```

## Usage

```bash
./fp "<function in x>" <scale>
```

**Example:**

```bash
./fp "sin(x)" 50
```

## Demo

<img width="952" height="770" alt="Image" src="https://github.com/user-attachments/assets/22d8a0de-b5bb-4fb6-8efc-6f3a4da84c03" />

## Acknowledgements

* **TinyExpr** — expression parsing library
  [https://github.com/codeplea/tinyexpr](https://github.com/codeplea/tinyexpr)
