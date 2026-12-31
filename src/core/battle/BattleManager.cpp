//
// Created by Sharo on 28.12.2026.
//

#include "BattleManager.h"

#include "core/cards/Deck.h"
#include "core/config/GameConfig.h"
#include "core/ships/Ship.h"
#include "core/ships/enemies/XenonI.h"
#include "core/ships/enemies/XenonK.h"
#include "core/ships/enemies/XenonP.h"
#include "core/ships/player/Asgard.h"
#include "core/ships/player/Katana.h"
#include "core/ships/player/Syn.h"

#include <algorithm>

// =========================================================================
// 1. CONSTRUCTORS
// =========================================================================
BattleManager::BattleManager()
{
    setCurrentSector(1);
    setCurrentTurn(1);
    setTotalTurns(1);
    setScore(0);
    setBattleState(BattleState::PlayerTurn);
    setEnemyLockOn(0);
    setMissileIntercepts(0);
    setBeamOverloaded(false);
}

BattleManager::BattleManager(std::unique_ptr<Ship> playerShip, std::unique_ptr<EnemyShip> enemyShip)
{
    setPlayerShip(std::move(playerShip));
    setEnemyShip(std::move(enemyShip));
    setCurrentSector(1);
    setCurrentTurn(1);
    setTotalTurns(1);
    setScore(0);
    setBattleState(BattleState::PlayerTurn);
    setEnemyLockOn(0);
    setMissileIntercepts(0);
    setBeamOverloaded(false);
}

// =========================================================================
// 2. RUN & ENCOUNTER INITIALIZATION
// =========================================================================
void BattleManager::startRun(std::unique_ptr<Ship> player, const std::string& cardsCsv)
{
    if (!player)
        return;

    setPlayerShip(std::move(player));
    setCurrentSector(1);
    setCurrentTurn(1);
    setTotalTurns(1);
    setScore(0);
    setBattleState(BattleState::PlayerTurn);
    setEnemyLockOn(0);
    setMissileIntercepts(0);
    setBeamOverloaded(false);

    Deck::loadFromCsv(cardsCsv, getPlayerShip()->getName());

    startEncounter(getCurrentSector());
}

void BattleManager::startEncounter(int sectorNumber)
{
    Ship* ship = getPlayerShip();
    if (!ship)
        return;

    setCurrentSector(sectorNumber);
    setCurrentTurn(1);
    spawnSectorEnemies(sectorNumber);
    ship->resetCombatStats();

    setMissileIntercepts(0);
    setBeamOverloaded(false);
    setEnemyLockOn(0);

    // Resets the Cards to the Deck
    Deck::resetForNewBattle();

    Deck::shuffle(Deck::deck);
    startPlayerTurn();
}

void BattleManager::spawnSectorEnemies(int sectorNumber)
{
    switch (sectorNumber)
    {
        case 1:
            setEnemyShip(std::make_unique<XenonP>());
            break;
        case 2:
            setEnemyShip(std::make_unique<XenonK>());
            break;
        default:
            setEnemyShip(std::make_unique<XenonI>());
            break;
    }
}

// =========================================================================
// 3. TURN LOOP (Player Turn & Enemy Turn)
// =========================================================================
void BattleManager::startPlayerTurn()
{
    Ship* ship = getPlayerShip();
    if (!ship)
        return;

    setBattleState(BattleState::PlayerTurn);
    ship->onTurnStart();

    // If Asgard fired OVERLOAD_BEAM last turn, apply the configured overheat energy penalty
    if (getBeamOverloaded())
    {
        ship->setEnergy(std::max(0, ship->getEnergy() - GameConfig::combat().overloadBeamEnergyPenalty));
        setBeamOverloaded(false);
    }

    setMissileIntercepts(0);
    Deck::drawHand(GameConfig::combat().handSize);
}

void BattleManager::endPlayerTurn()
{
    if (getBattleState() != BattleState::PlayerTurn)
        return;

    setBattleState(BattleState::EnemyTurn);
    Deck::discardHand();
    executeEnemyTurn();
}

