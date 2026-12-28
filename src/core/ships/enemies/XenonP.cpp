//
// Created by Sharo on 28.12.2026.
//

#include "XenonP.h"

// =========================================================================
// 1. CONSTRUCTOR (Default Xenon P Corvette Stats)
// =========================================================================
XenonP::XenonP() : EnemyShip("Xenon P", 55, 15, false)
{
    chooseNextIntent();
}

// =========================================================================
// 2. AI INTENT CYCLE (4-Turn Fast Strike & Shield Pattern)
// =========================================================================
void XenonP::chooseNextIntent()
{
    switch (getTurnCounter() % 4)
    {
        case 0:
            setIntent({IntentType::Attack, 5, 2, 0, 0, "Pulse Burst (5x2 DMG)"});
            break;
        case 1:
            setIntent({IntentType::AttackAndDefend, 7, 1, 6, 0, "Flanking Strike (7 DMG / +6 Shield)"});
            break;
        case 2:
            setIntent({IntentType::Defend, 0, 0, 10, 0, "Subroutine Shield (+10 Shield)"});
            break;
        default:
            setIntent({IntentType::HeavyAttack, 4, 3, 0, 0, "Overclocked Salvo (4x3 DMG)"});
            break;
    }
}

// =========================================================================
// 3. SPRITE RESOURCE IDENTIFIER
// =========================================================================
std::string XenonP::getSpritePath() const
{
    return "xenon_p.png";
}
