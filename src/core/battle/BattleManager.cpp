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
// 1. CONSTRUCTORS & PROGRESSION QUERIES
// =========================================================================
BattleManager::BattleManager()
{
    setCurrentSector(1);
    setCurrentEncounter(1);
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
    setCurrentEncounter(1);
    setCurrentTurn(1);
    setTotalTurns(1);
    setScore(0);
    setBattleState(BattleState::PlayerTurn);
    setEnemyLockOn(0);
    setMissileIntercepts(0);
    setBeamOverloaded(false);
}

int BattleManager::getNormalEncountersPerSector() const
{
    return std::max(1, GameConfig::combat().normalEncountersPerSector);
}

int BattleManager::getTotalEncountersPerSector() const
{
    return getNormalEncountersPerSector() + 1;
}

bool BattleManager::isBossEncounter() const
{
    return getCurrentEncounter() > getNormalEncountersPerSector();
}

bool BattleManager::isFinalBossEncounter() const
{
    return getCurrentSector() >= GameConfig::combat().maxSectors && isBossEncounter();
}

// =========================================================================
// 2. RUN & ENCOUNTER INITIALIZATION (3 Sectors x [4 Normal Waves + 1 Boss])
// =========================================================================
void BattleManager::startRun(std::unique_ptr<Ship> player, const std::string& cardsCsv)
{
    if (!player)
        return;

    setPlayerShip(std::move(player));
    setCurrentSector(1);
    setCurrentEncounter(1);
    setCurrentTurn(1);
    setTotalTurns(1);
    setScore(0);
    setBattleState(BattleState::PlayerTurn);
    setEnemyLockOn(0);
    setMissileIntercepts(0);
    setBeamOverloaded(false);
    lastCardPlayReport = CardPlayReport{};
    lastEnemyActionReport = EnemyActionReport{};
    pendingRewardChoices.clear();
    rewardPending = false;

    Deck::loadFromCsv(cardsCsv, getPlayerShip()->getName());

    startEncounter(getCurrentSector(), getCurrentEncounter());
}

void BattleManager::startEncounter(int sectorNumber, int encounterNumber)
{
    Ship* ship = getPlayerShip();
    if (!ship)
        return;

    setCurrentSector(sectorNumber);
    setCurrentEncounter(encounterNumber);
    setCurrentTurn(1);
    spawnSectorEnemies(sectorNumber, encounterNumber);
    ship->resetCombatStats();

    setMissileIntercepts(0);
    setBeamOverloaded(false);
    setEnemyLockOn(0);
    lastCardPlayReport = CardPlayReport{};
    lastEnemyActionReport = EnemyActionReport{};
    pendingRewardChoices.clear();
    rewardPending = false;

    // Return all cards from hand, discard, and exhaust back into the draw pile
    Deck::resetForNewBattle();
    Deck::shuffle(Deck::deck);
    startPlayerTurn();
}

