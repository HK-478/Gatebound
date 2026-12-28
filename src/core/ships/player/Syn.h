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
        int gatlingBarage;

    public:
        // =========================================================================
        // 2. CONSTRUCTOR & ACCESSORS
        // =========================================================================
        Syn();

        void setGatlingBarage(int value) {this->gatlingBarage = value;};

        int getGatlingBarage() {return this->gatlingBarage;};

        // =========================================================================
        // 3. SHIP INTERFACE OVERRIDES
        // =========================================================================
        void showShip() override;
        void onTurnStart() override;
        std::string getSpritePath() const override;

};


#endif //GATEBOUND_SYN_H
