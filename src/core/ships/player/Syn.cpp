//
// Created by Sharo on 24.12.2026.
//

#include "Syn.h"
#include "core/config/GameConfig.h"
#include "core/ships/Ship.h"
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
// 2. TURN LIFECYCLE & COMBAT RESET
// =========================================================================
void Syn::onTurnStart()
{
    setEnergy(GameConfig::syn().energy);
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
// 3. SPRITE RESOURCE IDENTIFIER
// =========================================================================
std::string Syn::getSpritePath() const
{
    return GameConfig::syn().sprite;
}
