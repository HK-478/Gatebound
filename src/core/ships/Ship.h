//
// Created by Sharo on 24.12.2026.
//

#ifndef GATEBOUND_SHIP_H
#define GATEBOUND_SHIP_H

#include <string>

// =========================================================================
// SHIP BASE CLASS (Abstract Base for All Player & Enemy Vessels)
// =========================================================================
class Ship
{
    private:
        // =========================================================================
        // 1. CORE SHIP ATTRIBUTES (Identity, Integrity & Combat Stats)
        // =========================================================================
        std::string name;
        int hull;
        int maxHull;
        int shield = 0;
        int energy = 3;
        int evasion;

    public:
        // =========================================================================
        // 2. CONSTRUCTORS & DESTRUCTOR
        // =========================================================================
        Ship();
        Ship(std::string name, int hull, int evasion);

        virtual ~Ship() = default;

        // =========================================================================
        // 3. SETTERS & GETTERS
        // =========================================================================
        void setName(std::string value) {this->name = value;};
        void setHull(int value) {this->hull = value;};
        void setMaxHull(int value) {this->maxHull = value;};
        void setShield(int value) {this->shield = value;};
        void setEnergy(int value) {this->energy = value;};
        void setEvasion(int value) {this->evasion = value;};

        std::string getName() const { return name;};
        int getHull() const { return hull;};
        int getMaxHull() const { return maxHull;};
        int getShield() const { return shield;};
        int getEnergy() const { return energy;};
        int getEvasion() const { return evasion;};

        // =========================================================================
        // 4. COMBAT ACTIONS & STATUS HELPERS
        // =========================================================================
        void takeDamage(int damage);
        bool isAlive() const { return hull > 0;};
        void addShield(int value) {this->shield += value;};
        void heal(int value) {this->hull += value;};

        // =========================================================================
        // 5. POLYMORPHIC SHIP INTERFACE (Implemented by Subclasses)
        // =========================================================================
        virtual void showShip() = 0;
        virtual void onTurnStart() = 0;
        virtual std::string getSpritePath() const = 0;

};


#endif //GATEBOUND_SHIP_H
