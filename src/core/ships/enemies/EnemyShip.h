//
// Created by Sharo on 28.12.2026.
//

#ifndef GATEBOUND_ENEMYSHIP_H
#define GATEBOUND_ENEMYSHIP_H

#include "core/ships/Ship.h"
#include <string>

// =========================================================================
// 1. ENEMY INTENT TYPES & ACTION PAYLOAD
// =========================================================================
enum class IntentType
{
    Attack,
    HeavyAttack,
    Defend,
    AttackAndDefend,
    Charge
};

struct EnemyIntent
{
    IntentType type = IntentType::Attack;
    int damage = 0;
    int hits = 1;
    int shield = 0;
    int heal = 0;
    std::string label;
};

// =========================================================================
// 2. ENEMY SHIP BASE CLASS (Base for All Hostile AI Vessels & Bosses)
// =========================================================================
class EnemyShip : public Ship
{
    private:
        bool boss = false;
        int turnCounter = 0;
        EnemyIntent currentIntent;

    protected:
        void setIntent(const EnemyIntent& intent) { currentIntent = intent; }

    public:
        // =========================================================================
        // 3. CONSTRUCTOR, DESTRUCTOR & ACCESSORS
        // =========================================================================
        EnemyShip(std::string name, int hull, int evasion, bool boss = false);
        ~EnemyShip() override = default;

        bool isBoss() const { return boss; }
        int getTurnCounter() const { return turnCounter; }
        const EnemyIntent& getIntent() const { return currentIntent; }

        // =========================================================================
        // 4. TURN LIFECYCLE & INTENT EXECUTION
        // =========================================================================
        void showShip() override;
        void onTurnStart() override;

        virtual void chooseNextIntent() = 0;
        void executeIntent(Ship& target);
};

#endif //GATEBOUND_ENEMYSHIP_H
