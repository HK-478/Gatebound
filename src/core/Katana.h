//
// Created by Sharo on 24.12.2026.
//

#ifndef GATEBOUND_KATANA_H
#define GATEBOUND_KATANA_H

#include "Ship.h"


class Katana : public Ship
{
    private:
        int poinDefence;

    public:
        Katana();
        Katana(std::string name, int hull, int evasion);

        void setPoinDefence(int value) {this->poinDefence = value;};

        int getPoinDefence() {return this->poinDefence;};

        void showShip() override;
        void onTurnStart() override;
        std::string getSpritePath() const override;


};


#endif //GATEBOUND_KATANA_H