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
    setMaxHull(0);
    setShield(0);
    setEnergy(0);
    setEvasion(0);
    setBaseEvasion(0);
}

Ship::Ship(std::string name, int hull, int energy, int evasion)
{
    setName(name);
    setHull(hull);
    setMaxHull(hull);
    setEnergy(energy);
    setEvasion(evasion);
    setBaseEvasion(evasion);
}

// =========================================================================
// 2. DAMAGE RESOLUTION (Shield Absorbs First, Remainder Hits Hull)
// =========================================================================
void Ship::takeDamage(int damage)
{
    if (damage <= 0)
        return;
    // TODO: Add evasion roll check (capped, e.g. max 60-75%) so evasion actually
    //       dodges incoming hits.
    // TODO: Add optional shieldPiercePercent parameter (e.g. 50% for SYN_04, 100% for KAT_09)
    //       so piercing attacks bypass part or all of the target's shield.
    int absorbed = std::min(damage, shield);
    shield -= absorbed;
    hull = std::max(0, hull - (damage - absorbed));
}
