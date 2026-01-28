Pokémon C++ 🎮
A classic Pokémon-style RPG built from the ground up using C++ and the SFML (Simple and Fast Multimedia Library). This project demonstrates the implementation of core RPG mechanics, including tile-based movement, battle systems, and data management in C++.

🚀 Features
Turn-Based Combat: A fully functional battle system featuring move selection, HP tracking, and experience gain.

World Exploration: Tile-map rendering with collision detection and interactive NPCs/wild encounters.

Dynamic Data: Pokémon stats, moves, and types are handled via organized C++ classes and external resource files.

SFML Integration: Utilizes SFML for high-performance 2D graphics, audio handling, and user input.

Entity Component System (ECS) Principles: Clean architectural separation between game logic and rendering.

🛠️ Tech Stack
Language: C++17 or higher

Library: SFML 2.5.1+

Build System: Makefile / CMake (Choose based on your specific setup)

📦 Installation & Setup
Prerequisites
Ensure you have a C++ compiler (GCC/Clang) and SFML installed on your system.

On Ubuntu/Debian:

Bash
sudo apt-get install libsfml-dev
On MacOS (Homebrew):

Bash
brew install sfml
Building the Project
Clone the repository:

Bash
git clone https://github.com/prayer-position/Pokemon_CPP.git
cd Pokemon_CPP
Compile the source code:

Bash
make
Run the executable:

Bash
./bin/pokemon
🎮 How to Play
Arrow Keys: Move the character around the map.

Z / Enter: Interact with NPCs, talk to trainers, or confirm selections in battle.

X / Escape: Open the menu or cancel selections.

Space: (Optional: specific to your build) Run or interact.

📁 Project Structure
/src: Contains all .cpp logic files (Engine, Battle, Entities).

/include: Header files (.hpp) defining the game's architecture.

/resources: Sprites, tilesets, fonts, and audio files.

/tests: Unit tests for core mechanics (if applicable).
