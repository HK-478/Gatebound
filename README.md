# Gatebound

![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Qt 6](https://img.shields.io/badge/Qt-6%20Widgets-41CD52?style=flat-square&logo=qt&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.24%2B-064F8C?style=flat-square&logo=cmake&logoColor=white)
![CS50](https://img.shields.io/badge/CS50-Final%20Project-A51C30?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Windows-0078D6?style=flat-square)

#### Video Demo: `<URL HERE>`

---

## About the Project

**Gatebound** is my CS50 Final Project — a turn-based sci-fi deckbuilder written in **C++20** with **Qt 6** and custom 8-bit pixel art.

I wanted to combine two things I really enjoy: roguelike card combat (similar to *Slay the Spire*) and the Terran vs. Xenon ship universe from *X4: Foundations*. You pick a Terran/ATF ship, enter your pilot callsign, and fight through escalating Xenon encounters all the way to a Xenon I battleship boss, managing energy, shields, evasion, and ship-specific weapon synergies each turn.

> [!NOTE]
> Ship names and design inspiration (*Katana*, *Syn*, *Asgard*, *Xenon P*, *Xenon K*, *Xenon I*) are used with permission of **Egosoft**. All code and gameplay logic are original to this project.

---

## Ships & Encounters

Each playable vessel has its own base stats, passive mechanic, and 10 unique cards mixed with 6 Universal fleet cards (36 cards total):

| Ship | Class | Playstyle & Signature Mechanic |
| :--- | :--- | :--- |
| **Katana** | M-Class Corvette | Fast interceptor built around **Evasion**, **Point Defense**, and missile interception |
| **Syn** | L-Class Destroyer | Heavy multi-hit attacker scaling up **Gatling Barrage** stacks and torpedo salvos |
| **Asgard** | XL-Class Battleship | High-hull dreadnought with **Shield Boost**, shield-scaling attacks, and the spinal **XL Fusion Beam** |

On the hostile side, enemies telegraph their next move (`EnemyIntent`) every turn so you can react tactically:

- **Xenon P** — Agile corvette with rapid multi-hit bursts and shield subroutines.
- **Xenon K** — Heavy destroyer packing hard-hitting graviton volleys and thick shield matrices.
- **Xenon I `[BOSS]`** — Colossal battleship running a 5-turn escalation pattern with a telegraphed charge-up into a 3-hit obliteration salvo and hull repair.

---

## Architecture & Design Decisions

One thing I paid close attention to was keeping the **game logic (`src/core`) completely decoupled from Qt (`src/ui`)**. None of the core ship, card, or deck headers include Qt — everything in `core/` is plain C++20.

- **Data-driven cards (`assets/data/cards.csv`):** Instead of hardcoding 36 card classes, every card is loaded at runtime by a lightweight C++ CSV parser in `Deck::loadFromCsv()`. That makes tweaking damage, energy costs, or exhaust flags fast and painless.
- **Custom pixel-art UI (`CardWidget` & `BattleWidget`):** Cards are painted directly with `QPainter` using nearest-neighbor scaling (`Qt::FastTransformation`) so the 8-bit frames and weapon sprites stay razor-sharp without blurry interpolation.
- **Persistent Scoreboard:** Players enter their pilot callsign right on the main menu (saved locally via `QSettings`), and completed runs are stored as JSON in `QStandardPaths::AppDataLocation` with rank sorting and per-ship filtering.

<details>
<summary><strong>Project Structure</strong></summary>

```text
Gatebound/
├── CMakeLists.txt
├── assets/
│   ├── resources.qrc          # Qt resource bundle (sprites, UI frames, cards.csv)
│   ├── data/cards.csv         # 36 cards across Katana, Syn, Asgard & Universal sets
│   ├── backgrounds/           # Main menu, ship select, combat & scoreboard scenes
│   ├── sprites/               # Terran ships, Xenon enemies, weapons & projectiles
│   └── ui/                    # 8-bit buttons, panels, card frames & HUD icons
└── src/
    ├── main.cpp               # App entry point, global stylesheet & fixed 1280x720 window
    ├── core/                  # Pure C++20 game logic (no Qt dependencies)
    │   ├── battle/            # BattleManager (turn loop, card effects & progression)
    │   ├── cards/             # Card struct & Deck (draw/hand/discard/exhaust + CSV loader)
    │   └── ships/             # Ship base class, player ships & Xenon enemy AI
    └── ui/                    # Qt 6 Widgets frontend
        ├── mainwindow.*       # Main menu, pilot callsign panel & screen router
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

## Progress & Roadmap

- [x] Core `Ship` hierarchy (`Katana`, `Syn`, `Asgard`) & Xenon AI (`XenonP`, `XenonK`, `XenonI`)
- [x] Pure C++ `Card` & `Deck` system with embedded CSV loader (`cards.csv`)
- [x] 8-bit UI screens: Main Menu with Pilot Callsign input, Ship Select, Battle Arena & Custom `CardWidget`
- [x] Persistent JSON Scoreboard with rank highlighting & ship filtering
- [ ] Full `BattleManager` turn loop, card special-effect resolution & multi-sector progression
- [ ] Final card/ship stat balancing & playtesting against all 3 Xenon encounters

---

## Credits

- **Egosoft** — Permission to use ship names and X-Universe inspiration (*Katana*, *Syn*, *Asgard*, *Xenon*).
- **CS50** — Built as my final project for Harvard's CS50x.
