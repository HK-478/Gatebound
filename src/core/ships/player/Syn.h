//
// Created by Sharo on 24.12.2026.
//

#ifndef GATEBOUND_SYN_H
#define GATEBOUND_SYN_H

#include "core/ships/Ship.h"

// =========================================================================
// SYN CLASS (ATF L-Class Destroyer — Multi-Hit Gatling Barrage)
// =========================================================================
class Syn : public Ship
{
    private:
        // =========================================================================
        // 1. SHIP-SPECIFIC ATTRIBUTES
        // =========================================================================
        int gatlingBarrage;

    public:
        // =========================================================================
        // 2. CONSTRUCTOR & ACCESSORS
        // =========================================================================
        Syn();

        void setGatlingBarrage(int value);

        int getGatlingBarrage() const {return this->gatlingBarrage;};
        void addGatlingStacks(int amount);

        // Every N Gatling Barrage stacks grants +1 bonus hit on Gatling cards
        int getBonusGatlingHits() const;

        // =========================================================================
        // 3. SHIP INTERFACE OVERRIDES
        // =========================================================================
        void onTurnStart() override;
        void resetCombatStats() override;
        std::string getSpritePath() const override;

};


#endif //GATEBOUND_SYN_H
