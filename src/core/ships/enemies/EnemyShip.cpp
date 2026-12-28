//
// Created by Sharo on 28.12.2026.
//

#include "EnemyShip.h"
#include <algorithm>
#include <utility>

// =========================================================================
// 1. CONSTRUCTOR
// =========================================================================
EnemyShip::EnemyShip(std::string name, int hull, int evasion, bool boss)
    : Ship(std::move(name), hull, evasion), boss(boss)
{
}

// =========================================================================
// 2. DISPLAY & TURN START RESET
// =========================================================================
void EnemyShip::showShip()
{
}

void EnemyShip::onTurnStart()
{
    setShield(0);
}

// =========================================================================
// 3. INTENT EXECUTION (Apply Shield, Heal, Multi-Hit Damage & Advance Turn)
// =========================================================================
void EnemyShip::executeIntent(Ship& target)
{
    if (currentIntent.shield > 0)
    {
        addShield(currentIntent.shield);
    }

    if (currentIntent.heal > 0)
    {
        setHull(std::min(getMaxHull(), getHull() + currentIntent.heal));
    }

    if (currentIntent.damage > 0 && currentIntent.hits > 0)
    {
        for (int i = 0; i < currentIntent.hits; ++i)
        {
            target.takeDamage(currentIntent.damage);
        }
    }

    ++turnCounter;
    chooseNextIntent();
}
