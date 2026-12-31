//
// Created by Sharo on 24.12.2026.
//

#include "Katana.h"
#include "core/config/GameConfig.h"
#include "core/ships/Ship.h"
#include <algorithm>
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
// 2. POINT DEFENSE (Clamped Flat Damage Reduction per Incoming Hit)
// =========================================================================
void Katana::setPointDefence(int value)
{
    this->pointDefence = std::clamp(value, 0, GameConfig::combat().pointDefenseCap);
}

void Katana::addPointDefence(int amount)
{
    setPointDefence(this->pointDefence + amount);
}

int Katana::reduceIncomingHit(int incomingHit) const
{
    return std::max(0, incomingHit - std::max(0, this->pointDefence));
}

// =========================================================================
// 3. TURN LIFECYCLE & COMBAT RESET
// =========================================================================
void Katana::onTurnStart()
{
    setEnergy(getMaxEnergy());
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
// 4. SPRITE RESOURCE IDENTIFIER
// =========================================================================
std::string Katana::getSpritePath() const
{
    return GameConfig::katana().sprite;
}
