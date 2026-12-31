//
// Created by Sharo on 28.12.2026.
//

#include "EnemyShip.h"
#include <algorithm>
#include <cmath>
#include <sstream>
#include <utility>

// =========================================================================
// 1. CONSTRUCTOR & ENCOUNTER SCALING
// =========================================================================
EnemyShip::EnemyShip(std::string name, int hull, int evasion, bool boss, int scoreValue)
    : Ship(std::move(name), hull, 3, evasion),
      boss(boss),
      scoreValue(scoreValue)
{
}

void EnemyShip::applyEncounterScaling(double hullMultiplier,
                                      int intentDamageBonus,
                                      bool asBoss,
                                      const std::string& nameOverride,
                                      int scoreBonus)
{
    if (hullMultiplier > 0.0)
    {
        const int scaledHull = std::max(1, static_cast<int>(std::lround(getMaxHull() * hullMultiplier)));
        setMaxHull(scaledHull);
        setHull(scaledHull);
    }

    damageBonus = intentDamageBonus;
    boss = asBoss;

    if (!nameOverride.empty())
    {
        setName(nameOverride);
    }

    if (scoreBonus != 0)
    {
        setScoreValue(std::max(10, getScoreValue() + scoreBonus));
    }

    // Rebuild opening intent label & values with the newly applied damage bonus
    chooseNextIntent();
}

// =========================================================================
// 2. INTENT LABEL BUILDER (Keeps HUD Text In Sync With config.ini Values)
// =========================================================================
EnemyIntent EnemyShip::makeIntent(IntentType type,
                                  const std::string& title,
                                  const EnemyIntentConfig& cfg) const
{
    const int scaledDamage = (cfg.damage > 0 && cfg.hits > 0)
        ? std::max(1, cfg.damage + damageBonus)
        : cfg.damage;

    std::ostringstream parts;
    bool hasPart = false;

    if (scaledDamage > 0 && cfg.hits > 0)
    {
        if (cfg.hits > 1)
            parts << scaledDamage << "x" << cfg.hits << " DMG";
        else
            parts << scaledDamage << " DMG";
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
    return EnemyIntent{type, scaledDamage, cfg.hits, cfg.shield, cfg.heal, std::move(label)};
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
EnemyActionReport EnemyShip::executeIntent(Ship& target, int blockedHits, int damageReductionPerHit)
{
    EnemyActionReport report;
    report.intent = currentIntent;

    if (currentIntent.shield > 0)
    {
        addShield(currentIntent.shield);
        report.shieldGained = currentIntent.shield;
    }

    if (currentIntent.heal > 0)
    {
        const int before = getHull();
        setHull(std::min(getMaxHull(), getHull() + currentIntent.heal));
        report.hullHealed = getHull() - before;
    }

    if (currentIntent.damage > 0 && currentIntent.hits > 0)
    {
        int remainingBlocks = std::max(0, blockedHits);
        for (int i = 0; i < currentIntent.hits; ++i)
        {
            if (remainingBlocks > 0)
            {
                --remainingBlocks;
                ++report.blockedHits;
                continue;
            }

            const int effectiveDamage = std::max(0, currentIntent.damage - std::max(0, damageReductionPerHit));
            if (effectiveDamage > 0)
            {
                const DamageResult hit = target.takeDamage(effectiveDamage);
                if (hit.dodged)
                {
                    ++report.hitsDodged;
                }
                else
                {
                    ++report.hitsLanded;
                    report.totalShieldAbsorbed += hit.shieldAbsorbed;
                    report.totalHullDamage += hit.hullDamage;
                }
            }
        }
    }

    ++turnCounter;
    chooseNextIntent();
    return report;
}
