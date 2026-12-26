//
// Created by Sharo on 24.12.2026.
//

#include "Katana.h"
#include "Ship.h"
#include <string>

Katana::Katana() : Ship()
{
    setPoinDefence(10);
}

Katana::Katana(std::string name, int hull, int evasion) : Ship(name, hull, evasion)
{
    setPoinDefence(10);
}

void Katana::showShip()
{


}

void Katana::onTurnStart()
{

}

std::string Katana::getSpritePath() const
{
    return "katana.png";
}