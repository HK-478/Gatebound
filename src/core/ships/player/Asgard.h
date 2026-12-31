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
        // Decided that this is a shield boost that is applied at the start of round. (Passive)
        int shieldBoost;

    public:
        // =========================================================================
        // 2. CONSTRUCTOR & ACCESSORS
        // =========================================================================
        Asgard();

        void setShieldBoost(int value) {this->shieldBoost = value;};

        int getShieldBoost() const {return this->shieldBoost;};
        void addShieldBoost(int amount) {this->shieldBoost += amount;};

        // =========================================================================
        // 3. SHIP INTERFACE OVERRIDES
        // =========================================================================
        void onTurnStart() override;
        void resetCombatStats() override;
        std::string getSpritePath() const override;
};


#endif //GATEBOUND_ASGARD_H