void BattleManager::spawnSectorEnemies(int sectorNumber, int encounterNumber)
{
    const bool bossWave = encounterNumber > getNormalEncountersPerSector();

    if (sectorNumber <= 1)
    {
        if (bossWave)
        {
            auto boss = std::make_unique<XenonI>();
            boss->applyEncounterScaling(0.60, -3, true, "Xenon I Vanguard", -150);
            setEnemyShip(std::move(boss));
            return;
        }

        auto enemy = std::make_unique<XenonP>();
        if (encounterNumber == 2)
            enemy->applyEncounterScaling(1.05, 1, false, "Xenon P Scout", 15);
        else if (encounterNumber == 3)
            enemy->applyEncounterScaling(1.15, 1, false, "Xenon P Raider", 30);
        else if (encounterNumber >= 4)
            enemy->applyEncounterScaling(1.25, 2, false, "Xenon P Heavy", 50);
        setEnemyShip(std::move(enemy));
    }
    else if (sectorNumber == 2)
    {
        if (bossWave)
        {
            auto boss = std::make_unique<XenonI>();
            boss->applyEncounterScaling(0.82, -1, true, "Xenon I Dreadnought", -50);
            setEnemyShip(std::move(boss));
            return;
        }

        if (encounterNumber % 2 == 1)
        {
            auto enemy = std::make_unique<XenonP>();
            const double hullScale = (encounterNumber == 1) ? 1.35 : 1.45;
            const int dmgBonus = (encounterNumber == 1) ? 2 : 3;
            enemy->applyEncounterScaling(hullScale, dmgBonus, false,
                                         encounterNumber == 1 ? "Xenon P Veteran" : "Xenon P Elite",
                                         60);
            setEnemyShip(std::move(enemy));
        }
        else
        {
            auto enemy = std::make_unique<XenonK>();
            if (encounterNumber == 2)
                enemy->applyEncounterScaling(0.95, 1, false, "Xenon K", 20);
            else
                enemy->applyEncounterScaling(1.10, 2, false, "Xenon K Heavy", 60);
            setEnemyShip(std::move(enemy));
        }
    }
    else
    {
        if (bossWave)
        {
            setEnemyShip(std::make_unique<XenonI>());
            return;
        }

        if (encounterNumber == 2)
        {
            auto enemy = std::make_unique<XenonP>();
            enemy->applyEncounterScaling(1.60, 4, false, "Xenon P Apex", 90);
            setEnemyShip(std::move(enemy));
        }
        else
        {
            auto enemy = std::make_unique<XenonK>();
            const double hullScale = (encounterNumber == 1) ? 1.15 : (encounterNumber == 3 ? 1.25 : 1.35);
            const int dmgBonus = (encounterNumber >= 4) ? 4 : 3;
            const std::string title = (encounterNumber == 1) ? "Xenon K Guard"
                                    : (encounterNumber == 3) ? "Xenon K Dread"
                                                             : "Xenon K Sentinel";
            enemy->applyEncounterScaling(hullScale, dmgBonus, false, title, 90);
            setEnemyShip(std::move(enemy));
        }
    }
}

// =========================================================================
// 3. TURN LOOP (Player Turn & Split Enemy Turn for Animated UI Playback)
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

bool BattleManager::beginEnemyTurn()
{
    if (getBattleState() != BattleState::PlayerTurn)
        return false;

    setBattleState(BattleState::EnemyTurn);
    Deck::discardHand();
    return true;
}

void BattleManager::endPlayerTurn()
{
    if (!beginEnemyTurn())
        return;

    executeEnemyTurn();
}

