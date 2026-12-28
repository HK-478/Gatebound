//
// Created by Sharo on 28.12.2026.
//

#ifndef GATEBOUND_XENONK_H
#define GATEBOUND_XENONK_H

#include "EnemyShip.h"

// =========================================================================
// XENON K CLASS (Normal Enemy — Heavy XL-Class Xenon Destroyer)
// =========================================================================
class XenonK : public EnemyShip
{
    public:
        // =========================================================================
        // 1. CONSTRUCTOR & ENEMY OVERRIDES
        // =========================================================================
        XenonK();

        void chooseNextIntent() override;
        std::string getSpritePath() const override;
};

#endif //GATEBOUND_XENONK_H
