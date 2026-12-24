//
// Created by Sharo on 24.12.2026.
//

#ifndef GATEBOUND_SYN_H
#define GATEBOUND_SYN_H

#include "Ship.h"


class Syn : public Ship
{
    private:
        int gatlingBarage;


    public:
        Syn();
        Syn(std::string name, int hull, int evasion);

        void setGatlingBarage(int value) {this->gatlingBarage = value;};

        int getGatlingBarage() {return this->gatlingBarage;};

        void showShip() override;
        void onTurnStart() override;
        std::string getSpritePath() const override;

};


#endif //GATEBOUND_SYN_H