//
// Created by Sharo on 24.12.2026.
//

#ifndef GATEBOUND_ASGARD_H
#define GATEBOUND_ASGARD_H

#include "Ship.h"


class Asgard : public Ship
{
    private:
        int schieldBoost;

    public:
        Asgard();
        Asgard(std::string name, int hull, int evasion);

        void setShieldBoost(int value) {this->schieldBoost = value;};

        int getShieldBoost() const {return this->schieldBoost;};

        void showShip() override;
        void onTurnStart() override;
        std::string getSpritePath() const override;
};


#endif //GATEBOUND_ASGARD_H