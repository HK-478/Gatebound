//
// Created by Sharo on 28.12.2026.
//

#include "XenonK.h"

// =========================================================================
// 1. CONSTRUCTOR (Default Xenon K Destroyer Stats)
// =========================================================================
XenonK::XenonK() : EnemyShip("Xenon K", 95, 5, false)
{
    chooseNextIntent();
}

// =========================================================================
// 2. AI INTENT CYCLE (4-Turn Heavy Graviton & Shield Matrix Pattern)
// =========================================================================
void XenonK::chooseNextIntent()
{
    switch (getTurnCounter() % 4)
    {
        case 0:
            setIntent({IntentType::Attack, 12, 1, 0, 0, "Graviton Turret Volley (12 DMG)"});
            break;
        case 1:
            setIntent({IntentType::Defend, 0, 0, 14, 0, "Xenon Shield Matrix (+14 Shield)"});
            break;
        case 2:
            setIntent({IntentType::AttackAndDefend, 10, 1, 8, 0, "Broadside Assault (10 DMG / +8 Shield)"});
            break;
        default:
            setIntent({IntentType::HeavyAttack, 9, 2, 0, 0, "Heavy Graviton Barrage (9x2 DMG)"});
            break;
    }
}

// =========================================================================
// 3. SPRITE RESOURCE IDENTIFIER
// =========================================================================
std::string XenonK::getSpritePath() const
{
    return "xenon_k.png";
}
