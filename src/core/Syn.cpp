//
// Created by Sharo on 24.12.2026.
//

#include "Syn.h"
#include "Ship.h"
#include <string>

Syn::Syn() : Ship()
{
    setGatlingBarage(10);
}

Syn::Syn(std::string name, int hull, int evasion) : Ship(name, hull,  evasion)
{
    setGatlingBarage(10);
}

void Syn::showShip()
{

}

void Syn::onTurnStart()
{

}

std::string Syn::getSpritePath() const
{
    return "syn.png";
}