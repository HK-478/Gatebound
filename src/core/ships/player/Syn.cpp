//
// Created by Sharo on 24.12.2026.
//

#include "Syn.h"
#include "core/ships/Ship.h"
#include <string>

// =========================================================================
// 1. CONSTRUCTOR (Default ATF Syn Stats)
// =========================================================================
Syn::Syn() : Ship("Syn", 100, 10)
{
    setGatlingBarage(10);
}

// =========================================================================
// 2. TURN LIFECYCLE & DISPLAY HOOKS
// =========================================================================
void Syn::showShip()
{

}

void Syn::onTurnStart()
{

}

// =========================================================================
// 3. SPRITE RESOURCE IDENTIFIER
// =========================================================================
std::string Syn::getSpritePath() const
{
    return "syn.png";
}
