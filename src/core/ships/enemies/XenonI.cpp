//
// Created by Sharo on 28.12.2026.
//

#include "XenonI.h"

// =========================================================================
// 1. CONSTRUCTOR (Default Xenon I Boss Battleship Stats)
// =========================================================================
XenonI::XenonI() : EnemyShip("Xenon I", 175, 0, true)
{
    chooseNextIntent();
}

// =========================================================================
// 2. BOSS AI INTENT CYCLE (5-Turn Escalation with Telegraphed Super-Salvo)
// =========================================================================
void XenonI::chooseNextIntent()
{
    switch (getTurnCounter() % 5)
    {
        case 0:
            setIntent({IntentType::Attack, 8, 2, 0, 0, "Graviton Twin Salvo (8x2 DMG)"});
            break;
        case 1:
            setIntent({IntentType::AttackAndDefend, 12, 1, 14, 0, "Aegis Matrix & Barrage (12 DMG / +14 Shield)"});
            break;
        case 2:
            setIntent({IntentType::Charge, 0, 0, 18, 0, "Charging Graviton Core (+18 Shield)"});
            break;
        case 3:
            setIntent({IntentType::HeavyAttack, 10, 3, 0, 0, "Obliteration Barrage (10x3 DMG)"});
            break;
        default:
            setIntent({IntentType::Defend, 0, 0, 16, 8, "Repair Subroutines (+16 Shield / +8 Hull)"});
            break;
    }
}

// =========================================================================
// 3. SPRITE RESOURCE IDENTIFIER
// =========================================================================
std::string XenonI::getSpritePath() const
{
    return "xenon_i.png";
}
