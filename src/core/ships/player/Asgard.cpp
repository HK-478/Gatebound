//
// Created by Sharo on 24.12.2026.
//

#include "Asgard.h"
#include "core/ships/Ship.h"
#include <string>

// =========================================================================
// 1. CONSTRUCTOR (Default ATF Asgard Stats)
// =========================================================================
Asgard::Asgard() : Ship("Asgard", 130, 5)
{
    setShieldBoost(10);
}

// =========================================================================
// 2. TURN LIFECYCLE & DISPLAY HOOKS
// =========================================================================
void Asgard::showShip()
{

}

void Asgard::onTurnStart()
{

}

// =========================================================================
// 3. SPRITE RESOURCE IDENTIFIER
// =========================================================================
std::string Asgard::getSpritePath() const
{
    return "asgard.png";
}
