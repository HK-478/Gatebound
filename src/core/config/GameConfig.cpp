//
// Created by Sharo on 31.12.2026.
//

#include "GameConfig.h"

#include <algorithm>
#include <cctype>
#include <sstream>

namespace
{
std::string trim(const std::string& s)
{
    std::size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start])))
    {
        ++start;
    }

    std::size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1])))
    {
        --end;
    }

    return s.substr(start, end - start);
}

bool parseInt(const std::string& value, int& out)
{
    try
    {
        out = std::stoi(value);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

void applyPlayerKey(PlayerShipConfig& cfg,
                    const std::string& key,
                    const std::string& val,
                    const std::string& specialKeyName)
{
    if (key == "name")
        cfg.name = val;
    else if (key == "sprite")
        cfg.sprite = val;
    else if (key == "hull")
        parseInt(val, cfg.hull);
    else if (key == "energy")
        parseInt(val, cfg.energy);
    else if (key == "evasion")
        parseInt(val, cfg.evasion);
    else if (key == specialKeyName || key == "special_value")
        parseInt(val, cfg.specialValue);
}

void applyEnemyKey(EnemyShipConfig& cfg, const std::string& key, const std::string& val)
{
    if (key == "name")
    {
        cfg.name = val;
    }
    else if (key == "sprite")
    {
        cfg.sprite = val;
    }
    else if (key == "hull")
    {
        parseInt(val, cfg.hull);
    }
    else if (key == "evasion")
    {
        parseInt(val, cfg.evasion);
    }
    else if (key == "boss")
    {
        int b = 0;
        if (parseInt(val, b))
            cfg.boss = (b != 0);
        else
            cfg.boss = (val == "true" || val == "True" || val == "TRUE");
    }
    else if (key == "score")
    {
        parseInt(val, cfg.score);
    }
    else if (key.rfind("intent", 0) == 0)
    {
        // Parse keys of form "intent<N>_damage", "intent<N>_hits", "intent<N>_shield", "intent<N>_heal"
        const std::size_t underscore = key.find('_');
        if (underscore == std::string::npos || underscore <= 6)
            return;

        int idx = -1;
        if (!parseInt(key.substr(6, underscore - 6), idx) || idx < 0 || idx > 20)
            return;

        if (static_cast<std::size_t>(idx) >= cfg.intents.size())
            cfg.intents.resize(static_cast<std::size_t>(idx) + 1);

        const std::string field = key.substr(underscore + 1);
        EnemyIntentConfig& intent = cfg.intents[static_cast<std::size_t>(idx)];
        if (field == "damage")      parseInt(val, intent.damage);
        else if (field == "hits")   parseInt(val, intent.hits);
        else if (field == "shield") parseInt(val, intent.shield);
        else if (field == "heal")   parseInt(val, intent.heal);
    }
}
} // namespace

// =========================================================================
// 1. BUILT-IN DEFAULTS (Fallback When No External INI Was Loaded)
// =========================================================================
void GameConfig::resetDefaults()
{
    combatCfg = CombatConfig{};
    scoringCfg = ScoringConfig{};

    katanaCfg = {"Katana", 60, 3, 15, 1, "katana.png"};
    synCfg    = {"Syn", 95, 4, 10, 1, "syn.png"};
    asgardCfg = {"Asgard", 105, 5, 5, 4, "asgard.png"};

    xenonPCfg = {
        "Xenon P", 58, 12, false, 100, "xenon_p.png",
        {
            {6, 2, 0, 0},
            {8, 1, 6, 0},
            {0, 0, 12, 0},
            {5, 3, 0, 0}
        }
    };

    xenonKCfg = {
        "Xenon K", 105, 5, false, 250, "xenon_k.png",
        {
            {14, 1, 0, 0},
            {0, 0, 16, 0},
            {12, 1, 10, 0},
            {11, 2, 0, 0}
        }
    };

    xenonICfg = {
        "Xenon I", 240, 0, true, 500, "xenon_i.png",
        {
            {12, 2, 0, 0},
            {16, 1, 16, 0},
            {0, 0, 22, 0},
            {14, 3, 0, 0},
            {0, 0, 18, 12}
        }
    };

    initialized = true;
}

void GameConfig::ensureInitialized()
{
    if (!initialized)
    {
        resetDefaults();
    }
}

// =========================================================================
// 2. PURE C++ INI PARSER (Reads assets/data/config.ini)
// =========================================================================
bool GameConfig::loadFromIni(const std::string& iniContent)
{
    resetDefaults();

    if (iniContent.empty())
    {
        return false;
    }

    std::istringstream stream(iniContent);
    std::string rawLine;
    std::string currentSection;
    int loadedKeys = 0;

    while (std::getline(stream, rawLine))
    {
        if (!rawLine.empty() && rawLine.back() == '\r')
        {
            rawLine.pop_back();
        }

        // Strip full-line or inline '#' / ';' comments
        const std::size_t hashPos = rawLine.find('#');
        if (hashPos != std::string::npos)
            rawLine.erase(hashPos);

        const std::size_t semiPos = rawLine.find(';');
        if (semiPos != std::string::npos)
            rawLine.erase(semiPos);

        const std::string line = trim(rawLine);
        if (line.empty())
        {
            continue;
        }

        // Section header: [SectionName]
        if (line.front() == '[' && line.back() == ']')
        {
            currentSection = trim(line.substr(1, line.size() - 2));
            continue;
        }

        // Key-value pair: key = value
        const std::size_t eqPos = line.find('=');
        if (eqPos == std::string::npos)
        {
            continue;
        }

        const std::string key = trim(line.substr(0, eqPos));
        const std::string val = trim(line.substr(eqPos + 1));
        if (key.empty())
        {
            continue;
        }

        if (currentSection == "Combat")
        {
            if (key == "hand_size")                         parseInt(val, combatCfg.handSize);
            else if (key == "max_hand_size")                parseInt(val, combatCfg.maxHandSize);
            else if (key == "max_sectors")                  parseInt(val, combatCfg.maxSectors);
            else if (key == "normal_encounter" || key == "normal_encounters_per_sector")
                parseInt(val, combatCfg.normalEncountersPerSector);
            else if (key == "evasion_cap")                  parseInt(val, combatCfg.evasionCap);
            else if (key == "point_defense_cap")            parseInt(val, combatCfg.pointDefenseCap);
            else if (key == "gatling_stacks_per_hit")       parseInt(val, combatCfg.gatlingStacksPerHit);
            else if (key == "gatling_barrage_cap")          parseInt(val, combatCfg.gatlingBarrageCap);
            else if (key == "lock_on_damage_per_stack")     parseInt(val, combatCfg.lockOnDamagePerStack);
            else if (key == "lock_on_decay_on_missile")     parseInt(val, combatCfg.lockOnDecayOnMissile);
            else if (key == "overload_beam_energy_penalty") parseInt(val, combatCfg.overloadBeamEnergyPenalty);
            else if (key == "encounter_repair_percent")     parseInt(val, combatCfg.encounterRepairPercent);
            else if (key == "sector_repair_percent")        parseInt(val, combatCfg.sectorRepairPercent);
        }
        else if (currentSection == "Scoring")
        {
            if (key == "hull_bonus_multiplier")             parseInt(val, scoringCfg.hullBonusMultiplier);
            else if (key == "turn_bonus_base_turns")        parseInt(val, scoringCfg.turnBonusBaseTurns);
            else if (key == "turn_bonus_per_turn")          parseInt(val, scoringCfg.turnBonusPerTurn);
        }
        else if (currentSection == "Ship.Katana")
        {
            applyPlayerKey(katanaCfg, key, val, "point_defense");
        }
        else if (currentSection == "Ship.Syn")
        {
            applyPlayerKey(synCfg, key, val, "gatling_barrage");
        }
        else if (currentSection == "Ship.Asgard")
        {
            applyPlayerKey(asgardCfg, key, val, "shield_boost");
        }
        else if (currentSection == "Enemy.XenonP")
        {
            applyEnemyKey(xenonPCfg, key, val);
        }
        else if (currentSection == "Enemy.XenonK")
        {
            applyEnemyKey(xenonKCfg, key, val);
        }
        else if (currentSection == "Enemy.XenonI")
        {
            applyEnemyKey(xenonICfg, key, val);
        }

        ++loadedKeys;
    }

    return loadedKeys > 0;
}

// =========================================================================
// 3. PUBLIC READ-ONLY ACCESSORS
// =========================================================================
const CombatConfig& GameConfig::combat()
{
    ensureInitialized();
    return combatCfg;
}

const ScoringConfig& GameConfig::scoring()
{
    ensureInitialized();
    return scoringCfg;
}

const PlayerShipConfig& GameConfig::katana()
{
    ensureInitialized();
    return katanaCfg;
}

const PlayerShipConfig& GameConfig::syn()
{
    ensureInitialized();
    return synCfg;
}

const PlayerShipConfig& GameConfig::asgard()
{
    ensureInitialized();
    return asgardCfg;
}

const EnemyShipConfig& GameConfig::xenonP()
{
    ensureInitialized();
    return xenonPCfg;
}

const EnemyShipConfig& GameConfig::xenonK()
{
    ensureInitialized();
    return xenonKCfg;
}

const EnemyShipConfig& GameConfig::xenonI()
{
    ensureInitialized();
    return xenonICfg;
}
