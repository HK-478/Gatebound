//
// Created by Sharo on 24.12.2026.
//

#include "Syn.h"
#include "core/config/GameConfig.h"
#include "core/ships/Ship.h"
#include <algorithm>
#include <string>

// =========================================================================
// 1. CONSTRUCTOR (Loads ATF Syn Stats from assets/data/config.ini)
// =========================================================================
Syn::Syn()
    : Ship(GameConfig::syn().name,
           GameConfig::syn().hull,
           GameConfig::syn().energy,
           GameConfig::syn().evasion)
{
    setGatlingBarrage(GameConfig::syn().specialValue);
}

// =========================================================================
// 2. GATLING BARRAGE (Bonus Hits per Configured Stack Threshold)
// =========================================================================
void Syn::setGatlingBarrage(int value)
{
    this->gatlingBarrage = std::clamp(value, 0, GameConfig::combat().gatlingBarrageCap);
}

void Syn::addGatlingStacks(int amount)
{
    setGatlingBarrage(this->gatlingBarrage + amount);
}

int Syn::getBonusGatlingHits() const
{
    const int stacksPerHit = std::max(1, GameConfig::combat().gatlingStacksPerHit);
    return std::max(0, this->gatlingBarrage) / stacksPerHit;
}

// =========================================================================
// 3. TURN LIFECYCLE & COMBAT RESET
// =========================================================================
void Syn::onTurnStart()
{
    setEnergy(getMaxEnergy());
    setShield(0);
    setEvasion(getBaseEvasion());
}

void Syn::resetCombatStats()
{
    setEvasion(getBaseEvasion());
    setShield(0);
    setGatlingBarrage(GameConfig::syn().specialValue);
}

// =========================================================================
// 4. SPRITE RESOURCE IDENTIFIER
// =========================================================================
std::string Syn::getSpritePath() const
{
    return GameConfig::syn().sprite;
}
