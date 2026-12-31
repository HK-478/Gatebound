//
// Created by Sharo on 28.12.2026.
//

#ifndef GATEBOUND_BATTLEMANAGER_H
#define GATEBOUND_BATTLEMANAGER_H

#include <memory>
#include <string>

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
    int totalTurns = 0;
    std::string shipName;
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
        int currentTurn{};
        int totalTurns{};
        int score{};
        BattleState battleState = BattleState::PlayerTurn;
        int enemyLockOn{};
        int missileIntercepts{};
        bool beamOverloaded{};

    public:
        static constexpr int kMaxSectors = 3;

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
        int getCurrentTurn() const {return currentTurn;};
        int getTotalTurns() const {return totalTurns;};
        int getScore() const {return score;};
        BattleState getBattleState() const {return battleState;};
        int getEnemyLockOn() const {return enemyLockOn;};
        int getMissileIntercepts() const {return missileIntercepts;};
        bool getBeamOverloaded() const {return beamOverloaded;};

        // =========================================================================
        // 5. RUN LIFECYCLE, TURN LOOP & CARD RESOLUTION
        // =========================================================================
        void startRun(std::unique_ptr<Ship> player, const std::string& cardsCsv);
        void startEncounter(int sectorNumber);
        void startPlayerTurn();
        bool playCard(int handIndex);
        void endPlayerTurn();
        void executeEnemyTurn();
        void winLos();
        void advanceToNextSector();
        void spawnSectorEnemies(int sectorNumber);
        void resolveSpecialEffectTokens(const Card& card, int& shieldPiercePercent, int& flatBonusDamage);
        RunResult getRunResult() const;
};


#endif //GATEBOUND_BATTLEMANAGER_H
