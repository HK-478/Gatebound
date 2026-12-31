//
// Created by Sharo on 24.12.2026.
//

#ifndef GATEBOUND_SHIP_H
#define GATEBOUND_SHIP_H

#include <string>

// =========================================================================
// 0. DAMAGE RESULT PAYLOAD (Returned by Ship::takeDamage for Combat & UI)
// =========================================================================
struct DamageResult
{
    bool dodged = false;
    int shieldAbsorbed = 0;
    int hullDamage = 0;

    int totalDamage() const { return shieldAbsorbed + hullDamage; }
};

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
        int energy;
        int maxEnergy;
        int evasion = 0;
        int baseEvasion = 0;

    public:
        // =========================================================================
        // 2. CONSTRUCTORS & DESTRUCTOR
        // =========================================================================
        Ship();
        Ship(std::string name, int hull, int energy, int evasion);

        virtual ~Ship() = default;

        // =========================================================================
        // 3. SETTERS & GETTERS
        // =========================================================================
        void setName(std::string value) {this->name = value;};
        void setHull(int value) {this->hull = value;};
        void setMaxHull(int value) {this->maxHull = value;};
        void setShield(int value) {this->shield = value;};
        void setEnergy(int value) {this->energy = value;};
        void setMaxEnergy(int value) {this->maxEnergy = value;};
        void setEvasion(int value) {this->evasion = value;};
        void setBaseEvasion(int value) {this->baseEvasion = value;};

        std::string getName() const { return name;};
        int getHull() const { return hull;};
        int getMaxHull() const { return maxHull;};
        int getShield() const { return shield;};
        int getEnergy() const { return energy;};
        int getMaxEnergy() const { return maxEnergy;};
        int getEvasion() const { return evasion;};
        int getBaseEvasion() const { return baseEvasion;};

        // =========================================================================
        // 4. COMBAT ACTIONS & STATUS HELPERS
        // =========================================================================
        DamageResult takeDamage(int damage, int shieldPiercePercent = 0);
        bool isAlive() const { return hull > 0;};
        void addShield(int value) {this->shield += value;};
        void heal(int value) {this->hull + value < maxHull ? this->hull += value : this->hull = maxHull;};
        void spendEnergy(int cost) {this->energy -= cost;};
        void addEnergy(int value) {this->energy += value;};
        void resetEnergy() {this->energy = 0;};
        void addEvasion(int value) {this->evasion += value;};


        // =========================================================================
        // 5. POLYMORPHIC SHIP INTERFACE (Implemented by Subclasses)
        // =========================================================================
        virtual void onTurnStart() = 0;
        virtual void resetCombatStats() = 0;
        virtual std::string getSpritePath() const = 0;

};


#endif //GATEBOUND_SHIP_H
