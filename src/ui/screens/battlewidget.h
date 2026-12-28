//
// Created by Sharo on 28.12.2026.
//

#ifndef GATEBOUND_BATTLEWIDGET_H
#define GATEBOUND_BATTLEWIDGET_H

#include <QWidget>
#include <memory>
#include <vector>

#include "core/cards/Card.h"
#include "core/ships/Ship.h"
#include "core/ships/enemies/EnemyShip.h"

// Forward declarations keep compile times fast and headers lightweight
class QGraphicsPixmapItem;
class QGraphicsScene;
class QGraphicsView;
class QHBoxLayout;
class QLabel;
class QProgressBar;
class QPushButton;

// =========================================================================
// BATTLE WIDGET (Screen 2: Combat HUD, 8-Bit Battle Arena & Card Hand Dock)
// =========================================================================
class BattleWidget : public QWidget
{
    Q_OBJECT // Enables Qt signals and slots for this screen

public:
    // =========================================================================
    // 1. CONSTRUCTOR & DESTRUCTOR
    // =========================================================================
    explicit BattleWidget(QWidget* parent = nullptr);
    ~BattleWidget() override = default;

    // =========================================================================
    // 2. PUBLIC BATTLE INTERFACE (Called by MainWindow / BattleManager)
    // =========================================================================
    // Takes ownership of the selected player ship (and optional enemy ship; defaults to XenonP)
    void startBattle(std::unique_ptr<Ship> playerShip,
                     std::unique_ptr<EnemyShip> enemyShip = nullptr,
                     int stationNumber = 1);

    // Syncs all HUD widgets (hull, shield, energy, evasion, turn, enemy intent) with the core objects
    void refreshHud();

    // Updates draw/discard counters and rebuilds the clickable hand cards at the bottom
    void updateDeckInfo(int drawCount, int discardCount);
    void setHandCards(const std::vector<Card>& handCards);
    void setTurnNumber(int turn);

    // Non-owning raw pointers for inspecting active ships from outside (BattleWidget retains ownership)
    Ship* getPlayerShip() const { return playerShip.get(); }
    EnemyShip* getEnemyShip() const { return enemyShip.get(); }

signals:
    // =========================================================================
    // 3. USER INPUT SIGNALS (Connect BattleManager or MainWindow Here)
    // =========================================================================
    void cardPlayed(int handIndex);
    void endTurnClicked();
    void backToMenuClicked();

private:
    // =========================================================================
    // 4. INTERNAL UI BUILDERS & HELPERS
    // =========================================================================
    void setupUi();            // Builds the entire layout programmatically (no .ui file needed)
    void updateSceneSprites(); // Places player & enemy sprites into the 8-bit QGraphicsScene
    void clearHandLayout();    // Safely removes old card widgets before drawing a new hand

    // =========================================================================
    // 5. ACTIVE COMBAT STATE (Owned Core Objects & Counters)
    // =========================================================================
    std::unique_ptr<Ship> playerShip;
    std::unique_ptr<EnemyShip> enemyShip;
    int currentStation = 1;
    int currentTurn = 1;

    // =========================================================================
    // 6. UI WIDGET POINTERS (Owned Automatically by Qt's Parent-Child Tree)
    // =========================================================================
    // Top HUD - Player
    QLabel* lblPlayerName = nullptr;
    QProgressBar* barPlayerHull = nullptr;
    QProgressBar* barPlayerShield = nullptr;
    QLabel* lblPlayerEvasion = nullptr;

    // Top HUD - Center
    QLabel* lblEncounter = nullptr;
    QLabel* lblTurn = nullptr;
    QPushButton* btnMenu = nullptr;

    // Top HUD - Enemy
    QLabel* lblEnemyName = nullptr;
    QProgressBar* barEnemyHull = nullptr;
    QProgressBar* barEnemyShield = nullptr;
    QLabel* lblEnemyIntent = nullptr;

    // Center - 8-Bit Battle Scene
    QGraphicsView* battleView = nullptr;
    QGraphicsScene* battleScene = nullptr;
    QGraphicsPixmapItem* playerSpriteItem = nullptr;
    QGraphicsPixmapItem* enemySpriteItem = nullptr;

    // Bottom - Energy, Deck, and Hand Cards
    QLabel* lblEnergy = nullptr;
    QLabel* lblDrawPile = nullptr;
    QLabel* lblDiscardPile = nullptr;
    QWidget* handContainer = nullptr;
    QHBoxLayout* handLayout = nullptr;
    QPushButton* btnEndTurn = nullptr;
};

#endif //GATEBOUND_BATTLEWIDGET_H
