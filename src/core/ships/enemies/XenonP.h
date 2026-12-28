//
// Created by Sharo on 28.12.2026.
//

#ifndef GATEBOUND_XENONP_H
#define GATEBOUND_XENONP_H

#include "EnemyShip.h"

// =========================================================================
// XENON P CLASS (Normal Enemy — Agile M-Class Xenon Corvette)
// =========================================================================
class XenonP : public EnemyShip
{
    public:
        // =========================================================================
        // 1. CONSTRUCTOR & ENEMY OVERRIDES
        // =========================================================================
        XenonP();

        void chooseNextIntent() override;
        std::string getSpritePath() const override;
};

#endif //GATEBOUND_XENONP_H
