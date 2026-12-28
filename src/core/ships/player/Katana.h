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
        int poinDefence;

    public:
        // =========================================================================
        // 2. CONSTRUCTOR & ACCESSORS
        // =========================================================================
        Katana();

        void setPoinDefence(int value) {this->poinDefence = value;};

        int getPoinDefence() {return this->poinDefence;};

        // =========================================================================
        // 3. SHIP INTERFACE OVERRIDES
        // =========================================================================
        void showShip() override;
        void onTurnStart() override;
        std::string getSpritePath() const override;

};


#endif //GATEBOUND_KATANA_H
