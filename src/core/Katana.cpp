//
// Created by Sharo on 24.12.2026.
//

#include "Katana.h"
#include "Ship.h"
#include <string>

Katana::Katana() : Ship("Katana", 75, 20)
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