//
// Created by Sharo on 28.12.2026.
//

#ifndef GATEBOUND_XENONI_H
#define GATEBOUND_XENONI_H

#include "EnemyShip.h"

// =========================================================================
// XENON I CLASS (Boss Enemy — Colossal XL-Class Xenon Battleship)
// =========================================================================
class XenonI : public EnemyShip
{
    public:
        // =========================================================================
        // 1. CONSTRUCTOR & BOSS OVERRIDES
        // =========================================================================
        XenonI();

        void chooseNextIntent() override;
        std::string getSpritePath() const override;
};

#endif //GATEBOUND_XENONI_H
