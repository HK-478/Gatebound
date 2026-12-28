//
// Created by Sharo on 24.12.2026.
//

#include "Katana.h"
#include "core/ships/Ship.h"
#include <string>

// =========================================================================
// 1. CONSTRUCTOR (Default Terran Katana Stats)
// =========================================================================
Katana::Katana() : Ship("Katana", 75, 20)
{
    setPoinDefence(10);
}

// =========================================================================
// 2. TURN LIFECYCLE & DISPLAY HOOKS
// =========================================================================
void Katana::showShip()
{

}

void Katana::onTurnStart()
{

}

// =========================================================================
// 3. SPRITE RESOURCE IDENTIFIER
// =========================================================================
std::string Katana::getSpritePath() const
{
    return "katana.png";
}
