//
// Created by Sharo on 24.12.2026.
//

#include "Katana.h"
#include "core/config/GameConfig.h"
#include "core/ships/Ship.h"
#include <string>

// =========================================================================
// 1. CONSTRUCTOR (Loads Terran Katana Stats from assets/data/config.ini)
// =========================================================================
Katana::Katana()
    : Ship(GameConfig::katana().name,
           GameConfig::katana().hull,
           GameConfig::katana().energy,
           GameConfig::katana().evasion)
{
    setPointDefence(GameConfig::katana().specialValue);
}

// =========================================================================
// 2. TURN LIFECYCLE & COMBAT RESET
// =========================================================================
void Katana::onTurnStart()
{
    setEnergy(GameConfig::katana().energy);
    setShield(0);
    setEvasion(getBaseEvasion());
}

void Katana::resetCombatStats()
{
    setEvasion(getBaseEvasion());
    setShield(0);
    setPointDefence(GameConfig::katana().specialValue);
}

// =========================================================================
// 3. SPRITE RESOURCE IDENTIFIER
// =========================================================================
std::string Katana::getSpritePath() const
{
    return GameConfig::katana().sprite;
}
