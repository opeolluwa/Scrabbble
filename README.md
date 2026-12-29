# Scrabbble

A Scrabble-inspired command-line word game written in C++23

## Overview

Scrabbble is a terminal word game. Players log in with a name persisted in a local
SQLite database, then receive a random word from the dictionary with its definition
as a clue and its letters scrambled. The goal is to unscramble the letters back into
the original word before running out of attempts.

## Getting started

To run the application locally, ensure the following prerequisites are made available

- A C++23 compiler with `<format>` support (e.g. [LLVM/Clang](https://llvm.org))
- [CMake](https://cmake.org) >= 4.3
- [SQLite3](https://sqlite.org)
- [just](https://just.systems) and `clang-format` (optional, for formatting sources)

## Tools

- **Language:** C++23
- **Build system:** CMake (with `FetchContent` for third-party libraries)
- **Database & ORM:** SQLite3 with [sqlite_orm](https://github.com/fnc12/sqlite_orm) v1.10
- **JSON parsing:** [nlohmann/json](https://github.com/nlohmann/json) v3.12.0 (loads `data/words.json`)
- **Formatting:** `clang-format` (LLVM-based config in `.clang-format`) via `just fmt`

### Local development

On macOS with Homebrew, you can install the build prerequisites with
`brew install cmake llvm sqlite`. CMake fetches `sqlite_orm` and `nlohmann/json`
automatically on first configure.

```sh
git clone https://github.com/opeolluwa/Scrabbble.git
cd Scrabbble

cmake -S . -B build \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_C_COMPILER=/opt/homebrew/opt/llvm/bin/clang \
  -DCMAKE_CXX_COMPILER=/opt/homebrew/opt/llvm/bin/clang++
cmake --build build --target scrabble

cd build
./scrabble
```

Notes:

- The explicit LLVM paths above target Apple Silicon Homebrew installations and
  guarantee `<format>` support. On Intel Macs, adjust `/opt/homebrew` to
  `/usr/local`. If your default compiler already supports C++23 `<format>` (e.g.
  GCC 13+ or recent Clang), you can omit both `-DCMAKE_C_COMPILER` and
  `-DCMAKE_CXX_COMPILER` flags.
- CMake copies `data/` next to the binary after building, and `data/words.json` is
  loaded relative to your current working directory. Run the binary from the build
  directory (or from CLion with its default `cmake-build-debug` working directory).
- A local SQLite database file `application.db` is created in the working directory
  on first run and the `players` table is created automatically.
- To format the codebase, run:

```sh
just fmt
```
