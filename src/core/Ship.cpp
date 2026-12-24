//
// Created by Sharo on 24.12.2026.
//

#include "Ship.h"

Ship::Ship()
{
    setName("");
    setHull(0);
    setShield(0);
    setEnergy(0);
}

Ship::Ship(std::string name, int hull, int shield, int energy)
{
    setName(name);
    setHull(hull);
    setShield(shield);
    setEnergy(energy);
}

void Ship::takeDamage(int damage)
{
    int absorbed = std::min(damage, shield);
    shield -= absorbed;
    hull = std::max(0, hull - ( damage - absorbed));
}