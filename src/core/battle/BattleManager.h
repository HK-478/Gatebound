//
// Created by Sharo on 28.12.2026.
//

#ifndef GATEBOUND_BATTLEMANAGER_H
#define GATEBOUND_BATTLEMANAGER_H

#include <memory>
#include <string>
#include <vector>

#include "core/cards/Card.h"
#include "core/ships/Ship.h"
#include "core/ships/enemies/EnemyShip.h"

// =========================================================================
// 1. BATTLE STATE & RUN RESULT (Pure C++ Combat State for UI / Scoreboard)
// =========================================================================
enum BattleState
{
    PlayerTurn,
    EnemyTurn,
    Victory,
    Defeat,
    RunComplete
};

struct RunResult
{
    bool victory = false;
    int score = 0;
    int sectorReached = 1;
    int encounterReached = 1;
    int totalTurns = 0;
    std::string shipName;
};

struct CardPlayReport
{
    bool played = false;
    Card card;
    int totalHitsAttempted = 0;
    int hitsLanded = 0;
    int hitsDodged = 0;
    int totalShieldAbsorbed = 0;
    int totalHullDamage = 0;
};

// =========================================================================
// 2. BATTLE MANAGER CLASS (Turn Loop, Card Resolution & Run Progression)
// =========================================================================
class BattleManager
{
    private:
        std::unique_ptr<Ship> playerShip;
        std::unique_ptr<EnemyShip> enemyShip;
        int currentSector{};
        int currentEncounter{};
        int currentTurn{};
        int totalTurns{};
        int score{};
        BattleState battleState = BattleState::PlayerTurn;
        int enemyLockOn{};
        int missileIntercepts{};
        bool beamOverloaded{};
        CardPlayReport lastCardPlayReport;
        EnemyActionReport lastEnemyActionReport;
        std::vector<Card> pendingRewardChoices;
        bool rewardPending = false;

    public:
        // =========================================================================
        // 3. CONSTRUCTORS
        // =========================================================================
        BattleManager();
        BattleManager(std::unique_ptr<Ship> playerShip, std::unique_ptr<EnemyShip> enemyShip);

        // =========================================================================
        // 4. SETTERS & GETTERS
        // =========================================================================
        void setPlayerShip(std::unique_ptr<Ship> value) {this->playerShip = std::move(value);};
        void setEnemyShip(std::unique_ptr<EnemyShip> value) {this->enemyShip = std::move(value);};
        void setCurrentSector(int value) {this->currentSector = value;};
        void setCurrentEncounter(int value) {this->currentEncounter = value;};
        void setCurrentTurn(int value) {this->currentTurn = value;};
        void setTotalTurns(int value) {this->totalTurns = value;};
        void setScore(int value) {this->score = value;};
        void setBattleState(BattleState value) {this->battleState = value;};
        void setEnemyLockOn(int value) {this->enemyLockOn = value;};
        void setMissileIntercepts(int value) {this->missileIntercepts = value;};
        void setBeamOverloaded(bool value) {this->beamOverloaded = value;};

        Ship* getPlayerShip() const {return playerShip.get();};
        EnemyShip* getEnemyShip() const {return enemyShip.get();};
        int getCurrentSector() const {return currentSector;};
        int getCurrentEncounter() const {return currentEncounter;};
        int getNormalEncountersPerSector() const;
        int getTotalEncountersPerSector() const;
        bool isBossEncounter() const;
        bool isFinalBossEncounter() const;
        int getCurrentTurn() const {return currentTurn;};
        int getTotalTurns() const {return totalTurns;};
        int getScore() const {return score;};
        BattleState getBattleState() const {return battleState;};
        int getEnemyLockOn() const {return enemyLockOn;};
        int getMissileIntercepts() const {return missileIntercepts;};
        bool getBeamOverloaded() const {return beamOverloaded;};
        const CardPlayReport& getLastCardPlayReport() const {return lastCardPlayReport;};
        const EnemyActionReport& getLastEnemyActionReport() const {return lastEnemyActionReport;};
        const std::vector<Card>& getPendingRewardChoices() const {return pendingRewardChoices;};
        bool hasPendingReward() const {return rewardPending && !pendingRewardChoices.empty();};

        // =========================================================================
        // 5. RUN LIFECYCLE, TURN LOOP, REWARDS & CARD RESOLUTION
        // =========================================================================
        void startRun(std::unique_ptr<Ship> player, const std::string& cardsCsv);
        void startEncounter(int sectorNumber, int encounterNumber = 1);
        void startPlayerTurn();
        bool playCard(int handIndex);
        bool beginEnemyTurn();
        void endPlayerTurn();
        EnemyActionReport executeEnemyTurn();
        void winLos();
        bool selectRewardCard(int choiceIndex);
        void skipReward();
        void advanceToNextEncounter();
        void advanceToNextSector();
        void spawnSectorEnemies(int sectorNumber, int encounterNumber);
        void resolveSpecialEffectTokens(const Card& card, int& shieldPiercePercent, int& flatBonusDamage);
        void resolvePostDamageEffects(const Card& card);
        RunResult getRunResult() const;
};


#endif //GATEBOUND_BATTLEMANAGER_H
