//
// Created by Sharo on 28.12.2026.
//

#include "XenonP.h"
#include "core/config/GameConfig.h"

// =========================================================================
// 1. CONSTRUCTOR (Loads Xenon P Stats from assets/data/config.ini)
// =========================================================================
XenonP::XenonP()
    : EnemyShip(GameConfig::xenonP().name,
                GameConfig::xenonP().hull,
                GameConfig::xenonP().evasion,
                GameConfig::xenonP().boss,
                GameConfig::xenonP().score)
{
    chooseNextIntent();
}

// =========================================================================
// 2. AI INTENT CYCLE (4-Turn Fast Strike & Shield Pattern from config.ini)
// =========================================================================
void XenonP::chooseNextIntent()
{
    const auto& intents = GameConfig::xenonP().intents;
    const auto getCfg = [&](std::size_t idx, EnemyIntentConfig fallback) -> EnemyIntentConfig
    {
        return idx < intents.size() ? intents[idx] : fallback;
    };

    switch (getTurnCounter() % 4)
    {
        case 0:
            setIntent(makeIntent(IntentType::Attack, "Pulse Burst", getCfg(0, {5, 2, 0, 0})));
            break;
        case 1:
            setIntent(makeIntent(IntentType::AttackAndDefend, "Flanking Strike", getCfg(1, {7, 1, 6, 0})));
            break;
        case 2:
            setIntent(makeIntent(IntentType::Defend, "Subroutine Shield", getCfg(2, {0, 0, 10, 0})));
            break;
        default:
            setIntent(makeIntent(IntentType::HeavyAttack, "Overclocked Salvo", getCfg(3, {4, 3, 0, 0})));
            break;
    }
}

// =========================================================================
// 3. SPRITE RESOURCE IDENTIFIER
// =========================================================================
std::string XenonP::getSpritePath() const
{
    return GameConfig::xenonP().sprite;
}
