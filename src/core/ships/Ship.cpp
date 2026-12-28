//
// Created by Sharo on 24.12.2026.
//

#include "Ship.h"
#include <algorithm>

// =========================================================================
// 1. CONSTRUCTORS
// =========================================================================
Ship::Ship()
{
    setName("");
    setHull(0);
    setShield(0);
    setEnergy(0);
    setEvasion(0);
}

Ship::Ship(std::string name, int hull, int evasion)
{
    setName(name);
    setHull(hull);
    setMaxHull(hull);
    setEvasion(evasion);
}

// =========================================================================
// 2. DAMAGE RESOLUTION (Shield Absorbs First, Remainder Hits Hull)
// =========================================================================
void Ship::takeDamage(int damage)
{
    int absorbed = std::min(damage, shield);
    shield -= absorbed;
    hull = std::max(0, hull - (damage - absorbed));
}
