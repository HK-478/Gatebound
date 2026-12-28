//
// Created by Sharo on 24.12.2026.
//

#ifndef GATEBOUND_ASGARD_H
#define GATEBOUND_ASGARD_H

#include "core/ships/Ship.h"

// =========================================================================
// ASGARD CLASS (ATF XL-Class Battleship — Heavy Shields & Spinal Beam)
// =========================================================================
class Asgard : public Ship
{
    private:
        // =========================================================================
        // 1. SHIP-SPECIFIC ATTRIBUTES
        // =========================================================================
        int schieldBoost;

    public:
        // =========================================================================
        // 2. CONSTRUCTOR & ACCESSORS
        // =========================================================================
        Asgard();

        void setShieldBoost(int value) {this->schieldBoost = value;};

        int getShieldBoost() const {return this->schieldBoost;};

        // =========================================================================
        // 3. SHIP INTERFACE OVERRIDES
        // =========================================================================
        void showShip() override;
        void onTurnStart() override;
        std::string getSpritePath() const override;
};


#endif //GATEBOUND_ASGARD_H
