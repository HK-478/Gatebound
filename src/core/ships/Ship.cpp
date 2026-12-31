//
// Created by Sharo on 24.12.2026.
//

#include "Ship.h"
#include "core/config/GameConfig.h"
#include <algorithm>
#include <random>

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
    setMaxEnergy(0);
    setEvasion(0);
    setBaseEvasion(0);
}

Ship::Ship(std::string name, int hull, int energy, int evasion)
{
    setName(name);
    setHull(hull);
    setMaxHull(hull);
    setEnergy(energy);
    setMaxEnergy(energy);
    setEvasion(evasion);
    setBaseEvasion(evasion);
}

// =========================================================================
// 2. DAMAGE RESOLUTION (Percentage Evasion Roll, Shield Pierce & Shield/Hull)
// =========================================================================
DamageResult Ship::takeDamage(int damage, int shieldPiercePercent)
{
    DamageResult result;
    if (damage <= 0)
        return result;

    // 1. Percentage-based Evasion roll (clamped to configured evasion cap)
    const int effectiveEvasion = std::clamp(evasion, 0, GameConfig::combat().evasionCap);
    if (effectiveEvasion > 0)
    {
        static std::mt19937 rng(std::random_device{}());
        std::uniform_int_distribution<int> roll(0, 99);
        if (roll(rng) < effectiveEvasion)
        {
            result.dodged = true;
            return result;
        }
    }

    // 2. Split shield-piercing damage (direct to hull) and normal damage (shield absorbs first)
    const int pierce = std::clamp(shieldPiercePercent, 0, 100);
    const int piercingDmg = (damage * pierce) / 100;
    const int normalDmg = damage - piercingDmg;

    const int absorbed = std::min(normalDmg, shield);
    shield -= absorbed;

    const int incomingHullDmg = (normalDmg - absorbed) + piercingDmg;
    const int actualHullDmg = std::min(hull, incomingHullDmg);
    hull = std::max(0, hull - incomingHullDmg);

    result.shieldAbsorbed = absorbed;
    result.hullDamage = actualHullDmg;
    return result;
}
