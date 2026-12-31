//
// Created by Sharo on 28.12.2026.
//

#include "EnemyShip.h"
#include <algorithm>
#include <sstream>
#include <utility>

// =========================================================================
// 1. CONSTRUCTOR
// =========================================================================
EnemyShip::EnemyShip(std::string name, int hull, int evasion, bool boss, int scoreValue)
    : Ship(std::move(name), hull, 3, evasion),
      boss(boss),
      baseEvasion(evasion),
      scoreValue(scoreValue)
{
}

// =========================================================================
// 2. INTENT LABEL BUILDER (Keeps HUD Text In Sync With config.ini Values)
// =========================================================================
EnemyIntent EnemyShip::makeIntent(IntentType type,
                                  const std::string& title,
                                  const EnemyIntentConfig& cfg)
{
    std::ostringstream parts;
    bool hasPart = false;

    if (cfg.damage > 0 && cfg.hits > 0)
    {
        if (cfg.hits > 1)
            parts << cfg.damage << "x" << cfg.hits << " DMG";
        else
            parts << cfg.damage << " DMG";
        hasPart = true;
    }

    if (cfg.shield > 0)
    {
        if (hasPart) parts << " / ";
        parts << "+" << cfg.shield << " Shield";
        hasPart = true;
    }

    if (cfg.heal > 0)
    {
        if (hasPart) parts << " / ";
        parts << "+" << cfg.heal << " Hull";
        hasPart = true;
    }

    std::string label = hasPart ? (title + " (" + parts.str() + ")") : title;
    return EnemyIntent{type, cfg.damage, cfg.hits, cfg.shield, cfg.heal, std::move(label)};
}

// =========================================================================
// 3. TURN START RESET
// =========================================================================
void EnemyShip::onTurnStart()
{
    setShield(0);
}

// =========================================================================
// 4. INTENT EXECUTION (Apply Shield, Heal, Multi-Hit Damage & Advance Turn)
// =========================================================================
void EnemyShip::executeIntent(Ship& target, int blockedHits, int damageReductionPerHit)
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
        int remainingBlocks = std::max(0, blockedHits);
        for (int i = 0; i < currentIntent.hits; ++i)
        {
            if (remainingBlocks > 0)
            {
                --remainingBlocks;
                continue;
            }

            int effectiveDamage = std::max(0, currentIntent.damage - std::max(0, damageReductionPerHit));
            if (effectiveDamage > 0)
            {
                target.takeDamage(effectiveDamage);
            }
        }
    }

    ++turnCounter;
    chooseNextIntent();
}