void BattleManager::executeEnemyTurn()
{
    Ship* pship = getPlayerShip();
    EnemyShip* eship = getEnemyShip();
    if (!pship || !eship)
        return;

    // Clear enemy's old shield BEFORE executing its new intent
    eship->onTurnStart();

    // Pass active player defensive mechanics into enemy intent resolution
    int blockedHits = getMissileIntercepts();
    int damageReduction = 0;
    if (auto* katana = dynamic_cast<Katana*>(pship))
    {
        // Note: tune Katana's pointDefence (e.g. 1-2 per hit) once balancing starts
        damageReduction = std::max(0, katana->getPointDefence());
    }

    eship->executeIntent(*pship, blockedHits, damageReduction);
    setMissileIntercepts(0);

    if (!pship->isAlive())
    {
        setBattleState(BattleState::Defeat);
        winLos();
        return;
    }

    setCurrentTurn(getCurrentTurn() + 1);
    setTotalTurns(getTotalTurns() + 1);
    startPlayerTurn();
}

// =========================================================================
// 4. CARD EXECUTION & SPECIAL EFFECTS
// =========================================================================
void BattleManager::resolveSpecialEffectTokens(const Card& card,
                                               int& shieldPiercePercent,
                                               int& flatBonusDamage)
{
    Ship* pship = getPlayerShip();
    if (!pship || card.specialEffect.empty() || card.specialEffect == "NONE")
        return;

    if (card.specialEffect == "INTERCEPT_MISSILE")
    {
        setMissileIntercepts(getMissileIntercepts() + card.specialValue);
    }
    else if (card.specialEffect == "POINT_DEFENSE")
    {
        if (auto* katana = dynamic_cast<Katana*>(pship))
            katana->addPointDefence(card.specialValue);
    }
    else if (card.specialEffect == "LOCK_ON")
    {
        setEnemyLockOn(getEnemyLockOn() + card.specialValue);
    }
    else if (card.specialEffect == "PIERCE_SHIELD")
    {
        shieldPiercePercent = std::clamp(card.specialValue, 0, 100);
    }
    else if (card.specialEffect == "GATLING_STACK")
    {
        if (auto* syn = dynamic_cast<Syn*>(pship))
            syn->addGatlingStacks(card.specialValue);
    }
    else if (card.specialEffect == "OVERLOAD_BEAM")
    {
        setBeamOverloaded(true);
    }
    else if (card.specialEffect == "SHIELD_DAMAGE_BONUS")
    {
        flatBonusDamage += (pship->getShield() * card.specialValue) / 100;
    }
    else if (card.specialEffect == "SHIELD_BOOST")
    {
        if (auto* asgard = dynamic_cast<Asgard*>(pship))
            asgard->addShieldBoost(card.specialValue);
    }
}

