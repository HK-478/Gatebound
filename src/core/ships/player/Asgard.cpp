//
// Created by Sharo on 24.12.2026.
//

#include "Asgard.h"
#include "core/config/GameConfig.h"
#include "core/ships/Ship.h"
#include <string>

// =========================================================================
// 1. CONSTRUCTOR (Loads ATF Asgard Stats from assets/data/config.ini)
// =========================================================================
Asgard::Asgard()
    : Ship(GameConfig::asgard().name,
           GameConfig::asgard().hull,
           GameConfig::asgard().energy,
           GameConfig::asgard().evasion)
{
    setShieldBoost(GameConfig::asgard().specialValue);
}

// =========================================================================
// 2. TURN LIFECYCLE & COMBAT RESET
// =========================================================================
void Asgard::onTurnStart()
{
    setEnergy(GameConfig::asgard().energy);
    setShield(getShieldBoost());
    setEvasion(getBaseEvasion());
}

void Asgard::resetCombatStats()
{
    setEvasion(getBaseEvasion());
    setShield(0);
    setShieldBoost(GameConfig::asgard().specialValue);
}

// =========================================================================
// 3. SPRITE RESOURCE IDENTIFIER
// =========================================================================
std::string Asgard::getSpritePath() const
{
    return GameConfig::asgard().sprite;
}
