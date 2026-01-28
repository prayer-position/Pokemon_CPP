# Pokémon C++ 🎮

A classic Pokémon-style RPG built from the ground up using **C++** and the **SFML** (Simple and Fast Multimedia Library). This project demonstrates the implementation of core RPG mechanics, including tile-based movement, battle systems, and data management in C++.

## 🚀 Features

- **Turn-Based Combat:** A fully functional battle system featuring move selection, HP tracking, and experience gain.
- **Dynamic Data:** Pokémon stats, moves, and types are handled via organized C++ classes and external resource files.
- **SDL3 Integration:** Utilizes SFML3 for high-performance 2D graphics, audio handling, and user input.

## 🛠️ Tech Stack

- **Language:** C++17 or higher
- **Library:** [SDL3](https://wiki.libsdl.org/SDL3/FrontPage)
- **Build System:** Makefile / CMake

## 📦 Installation & Setup

### Prerequisites
Ensure you have a C++ compiler (GCC/Clang) and SFML installed on your system.

**On Ubuntu/Debian:**
```bash
sudo apt-get install libsfml-dev
```

**On MacOS (Homebrew):**
```bash
brew install sfml
```

### Building the Project
1. Clone the repository:
   ```bash
   git clone https://github.com/prayer-position/Pokemon_CPP.git
   cd Pokemon_CPP
   ```
2. Compile the source code:
   ```bash
   make
   ```
3. Run the executable:
   ```bash
   ./bin/pokemon
   ```

## 📁 Project Structure

- \`/src\`: Contains all \`.cpp\` logic files.
- \`/include\`: Header files (\`.hpp\`) defining the game's architecture.
- \`/resources\`: Sprites, tilesets, fonts, and audio files.

