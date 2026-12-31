# Gatebound

![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Qt 6](https://img.shields.io/badge/Qt-6%20Widgets-41CD52?style=flat-square&logo=qt&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.24%2B-064F8C?style=flat-square&logo=cmake&logoColor=white)
![CS50](https://img.shields.io/badge/CS50-Final%20Project-A51C30?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Windows-0078D6?style=flat-square)
![License: Non-Commercial](https://img.shields.io/badge/License-Non--Commercial%20Only-E07A2E?style=flat-square)

#### Video Demo: `https://www.youtube.com/watch?v=CQ6zGXZU3lY`

---

## About the Project

**Gatebound** is my CS50 Final Project — a turn-based sci-fi deckbuilder written in **C++20** with **Qt 6** and 8-bit pixel art.

I wanted to combine two things I really enjoy: roguelike card combat (similar to *Slay the Spire*) and the Terran vs. Xenon ship universe from *X4: Foundations*. You pick a Terran/ATF ship, enter your pilot callsign, and fight through **3 sectors** (each with **4 escalating Xenon patrol waves** followed by a **Xenon I boss fight**). After every victory, you can pick **1 of 3 Universal fleet cards** to add to your deck while balancing energy, shields, evasion, and ship-specific weapon synergies each turn.

After two years of retraining in software development and after completing the CS50x Course, witch taught me a lot, I'm genuinely proud that I can put together a project like this. At the same time, it still impressed me how fast even a fairly simple-looking game can get surprisingly deep once everything starts interacting. One of the biggest lessons along the way was how often a change in one place forces you to go back and adjust completely different parts of the codebase — I still caught myself jumping back and forth between files instead of finishing everything cleanly one step after another, and dealing with those dependencies taught me a lot.

> [!NOTE]
> Ship names and design inspiration (*Katana*, *Syn*, *Asgard*, *Xenon P*, *Xenon K*, *Xenon I*) are used with permission of **Egosoft**. All gameplay code is original to this project and released for **non-commercial use only**.

---

## AI Usage & Transparency Disclaimer

I want to be completely upfront about where AI was used during this project and what I built myself:

- **Art & Data Files:** The 8-bit graphics/sprites, `assets/data/config.ini`, and `assets/data/cards.csv` were created and refined with AI assistance.
- **Qt UI Completion:** I originally started the UI myself, but `BattleWidget` and `ShipSelectWidget` were later completed with AI help. I honestly underestimated how complex the Qt side of things would get, and I'm not deep enough into Qt yet to build all of the custom painting, layouts, and animations from scratch on my own.
- **Core Logic & Learning Process:** To make sure I actually got the learning effect out of this project, I used AI to generate structured `TODO`s and then wrote the implementations myself. The **core classes** (`Ship` hierarchy, `Deck`/`Card`, `BattleManager`) and the **initial UI classes** are my own work (formatted intentionally using consistent style templates for readability), and the **`GameConfig`** class was adapted from an example.
- **Final Integration & Polish:** Toward the end of the project, AI also helped me wire up the `MainWindow` ↔ `BattleManager` integration, add the 1-of-3 post-combat card reward flow, and do a final cleanup pass on comments and edge cases.
- **Game Balancing via Simulation:** Balancing a deckbuilder turned out to be much harder than I expected — tiny tweaks to energy, shields, or card damage could quickly make one ship feel completely overpowered while another felt underpowered. Having AI build and run automated combat simulations across hundreds of full runs was a massive time-saver here, making it possible to spot those imbalances quickly and tune all three ships into a fair, fun range instead of having to manually playtest every single change.

---

## Ships & Encounters

Each playable vessel starts with its own base stats, class energy pool (M: 3 / L: 4 / XL: 5), passive mechanic, and **10 unique starter cards**, expandable via **16 Universal fleet cards** offered as 1-of-3 post-combat rewards (**46 cards total**):

| Ship | Class | Playstyle & Signature Mechanic |
| :--- | :--- | :--- |
| **Katana** | M-Class Corvette (3 Energy) | Fast interceptor built around percentage **Evasion**, **Point Defense** damage reduction, and hit interception |
| **Syn** | L-Class Destroyer (4 Energy) | Heavy multi-hit attacker scaling **Gatling Barrage** stacks for bonus Gatling hits and torpedo salvos |
| **Asgard** | XL-Class Battleship (5 Energy) | Capital dreadnought with passive **Shield Boost**, heavy 2–4 Energy batteries, and the spinal **XL Fusion Beam** |

On the hostile side, enemies telegraph their next move (`EnemyIntent`) every turn so you can react tactically:

- **Xenon P** — Agile corvette with rapid multi-hit bursts and shield subroutines.
- **Xenon K** — Heavy destroyer packing hard-hitting graviton volleys and thick shield matrices.
- **Xenon I `[BOSS]`** — Colossal sector boss appearing at the end of every sector (escalating from *Vanguard* → *Dreadnought* → full *Xenon I*), running a 5-turn pattern with a telegraphed charge-up into a 3-hit obliteration salvo and hull repair.

---

## Architecture & Design Decisions

One thing I paid close attention to was keeping the **game logic (`src/core`) completely decoupled from Qt (`src/ui`)**. None of the core ship, card, deck, config, or battle headers include Qt — everything in `core/` is plain C++20.

- **Data-driven cards & balance config (`assets/data/cards.csv` & `assets/data/config.ini`):** Instead of hardcoding 46 card classes or ship stats, cards are loaded at runtime by `Deck::loadFromCsv()` and combat, ship, enemy, and scoring values are loaded by `GameConfig::loadFromIni()`. Dropping a modified `config.ini` next to `Gatebound.exe` overrides the embedded file without needing to recompile.
- **Custom pixel-art UI (`CardWidget` & `BattleWidget`):** Cards are painted directly with `QPainter` using nearest-neighbor scaling (`Qt::FastTransformation`) so the 8-bit frames and weapon sprites stay crisp instead of getting blurred.
- **Persistent Scoreboard:** Players enter their pilot callsign right on the main menu (saved locally via `QSettings`), and finished runs are stored as JSON in `QStandardPaths::AppDataLocation` with rank sorting and per-ship filtering.

<details>
<summary><strong>Project Structure</strong></summary>

```text
Gatebound/
├── CMakeLists.txt
├── assets/
│   ├── resources.qrc          # Qt resource bundle (sprites, UI frames, cards.csv, config.ini)
│   ├── data/cards.csv         # 46 cards across Katana, Syn, Asgard & Universal reward pool
│   ├── data/config.ini        # Central ship, enemy, combat & scoring balance configuration
│   ├── backgrounds/           # Main menu, ship select, combat & scoreboard scenes
│   ├── sprites/               # Terran ships, Xenon enemies, weapons & projectiles
│   └── ui/                    # 8-bit buttons, panels, card frames & HUD icons
└── src/
    ├── main.cpp               # App entry point, config loader, global stylesheet & 1280x720 window
    ├── core/                  # Pure C++20 game logic (no Qt dependencies)
    │   ├── battle/            # BattleManager (turn loop, card effects, rewards & 3-sector progression)
    │   ├── cards/             # Card struct & Deck (draw/hand/discard/exhaust/rewards + CSV loader)
    │   ├── config/            # GameConfig (pure C++ INI parser & central balance store)
    │   └── ships/             # Ship base class, player ships & Xenon enemy AI
    └── ui/                    # Qt 6 Widgets frontend
        ├── mainwindow.*       # Main menu, pilot callsign panel, screen router & BattleManager bridge
        ├── components/        # CardWidget (custom 8-bit animated card renderer)
        └── screens/           # ShipSelectWidget, BattleWidget & ScoreBoardWidget
```

</details>

---

## Building & Running

### Prerequisites

- **C++20 compiler** (tested with MinGW-w64 / GCC on Windows)
- **CMake 3.24+**
- **Qt 6** (`Core`, `Gui`, `Widgets`)

> [!TIP]
> `CMakeLists.txt` defaults `CMAKE_PREFIX_PATH` to `C:/Qt/6.12.1/mingw_64`. If your Qt 6 installation lives somewhere else, pass `-DCMAKE_PREFIX_PATH=/path/to/qt6` when configuring CMake.

### Build via CLI

```bash
cmake -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.12.1/mingw_64"
cmake --build build --target Gatebound
```

Or simply open the project folder in **CLion** and run the `Gatebound` target — on Windows, the post-build step copies the required Qt DLLs and `qwindows.dll` platform plugin next to `Gatebound.exe` automatically.

---

## Implemented Milestones

- [x] Core `Ship` hierarchy (`Katana`, `Syn`, `Asgard`) & Xenon AI (`XenonP`, `XenonK`, `XenonI`)
- [x] Pure C++ `Card` & `Deck` system with embedded CSV loader (`cards.csv`) and separate Universal reward pool
- [x] 8-bit UI screens: Main Menu with Pilot Callsign input, Ship Select, Battle Arena, 1-of-3 Card Reward Picker & Custom `CardWidget`
- [x] Persistent JSON Scoreboard with rank highlighting & ship filtering
- [x] Full `BattleManager` turn loop, percentage Evasion, Point Defense damage reduction, Gatling Barrage bonus hits & 3-sector boss progression
- [x] Central `config.ini` balancing verified through automated multi-run combat simulations across all 3 ships

---

## License & Credits

### Non-Commercial License

This project is shared strictly under a **Non-Commercial License**. Anyone is welcome to play it, study the code, fork it, or build upon it for personal, educational, or hobby projects — **commercial use, resale, or monetization of any kind is not permitted**.

### Credits

- **Egosoft** — Permission to use ship names and X-Universe inspiration (*Katana*, *Syn*, *Asgard*, *Xenon*).
- **CS50** — Built as my final project for Harvard's CS50x.