EnemyActionReport BattleManager::executeEnemyTurn()
{
    lastEnemyActionReport = EnemyActionReport{};

    Ship* pship = getPlayerShip();
    EnemyShip* eship = getEnemyShip();
    if (!pship || !eship)
        return lastEnemyActionReport;

    // Clear enemy's old shield BEFORE executing its new intent
    eship->onTurnStart();

    // Pass active player defensive mechanics into enemy intent resolution
    const int blockedHits = getMissileIntercepts();
    int damageReduction = 0;
    if (auto* katana = dynamic_cast<Katana*>(pship))
    {
        damageReduction = std::clamp(katana->getPointDefence(), 0, GameConfig::combat().pointDefenseCap);
    }

    lastEnemyActionReport = eship->executeIntent(*pship, blockedHits, damageReduction);
    setMissileIntercepts(0);

    if (!pship->isAlive())
    {
        setBattleState(BattleState::Defeat);
        winLos();
        return lastEnemyActionReport;
    }

    setCurrentTurn(getCurrentTurn() + 1);
    setTotalTurns(getTotalTurns() + 1);
    startPlayerTurn();
    return lastEnemyActionReport;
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
    else if (card.specialEffect == "PIERCE_SHIELD")
    {
        shieldPiercePercent = std::clamp(card.specialValue, 0, 100);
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

void BattleManager::resolvePostDamageEffects(const Card& card)
{
    Ship* pship = getPlayerShip();
    if (!pship || card.specialEffect.empty() || card.specialEffect == "NONE")
        return;

    // Applied after damage so scaling/debuff cards buff subsequent attacks rather than themselves
    if (card.specialEffect == "LOCK_ON")
    {
        setEnemyLockOn(getEnemyLockOn() + card.specialValue);
    }
    else if (card.specialEffect == "GATLING_STACK")
    {
        if (auto* syn = dynamic_cast<Syn*>(pship))
            syn->addGatlingStacks(card.specialValue);
    }
}

bool BattleManager::playCard(int handIndex)
{
    lastCardPlayReport = CardPlayReport{};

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

    Card card = Deck::playCard(handIndex);
    pship->spendEnergy(card.energyCost);

    lastCardPlayReport.played = true;
    lastCardPlayReport.card = card;

    // 1. Direct card stats (apply Shield before damage for SHIELD_DAMAGE_BONUS)
    if (card.energyGain > 0)
        pship->addEnergy(card.energyGain);

    if (card.shield > 0)
        pship->addShield(card.shield);

    if (card.evasion > 0)
        pship->setEvasion(std::min(GameConfig::combat().evasionCap, pship->getEvasion() + card.evasion));

    if (card.hullRepair > 0)
        pship->heal(card.hullRepair);

    // 2. Immediate special effects (Shield Pierce, Shield Bonus, Point Defense, Intercept, etc.)
    int shieldPiercePercent = 0;
    int flatBonusDamage = 0;
    resolveSpecialEffectTokens(card, shieldPiercePercent, flatBonusDamage);

    // 3. Multi-hit damage resolution (Syn Gatling bonus hits, Lock-On bonus & unified Evasion/Pierce)
    if (card.damage > 0 && card.hits > 0)
    {
        int damagePerHit = card.damage;
        int totalHits = card.hits;

        if (card.weaponClass == "Gatling")
        {
            if (auto* syn = dynamic_cast<Syn*>(pship))
                totalHits += syn->getBonusGatlingHits();
        }

        if (card.weaponClass == "Missile" && getEnemyLockOn() > 0)
        {
            damagePerHit += getEnemyLockOn() * GameConfig::combat().lockOnDamagePerStack;
            setEnemyLockOn(std::max(0, getEnemyLockOn() - GameConfig::combat().lockOnDecayOnMissile));
        }

        lastCardPlayReport.totalHitsAttempted = totalHits;

        for (int i = 0; i < totalHits; ++i)
        {
            if (!eship->isAlive())
                break;

            const int hitDmg = damagePerHit + (i == 0 ? flatBonusDamage : 0);
            const DamageResult hit = eship->takeDamage(hitDmg, shieldPiercePercent);
            if (hit.dodged)
            {
                ++lastCardPlayReport.hitsDodged;
            }
            else
            {
                ++lastCardPlayReport.hitsLanded;
                lastCardPlayReport.totalShieldAbsorbed += hit.shieldAbsorbed;
                lastCardPlayReport.totalHullDamage += hit.hullDamage;
            }
        }
    }

    // 4. Post-damage effects (Gatling Barrage stacks & Lock-On application)
    resolvePostDamageEffects(card);

    // 5. Draw bonus cards BEFORE placing played card into discard/exhaust
    if (card.drawCards > 0)
    {
        Deck::drawHand(card.drawCards);
    }

    // 6. Move played card to exhaust or discard
    if (card.exhaust)
        Deck::exhaust.push_back(card);
    else
        Deck::discard.push_back(card);

    // 7. Check victory
    if (!eship->isAlive())
    {
        setBattleState(BattleState::Victory);
        winLos();
    }

    return true;
}

// =========================================================================
// 5. WIN/LOSS EVALUATION, SCORING & 3-SECTOR PROGRESSION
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
            const int enemyBasePoints = eship ? eship->getScoreValue() : 100;
            const int hullBonus = pship ? pship->getHull() * sc.hullBonusMultiplier : 0;
            const int turnBonus = std::max(0, (sc.turnBonusBaseTurns - getCurrentTurn()) * sc.turnBonusPerTurn);
            setScore(getScore() + enemyBasePoints + hullBonus + turnBonus);

            // Run only completes once the FINAL sector's boss is defeated
            if (isFinalBossEncounter())
            {
                pendingRewardChoices.clear();
                rewardPending = false;
                setBattleState(BattleState::RunComplete);
            }
            else
            {
                pendingRewardChoices = Deck::drawRewardChoices(3);
                rewardPending = !pendingRewardChoices.empty();
            }
            break;
        }
        case BattleState::Defeat:
        {
            // Award partial progress points for damage dealt in the final encounter
            const int damageDealt = eship ? std::max(0, eship->getMaxHull() - eship->getHull()) : 0;
            setScore(getScore() + damageDealt);
            pendingRewardChoices.clear();
            rewardPending = false;
            break;
        }
        case BattleState::RunComplete:
        default:
            break;
    }
}