bool BattleManager::playCard(int handIndex)
{
    if (getBattleState() != BattleState::PlayerTurn)
        return false;

    Ship* pship = getPlayerShip();
    EnemyShip* eship = getEnemyShip();
    if (!pship || !eship)
        return false;

    if (handIndex < 0 || handIndex >= static_cast<int>(Deck::hand.size()))
        return false;

    // Validate Energy BEFORE taking the card out of hand
    if (pship->getEnergy() < Deck::hand[handIndex].energyCost)
        return false;

    Card card = Deck::hand[handIndex];
    Deck::hand.erase(Deck::hand.begin() + handIndex);
    pship->spendEnergy(card.energyCost);

    // 1. Direct card stats (apply Shield before damage for SHIELD_DAMAGE_BONUS)
    if (card.energyGain > 0)
        pship->addEnergy(card.energyGain);

    if (card.shield > 0)
        pship->addShield(card.shield);

    if (card.evasion > 0)
        pship->setEvasion(std::min(GameConfig::combat().evasionCap, pship->getEvasion() + card.evasion));

    if (card.hullRepair > 0)
        pship->heal(card.hullRepair);

    // 2. Card special effects
    int shieldPiercePercent = 0;
    int flatBonusDamage = 0;
    resolveSpecialEffectTokens(card, shieldPiercePercent, flatBonusDamage);

    // 3. Multi-hit damage resolution (with weapon class bonuses & shield pierce)
    if (card.damage > 0 && card.hits > 0)
    {
        int damagePerHit = card.damage;

        if (card.weaponClass == "Gatling")
        {
            if (auto* syn = dynamic_cast<Syn*>(pship))
                damagePerHit += syn->getGatlingBarrage();
        }

        if (card.weaponClass == "Missile" && getEnemyLockOn() > 0)
        {
            damagePerHit += getEnemyLockOn() * GameConfig::combat().lockOnDamagePerStack;
            setEnemyLockOn(std::max(0, getEnemyLockOn() - GameConfig::combat().lockOnDecayOnMissile));
        }

        for (int i = 0; i < card.hits; ++i)
        {
            int hitDmg = damagePerHit + (i == 0 ? flatBonusDamage : 0);

            if (shieldPiercePercent > 0)
            {
                int piercingDmg = (hitDmg * shieldPiercePercent) / 100;
                int normalDmg   = hitDmg - piercingDmg;
                if (normalDmg > 0)
                    eship->takeDamage(normalDmg);
                eship->setHull(std::max(0, eship->getHull() - piercingDmg));
            }
            else
            {
                eship->takeDamage(hitDmg);
            }
        }
    }

    // 4. Draw bonus cards BEFORE placing played card into discard/exhaust
    if (card.drawCards > 0)
    {
        Deck::drawHand(card.drawCards);
    }

    // 5. Move played card to exhaust or discard
    if (card.exhaust)
        Deck::exhaust.push_back(card);
    else
        Deck::discard.push_back(card);

    // 6. Check victory
    if (!eship->isAlive())
    {
        setBattleState(BattleState::Victory);
        winLos();
    }

    return true;
}

// =========================================================================
// 5. WIN/LOSS EVALUATION, SCORING & SECTOR PROGRESSION
// =========================================================================
void BattleManager::winLos()
{
    Ship* pship = getPlayerShip();
    EnemyShip* eship = getEnemyShip();

    switch (battleState)
    {
        case BattleState::Victory:
        {
            const ScoringConfig& sc = GameConfig::scoring();
            int enemyBasePoints = eship ? eship->getScoreValue() : 100;
            int hullBonus = pship ? pship->getHull() * sc.hullBonusMultiplier : 0;
            int turnBonus = std::max(0, (sc.turnBonusBaseTurns - getCurrentTurn()) * sc.turnBonusPerTurn);
            setScore(getScore() + enemyBasePoints + hullBonus + turnBonus);

            if ((eship && eship->isBoss()) || getCurrentSector() >= GameConfig::combat().maxSectors)
            {
                setBattleState(BattleState::RunComplete);
            }
            break;
        }
        case BattleState::Defeat:
        {
            // Award partial progress points for damage dealt in the final encounter
            int damageDealt = eship ? std::max(0, eship->getMaxHull() - eship->getHull()) : 0;
            setScore(getScore() + damageDealt);
            break;
        }
        case BattleState::RunComplete:
        default:
            break;
    }
}

void BattleManager::advanceToNextSector()
{
    if (getBattleState() != BattleState::Victory)
        return;

    Ship* pship = getPlayerShip();
    if (!pship)
        return;

    int nextSector = getCurrentSector() + 1;
    if (nextSector > GameConfig::combat().maxSectors)
    {
        setBattleState(BattleState::RunComplete);
        return;
    }

    // Repair configured percentage of max hull between sectors
    int repairPercent = std::clamp(GameConfig::combat().sectorRepairPercent, 0, 100);
    int repairAmount = (pship->getMaxHull() * repairPercent) / 100;
    if (repairAmount > 0)
        pship->heal(repairAmount);

    setCurrentSector(nextSector);
    setTotalTurns(getTotalTurns() + 1);
    startEncounter(nextSector);
}

RunResult BattleManager::getRunResult() const
{
    RunResult result;
    result.victory = (getBattleState() == BattleState::RunComplete);
    result.score = getScore();
    result.sectorReached = getCurrentSector();
    result.totalTurns = getTotalTurns();
    result.shipName = playerShip ? playerShip->getName() : "Unknown";
    return result;
}
