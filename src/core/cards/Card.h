//
// Created by Sharo on 27.12.2026.
//

#ifndef GATEBOUND_CARD_H
#define GATEBOUND_CARD_H

#include <string>

// =========================================================================
// 1. CARD CLASSIFICATION ENUMS (Type-Safe Versions of CSV String Tokens)
// =========================================================================
enum class CardType
{
    Attack,
    Defense,
    Utility,
    Special,
    Unknown
};

enum class WeaponClass
{
    None,
    Laser,
    PointDefense,
    Missile,
    Gatling,
    Beam
};

enum class SpecialEffect
{
    None,
    InterceptMissile,
    PointDefense,
    LockOn,
    PierceShield,
    GatlingStack,
    OverloadBeam,
    ShieldDamageBonus,
    ShieldBoost
};

// =========================================================================
// 2. CARD DATA STRUCT (Matches assets/data/cards.csv + Optional Exhaust Flag)
// =========================================================================
struct Card
{
    // =========================================================================
    // 2A. IDENTITY & CLASSIFICATION
    // =========================================================================
    std::string id;
    std::string shipSet;
    std::string name;
    std::string type;
    std::string weaponClass;

    // =========================================================================
    // 2B. COMBAT VALUES & RESOURCE COSTS
    // =========================================================================
    int energyCost = 0;
    int damage = 0;
    int hits = 0;
    int shield = 0;
    int evasion = 0;
    int hullRepair = 0;
    int energyGain = 0;
    int drawCards = 0;

    // =========================================================================
    // 2C. SPECIAL EFFECTS & UI PRESENTATION
    // =========================================================================
    std::string specialEffect = "NONE";
    int specialValue = 0;
    std::string sprite;
    std::string description;
    bool exhaust = false;

    // =========================================================================
    // 2D. VALIDITY & HELPER METHODS
    // =========================================================================
    bool isValid() const { return !id.empty(); }
    bool hasSpecialEffect() const { return getSpecialEffect() != SpecialEffect::None; }
    int getTotalDamage() const { return damage > 0 ? damage * (hits > 0 ? hits : 1) : 0; }

    CardType getCardType() const
    {
        if (type == "Attack")  return CardType::Attack;
        if (type == "Defense") return CardType::Defense;
        if (type == "Utility") return CardType::Utility;
        if (type == "Special") return CardType::Special;
        return CardType::Unknown;
    }

    WeaponClass getWeaponClass() const
    {
        if (weaponClass == "Laser")        return WeaponClass::Laser;
        if (weaponClass == "PointDefense") return WeaponClass::PointDefense;
        if (weaponClass == "Missile")      return WeaponClass::Missile;
        if (weaponClass == "Gatling")      return WeaponClass::Gatling;
        if (weaponClass == "Beam")         return WeaponClass::Beam;
        return WeaponClass::None;
    }

    SpecialEffect getSpecialEffect() const
    {
        if (specialEffect == "INTERCEPT_MISSILE")   return SpecialEffect::InterceptMissile;
        if (specialEffect == "POINT_DEFENSE")       return SpecialEffect::PointDefense;
        if (specialEffect == "LOCK_ON")             return SpecialEffect::LockOn;
        if (specialEffect == "PIERCE_SHIELD")       return SpecialEffect::PierceShield;
        if (specialEffect == "GATLING_STACK")       return SpecialEffect::GatlingStack;
        if (specialEffect == "OVERLOAD_BEAM")       return SpecialEffect::OverloadBeam;
        if (specialEffect == "SHIELD_DAMAGE_BONUS") return SpecialEffect::ShieldDamageBonus;
        if (specialEffect == "SHIELD_BOOST")        return SpecialEffect::ShieldBoost;
        return SpecialEffect::None;
    }
};

#endif //GATEBOUND_CARD_H
