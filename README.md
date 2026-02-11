# ♟️ Chess Console Engine

> A lightweight, terminal-based chess environment written in C.
> Currently implementing board state management, ANSI rendering, and coordinate-based movement.

![Language](https://img.shields.io/badge/Language-C-blue.svg)
![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20macOS-lightgrey.svg)
![Status](https://img.shields.io/badge/Status-Sandbox%20Mode-orange.svg)

## 📖 About
**Chess Console Engine** is a C project designed to explore low-level game logic implementation. It focuses on memory management using pointers and multidimensional arrays to represent game states efficiently in a CLI environment.

**Current State:** The engine operates in **Sandbox Mode**. This means players can move pieces freely to any square to analyze positions or test board mechanics. Strict rule enforcement (move validation) is next on the roadmap.

## ✨ Features
* **Terminal Rendering:** Custom board visualization using ANSI escape codes for coloring.
* **Coordinate System:** Standard algebraic notation input (e.g., `e2 e4`).
* **Memory Management:** Efficient use of pointer arithmetic for board navigation.
* **Hotseat Multiplayer:** Supports two players inputting moves sequentially.

## 🚀 Getting Started

### Prerequisites
You need a C compiler (like `gcc`) installed on your system. If you would like to use any other compiler, you will need to edit the Makefile to accommodate.

### Compilation
Clone the repository and compile the source code:

```bash
git clone [https://github.com/Kcisti/chess-console-engine.git](https://github.com/Kcisti/chess-console-engine.git)
cd chess-console-engine
make
```

Clean the repository of the compiled executable:

```bash
make clean
```