bool BattleManager::selectRewardCard(int choiceIndex)
{
    if (!rewardPending || choiceIndex < 0 || choiceIndex >= static_cast<int>(pendingRewardChoices.size()))
        return false;

    Deck::addCard(pendingRewardChoices[static_cast<std::size_t>(choiceIndex)]);
    pendingRewardChoices.clear();
    rewardPending = false;
    return true;
}

void BattleManager::skipReward()
{
    pendingRewardChoices.clear();
    rewardPending = false;
}

void BattleManager::advanceToNextEncounter()
{
    if (getBattleState() != BattleState::Victory)
        return;

    pendingRewardChoices.clear();
    rewardPending = false;

    Ship* pship = getPlayerShip();
    if (!pship)
        return;

    // Beating a sector's boss advances to the next sector
    if (isBossEncounter())
    {
        advanceToNextSector();
        return;
    }

    // Small field repair between normal waves within a sector
    const int repairPercent = std::clamp(GameConfig::combat().encounterRepairPercent, 0, 100);
    const int repairAmount = (pship->getMaxHull() * repairPercent) / 100;
    if (repairAmount > 0)
        pship->heal(repairAmount);

    const int nextEncounter = getCurrentEncounter() + 1;
    setCurrentEncounter(nextEncounter);
    setTotalTurns(getTotalTurns() + 1);
    startEncounter(getCurrentSector(), nextEncounter);
}

void BattleManager::advanceToNextSector()
{
    if (getBattleState() != BattleState::Victory)
        return;

    Ship* pship = getPlayerShip();
    if (!pship)
        return;

    const int nextSector = getCurrentSector() + 1;
    if (nextSector > GameConfig::combat().maxSectors)
    {
        setBattleState(BattleState::RunComplete);
        return;
    }

    // Larger sector-gate repair after defeating a sector boss
    const int repairPercent = std::clamp(GameConfig::combat().sectorRepairPercent, 0, 100);
    const int repairAmount = (pship->getMaxHull() * repairPercent) / 100;
    if (repairAmount > 0)
        pship->heal(repairAmount);

    setCurrentSector(nextSector);
    setCurrentEncounter(1);
    setTotalTurns(getTotalTurns() + 1);
    startEncounter(nextSector, 1);
}

RunResult BattleManager::getRunResult() const
{
    RunResult result;
    result.victory = (getBattleState() == BattleState::RunComplete);
    result.score = getScore();
    result.sectorReached = getCurrentSector();
    result.encounterReached = getCurrentEncounter();
    result.totalTurns = getTotalTurns();
    result.shipName = playerShip ? playerShip->getName() : "Unknown";
    return result;
}
