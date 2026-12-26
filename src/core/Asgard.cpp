//
// Created by Sharo on 24.12.2026.
//

#include "Asgard.h"
#include "Ship.h"
#include <string>

Asgard::Asgard() : Ship()
{
    setShieldBoost(10);
}

Asgard::Asgard(std::string name, int hull, int evasion) : Ship(name, hull, evasion)
{
    setShieldBoost(10);
}

void Asgard::showShip()
{

}

void Asgard::onTurnStart()
{

}

std::string Asgard::getSpritePath() const
{
    return "asgard.png";
}