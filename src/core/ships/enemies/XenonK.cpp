//
// Created by Sharo on 28.12.2026.
//

#include "XenonK.h"
#include "core/config/GameConfig.h"

// =========================================================================
// 1. CONSTRUCTOR (Loads Xenon K Stats from assets/data/config.ini)
// =========================================================================
XenonK::XenonK()
    : EnemyShip(GameConfig::xenonK().name,
                GameConfig::xenonK().hull,
                GameConfig::xenonK().evasion,
                GameConfig::xenonK().boss,
                GameConfig::xenonK().score)
{
    chooseNextIntent();
}

// =========================================================================
// 2. AI INTENT CYCLE (4-Turn Heavy Graviton & Shield Pattern from config.ini)
// =========================================================================
void XenonK::chooseNextIntent()
{
    const auto& intents = GameConfig::xenonK().intents;
    const auto getCfg = [&](std::size_t idx, EnemyIntentConfig fallback) -> EnemyIntentConfig
    {
        return idx < intents.size() ? intents[idx] : fallback;
    };

    switch (getTurnCounter() % 4)
    {
        case 0:
            setIntent(makeIntent(IntentType::Attack, "Graviton Turret Volley", getCfg(0, {12, 1, 0, 0})));
            break;
        case 1:
            setIntent(makeIntent(IntentType::Defend, "Xenon Shield Matrix", getCfg(1, {0, 0, 14, 0})));
            break;
        case 2:
            setIntent(makeIntent(IntentType::AttackAndDefend, "Broadside Assault", getCfg(2, {10, 1, 8, 0})));
            break;
        default:
            setIntent(makeIntent(IntentType::HeavyAttack, "Heavy Graviton Barrage", getCfg(3, {9, 2, 0, 0})));
            break;
    }
}

// =========================================================================
// 3. SPRITE RESOURCE IDENTIFIER
// =========================================================================
std::string XenonK::getSpritePath() const
{
    return GameConfig::xenonK().sprite;
}
