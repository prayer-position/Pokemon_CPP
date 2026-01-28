# Pokémon C++ 🎮

A classic Pokémon-style RPG built from the ground up using **C++** and the **SFML** (Simple and Fast Multimedia Library). This project demonstrates the implementation of core RPG mechanics, including tile-based movement, battle systems, and data management in C++.

## 🚀 Features

- **Turn-Based Combat:** A fully functional battle system featuring move selection, HP tracking, and experience gain.
- **World Exploration:** Tile-map rendering with collision detection and interactive NPCs/wild encounters.
- **Dynamic Data:** Pokémon stats, moves, and types are handled via organized C++ classes and external resource files.
- **SFML Integration:** Utilizes SFML for high-performance 2D graphics, audio handling, and user input.
- **Entity Component System (ECS) Principles:** Clean architectural separation between game logic and rendering.

## 🛠️ Tech Stack

- **Language:** C++17 or higher
- **Library:** [SFML 2.5.1+](https://www.sfml-dev.org/)
- **Build System:** Makefile / CMake

## 📦 Installation & Setup

### Prerequisites
Ensure you have a C++ compiler (GCC/Clang) and SFML installed on your system.

**On Ubuntu/Debian:**
\`\`\`bash
sudo apt-get install libsfml-dev
\`\`\`

**On MacOS (Homebrew):**
\`\`\`bash
brew install sfml
\`\`\`

### Building the Project
1. Clone the repository:
   \`\`\`bash
   git clone https://github.com/prayer-position/Pokemon_CPP.git
   cd Pokemon_CPP
   \`\`\`
2. Compile the source code:
   \`\`\`bash
   make
   \`\`\`
3. Run the executable:
   \`\`\`bash
   ./bin/pokemon
   \`\`\`

## 🎮 How to Play

- **Arrow Keys:** Move the character around the map.
- **Z / Enter:** Interact with NPCs, talk to trainers, or confirm selections in battle.
- **X / Escape:** Open the menu or cancel selections.

## 📁 Project Structure

- \`/src\`: Contains all \`.cpp\` logic files.
- \`/include\`: Header files (\`.hpp\`) defining the game's architecture.
- \`/resources\`: Sprites, tilesets, fonts, and audio files.

## 🤝 Contributing

1. Fork the Project.
2. Create your Feature Branch (\`git checkout -b feature/AmazingFeature\`).
3. Commit your Changes (\`git commit -m 'Add some AmazingFeature'\`).
4. Push to the Branch (\`git push origin feature/AmazingFeature\`).
5. Open a Pull Request.

---
*Developed with ❤️ by [prayer-position](https://github.com/prayer-position)*
EOF
