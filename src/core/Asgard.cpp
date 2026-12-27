//
// Created by Sharo on 24.12.2026.
//

#include "Asgard.h"
#include "Ship.h"
#include <string>

Asgard::Asgard() : Ship("Asgard", 130, 5)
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