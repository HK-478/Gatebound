//
// Created by Sharo on 28.12.2026.
//

#include "XenonI.h"
#include "core/config/GameConfig.h"

// =========================================================================
// 1. CONSTRUCTOR (Loads Xenon I Boss Stats from assets/data/config.ini)
// =========================================================================
XenonI::XenonI()
    : EnemyShip(GameConfig::xenonI().name,
                GameConfig::xenonI().hull,
                GameConfig::xenonI().evasion,
                GameConfig::xenonI().boss,
                GameConfig::xenonI().score)
{
    chooseNextIntent();
}

// =========================================================================
// 2. BOSS AI INTENT CYCLE (5-Turn Escalation Pattern from config.ini)
// =========================================================================
void XenonI::chooseNextIntent()
{
    const auto& intents = GameConfig::xenonI().intents;
    const auto getCfg = [&](std::size_t idx, EnemyIntentConfig fallback) -> EnemyIntentConfig
    {
        return idx < intents.size() ? intents[idx] : fallback;
    };

    switch (getTurnCounter() % 5)
    {
        case 0:
            setIntent(makeIntent(IntentType::Attack, "Graviton Twin Salvo", getCfg(0, {8, 2, 0, 0})));
            break;
        case 1:
            setIntent(makeIntent(IntentType::AttackAndDefend, "Aegis Matrix & Barrage", getCfg(1, {12, 1, 14, 0})));
            break;
        case 2:
            setIntent(makeIntent(IntentType::Charge, "Charging Graviton Core", getCfg(2, {0, 0, 18, 0})));
            break;
        case 3:
            setIntent(makeIntent(IntentType::HeavyAttack, "Obliteration Barrage", getCfg(3, {10, 3, 0, 0})));
            break;
        default:
            setIntent(makeIntent(IntentType::Defend, "Repair Subroutines", getCfg(4, {0, 0, 16, 8})));
            break;
    }
}

// =========================================================================
// 3. SPRITE RESOURCE IDENTIFIER
// =========================================================================
std::string XenonI::getSpritePath() const
{
    return GameConfig::xenonI().sprite;
}
