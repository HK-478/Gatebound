//
// Created by Sharo on 28.12.2026.
//

#ifndef GATEBOUND_BATTLEWIDGET_H
#define GATEBOUND_BATTLEWIDGET_H

#include <QColor>
#include <QString>
#include <QWidget>
#include <memory>
#include <vector>

#include "core/cards/Card.h"
#include "core/ships/Ship.h"
#include "core/ships/enemies/EnemyShip.h"

class QFrame;
class QGraphicsPixmapItem;
class QGraphicsScene;
class QGraphicsView;
class QHBoxLayout;
class QLabel;
class QProgressBar;
class QPushButton;
class QResizeEvent;

// =========================================================================
// BATTLE WIDGET (Screen 2: Combat HUD, 8-Bit Battle Arena & Card Hand Dock)
// =========================================================================
class BattleWidget : public QWidget
{
    Q_OBJECT

public:
    // =========================================================================
    // 1. CONSTRUCTOR & DESTRUCTOR
    // =========================================================================
    explicit BattleWidget(QWidget* parent = nullptr);
    ~BattleWidget() override = default;

    // =========================================================================
    // 2. PUBLIC BATTLE INTERFACE (Called by MainWindow / BattleManager)
    // =========================================================================
    void setPilotName(const QString& pilotName);
    void setMaxEnergy(int maxEnergy);

    // Takes ownership of the selected player ship (and optional enemy ship; defaults to XenonP)
    void startBattle(std::unique_ptr<Ship> playerShip,
                     std::unique_ptr<EnemyShip> enemyShip = nullptr,
                     int stationNumber = 1);

    // Syncs all HUD widgets (hull, shield, energy, evasion, turn, passive, enemy intent)
    void refreshHud();

    // Updates draw/discard/exhaust counters and rebuilds the clickable hand cards at the bottom
    void updateDeckInfo(int drawCount, int discardCount, int exhaustCount = 0);
    void setHandCards(const std::vector<Card>& handCards);
    void setTurnNumber(int turn);

    // Locks/unlocks player card clicks and End Turn button (e.g. during Enemy Turn)
    void setPlayerInputEnabled(bool enabled);

    // Updates HUD status rows (ship passives, missile intercepts, enemy Lock-On stacks)
    void updatePlayerStatus(const QString& statusText);
    void updateEnemyStatus(int lockOnStacks, const QString& extraStatus = {});

    // Combat arena feedback: banner text, 8-bit projectile animation & floating combat numbers
    void showCombatMessage(const QString& message, const QColor& color = QColor("#d8ecff"));
    void playWeaponEffect(const QString& weaponClass, bool playerToEnemy = true);
    void spawnFloatingText(const QString& text, const QColor& color, bool onEnemy = true);

    // Victory / Defeat / Next Sector modal overlay rendered on top of the battle screen
    void showBattleResult(bool victory, bool runComplete, int score, const QString& summary = {});
    void hideBattleResult();

    // Non-owning raw pointers for inspecting active ships from outside
    Ship* getPlayerShip() const { return playerShip.get(); }
    EnemyShip* getEnemyShip() const { return enemyShip.get(); }

signals:
    // =========================================================================
    // 3. USER INPUT & LIFECYCLE SIGNALS (Connect BattleManager / MainWindow)
    // =========================================================================
    void cardPlayed(int handIndex);
    void endTurnClicked();
    void backToMenuClicked();
    void nextSectorRequested();
    void runFinished(bool victory, int score, int sectorReached, int turns);

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    // =========================================================================
    // 4. INTERNAL UI BUILDERS & HELPERS
    // =========================================================================
    void setupUi();
    void setupResultOverlay();
    void updateSceneSprites();
    void clearHandLayout();
    void updateHandPlayability();
    void triggerShipHitShake(bool onEnemy);
    QString buildDefaultPlayerPassiveText() const;

    // =========================================================================
    // 5. ACTIVE COMBAT STATE (Owned Core Objects & Counters)
    // =========================================================================
    std::unique_ptr<Ship> playerShip;
    std::unique_ptr<EnemyShip> enemyShip;
    QString pilotCallsign = "Commander";
    int currentStation = 1;
    int currentTurn = 1;
    int playerMaxEnergy = 3;
    int enemyLockOnStacks = 0;
    QString customPlayerStatus;
    bool playerInputEnabled = true;
    quint64 sceneRevision = 0;

    // Pending result payload used by the end-of-encounter overlay buttons
    bool lastResultVictory = false;
    bool lastResultRunComplete = false;
    int lastResultScore = 0;

    // =========================================================================
    // 6. UI WIDGET POINTERS (Owned Automatically by Qt's Parent-Child Tree)
    // =========================================================================
    // Top HUD - Player
    QLabel* lblPlayerName = nullptr;
    QProgressBar* barPlayerHull = nullptr;
    QProgressBar* barPlayerShield = nullptr;
    QLabel* lblPlayerEvasion = nullptr;
    QLabel* lblPlayerStatus = nullptr;

    // Top HUD - Center
    QLabel* lblEncounter = nullptr;
    QLabel* lblTurn = nullptr;
    QLabel* lblPilotTag = nullptr;
    QPushButton* btnMenu = nullptr;

    // Top HUD - Enemy
    QLabel* lblEnemyName = nullptr;
    QProgressBar* barEnemyHull = nullptr;
    QProgressBar* barEnemyShield = nullptr;
    QLabel* lblEnemyIntent = nullptr;
    QLabel* lblEnemyLockOn = nullptr;
    QLabel* lblEnemyLockIcon = nullptr;

    // Center - 8-Bit Battle Scene & Tactical Combat Log Banner
    QGraphicsView* battleView = nullptr;
    QGraphicsScene* battleScene = nullptr;
    QGraphicsPixmapItem* playerSpriteItem = nullptr;
    QGraphicsPixmapItem* enemySpriteItem = nullptr;
    QLabel* lblCombatBanner = nullptr;

    // Bottom - Energy, Deck, Exhaust, Hand Cards & End Turn
    QLabel* lblEnergy = nullptr;
    QLabel* lblDrawPile = nullptr;
    QLabel* lblDiscardPile = nullptr;
    QLabel* lblExhaustPile = nullptr;
    QWidget* handContainer = nullptr;
    QHBoxLayout* handLayout = nullptr;
    QPushButton* btnEndTurn = nullptr;

    // Modal Result Overlay (Sector Cleared / Victory / Defeat)
    QWidget* resultOverlay = nullptr;
    QLabel* lblResultTitle = nullptr;
    QLabel* lblResultDetails = nullptr;
    QPushButton* btnResultPrimary = nullptr;
    QPushButton* btnResultMenu = nullptr;
};

#endif //GATEBOUND_BATTLEWIDGET_H
