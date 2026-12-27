//
// Created by Sharo on 24.12.2026.
//

#include "Syn.h"
#include "Ship.h"
#include <string>

Syn::Syn() : Ship("Syn", 100, 10)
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