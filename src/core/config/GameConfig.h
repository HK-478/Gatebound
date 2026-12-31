//
// Created by Sharo on 31.12.2026.
//

#ifndef GATEBOUND_GAMECONFIG_H
#define GATEBOUND_GAMECONFIG_H

#include <string>
#include <vector>

// =========================================================================
// 1. CONFIGURATION DATA STRUCTS (Loaded from assets/data/config.ini)
// =========================================================================
struct CombatConfig
{
    int handSize = 5;
    int maxHandSize = 8;
    int maxSectors = 3;
    int normalEncountersPerSector = 4;
    int evasionCap = 50;
    int pointDefenseCap = 3;
    int gatlingStacksPerHit = 2;
    int gatlingBarrageCap = 6;
    int lockOnDamagePerStack = 2;
    int lockOnDecayOnMissile = 1;
    int overloadBeamEnergyPenalty = 2;
    int encounterRepairPercent = 5;
    int sectorRepairPercent = 25;
};

struct ScoringConfig
{
    int hullBonusMultiplier = 2;
    int turnBonusBaseTurns = 10;
    int turnBonusPerTurn = 15;
};

struct PlayerShipConfig
{
    std::string name;
    int hull = 100;
    int energy = 3;
    int evasion = 0;
    int specialValue = 0; // Katana: Point Defense | Syn: Gatling Barrage | Asgard: Shield Boost
    std::string sprite;
};

struct EnemyIntentConfig
{
    int damage = 0;
    int hits = 0;
    int shield = 0;
    int heal = 0;
};

struct EnemyShipConfig
{
    std::string name;
    int hull = 50;
    int evasion = 0;
    bool boss = false;
    int score = 100;
    std::string sprite;
    std::vector<EnemyIntentConfig> intents;
};

// =========================================================================
// 2. GAME CONFIG CLASS (Static-Only Pure C++ INI Config Store, Like Deck)
// =========================================================================
class GameConfig
{
    private:
        inline static bool initialized = false;
        inline static CombatConfig combatCfg;
        inline static ScoringConfig scoringCfg;
        inline static PlayerShipConfig katanaCfg;
        inline static PlayerShipConfig synCfg;
        inline static PlayerShipConfig asgardCfg;
        inline static EnemyShipConfig xenonPCfg;
        inline static EnemyShipConfig xenonKCfg;
        inline static EnemyShipConfig xenonICfg;

        static void ensureInitialized();

    public:
        // Static-only class (prevent instantiation & copying)
        GameConfig() = delete;
        GameConfig(const GameConfig&) = delete;
        GameConfig& operator=(const GameConfig&) = delete;

        // Resets all values to built-in defaults matching assets/data/config.ini
        static void resetDefaults();

        // Parses INI text (from Qt resource :/data/config.ini or an external config.ini file)
        static bool loadFromIni(const std::string& iniContent);

        // Read-only accessors used by Ships, Enemies, BattleManager & UI
        static const CombatConfig& combat();
        static const ScoringConfig& scoring();
        static const PlayerShipConfig& katana();
        static const PlayerShipConfig& syn();
        static const PlayerShipConfig& asgard();
        static const EnemyShipConfig& xenonP();
        static const EnemyShipConfig& xenonK();
        static const EnemyShipConfig& xenonI();
};

#endif //GATEBOUND_GAMECONFIG_H
