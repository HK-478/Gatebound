//
// Created by Sharo on 28.12.2026.
//

#ifndef GATEBOUND_ENEMYSHIP_H
#define GATEBOUND_ENEMYSHIP_H

#include "core/config/GameConfig.h"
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
        int baseEvasion = 0;
        int scoreValue = 100;
        int turnCounter = 0;
        EnemyIntent currentIntent;

    protected:
        void setIntent(const EnemyIntent& intent) { currentIntent = intent; }

        // Builds an EnemyIntent + formatted HUD label dynamically from config.ini values
        static EnemyIntent makeIntent(IntentType type,
                                      const std::string& title,
                                      const EnemyIntentConfig& cfg);

    public:
        // =========================================================================
        // 3. CONSTRUCTOR, DESTRUCTOR & ACCESSORS
        // =========================================================================
        EnemyShip(std::string name, int hull, int evasion, bool boss = false, int scoreValue = 100);
        ~EnemyShip() override = default;

        bool isBoss() const { return boss; }
        int getScoreValue() const { return scoreValue; }
        void setScoreValue(int value) { scoreValue = value; }
        int getTurnCounter() const { return turnCounter; }
        const EnemyIntent& getIntent() const { return currentIntent; }

        // =========================================================================
        // 4. TURN LIFECYCLE & INTENT EXECUTION
        // =========================================================================
        void onTurnStart() override;
        void resetCombatStats() override { setShield(0); setEvasion(baseEvasion); }
        void resetEvasion() { setEvasion(baseEvasion); }

        virtual void chooseNextIntent() = 0;
        void executeIntent(Ship& target, int blockedHits = 0, int damageReductionPerHit = 0);
};

#endif //GATEBOUND_ENEMYSHIP_H
