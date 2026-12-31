//
// Created by Sharo on 24.12.2026.
//

#ifndef GATEBOUND_KATANA_H
#define GATEBOUND_KATANA_H

#include "core/ships/Ship.h"

// =========================================================================
// KATANA CLASS (Terran M-Class Corvette — High Evasion & Point Defense)
// =========================================================================
class Katana : public Ship
{
    private:
        // =========================================================================
        // 1. SHIP-SPECIFIC ATTRIBUTES
        // =========================================================================
        int pointDefence;

    public:
        // =========================================================================
        // 2. CONSTRUCTOR & ACCESSORS
        // =========================================================================
        Katana();

        void setPointDefence(int value) {this->pointDefence = value;};

        int getPointDefence() const {return this->pointDefence;};

        void addPointDefence(int amount) {this->pointDefence += amount;};
        int reduceIncomingHit(int incomingHit) const {return incomingHit - this->pointDefence;};

        // =========================================================================
        // 3. SHIP INTERFACE OVERRIDES
        // =========================================================================
        void onTurnStart() override;
        void resetCombatStats() override;
        std::string getSpritePath() const override;

};


#endif //GATEBOUND_KATANA_H
