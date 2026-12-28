//
// Created by Sharo on 28.12.2026.
//

#include "BattleWidget.h"

#include "core/ships/enemies/XenonP.h"
#include "core/cards/Deck.h"
#include "core/cards/Card.h"

#include <QFile>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLayoutItem>
#include <QPixmap>
#include <QProgressBar>
#include <QPushButton>
#include <QVBoxLayout>

#include "core/ships/enemies/XenonI.h"

// =========================================================================
// 0. FILE-LOCAL UI FACTORY HELPERS (Only Visible Inside BattleWidget.cpp)
// =========================================================================
namespace
{
// Creates a fixed-size transparent QLabel displaying a crisp 8-bit icon from resources.qrc
QLabel* makeIconLabel(const QString& resourcePath, int size, QWidget* parent)
{
    auto* icon = new QLabel(parent);
    QPixmap pix(resourcePath);
    if (!pix.isNull())
    {
        // FastTransformation preserves crisp nearest-neighbor pixel edges
        icon->setPixmap(pix.scaled(size, size, Qt::KeepAspectRatio, Qt::FastTransformation));
    }
    icon->setFixedSize(size, size);
    icon->setStyleSheet("background: transparent;");
    return icon;
}

// Creates a styled retro-sci-fi progress bar used for Hull and Shield values
QProgressBar* makeStatusBar(const QString& chunkColor, QWidget* parent)
{
    auto* bar = new QProgressBar(parent);
    bar->setFixedHeight(22);
    bar->setTextVisible(true);
    bar->setAlignment(Qt::AlignCenter);

    // "::chunk" styles the filled inner bar portion of a QProgressBar
    bar->setStyleSheet(
        QString(
            "QProgressBar {"
            "    background: rgba(8, 13, 26, 210);"
            "    border: 2px solid #445874;"
            "    color: #f0f8ff;"
            "    font-family: 'Consolas', 'Courier New', monospace;"
            "    font-weight: bold;"
            "    font-size: 12px;"
            "}"
            "QProgressBar::chunk {"
            "    background-color: %1;"
            "}"
        ).arg(chunkColor)
    );
    return bar;
}
} // namespace

// =========================================================================
// 1. CONSTRUCTOR (Apply Combat Background & Build Full Screen Layout)
// =========================================================================
BattleWidget::BattleWidget(QWidget* parent)
    : QWidget(parent)
{
    // Assigning an objectName lets the #BattleWidget QSS selector target ONLY this widget
    setObjectName("BattleWidget");
    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet(
        "#BattleWidget { border-image: url(:/backgrounds/bg_combat.png) 0 0 0 0 stretch stretch; }"
    );

    setupUi();
}

// =========================================================================
// 2. UI LAYOUT CONSTRUCTION (Top HUD, Center Arena, Bottom Hand Dock)
// =========================================================================
void BattleWidget::setupUi()
{
    // Main vertical layout splits the screen into 3 rows: Top HUD -> Battle Scene -> Bottom Dock
    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(16, 12, 16, 12);
    rootLayout->setSpacing(10);

    // =========================================================================
    // 2A. TOP HUD (Player Status | Sector/Turn | Enemy Status & Intent)
    // =========================================================================
    auto* topHudLayout = new QHBoxLayout();
    topHudLayout->setSpacing(14);

    // --- Player Panel (Left) ---
    auto* playerPanel = new QFrame(this);
    playerPanel->setObjectName("playerHudPanel");
    playerPanel->setFixedSize(390, 128);
    playerPanel->setStyleSheet(
        "#playerHudPanel { border-image: url(:/ui/ui_panel_frame.png) 16 16 16 16 stretch stretch; }"
    );
    auto* playerLayout = new QVBoxLayout(playerPanel);
    playerLayout->setContentsMargins(16, 12, 16, 12);
    playerLayout->setSpacing(6);

    // Header row: player ship name on the left, evasion icon + percentage pushed to the right
    auto* playerTitleRow = new QHBoxLayout();
    lblPlayerName = new QLabel("PLAYER SHIP", playerPanel);
    lblPlayerName->setStyleSheet("color: #ffffff; font-family: 'Consolas', monospace; font-size: 15px; font-weight: bold; background: transparent;");
    lblPlayerEvasion = new QLabel("EVA 0%", playerPanel);
    lblPlayerEvasion->setStyleSheet("color: #7eeeff; font-family: 'Consolas', monospace; font-size: 12px; font-weight: bold; background: transparent;");
    playerTitleRow->addWidget(lblPlayerName);
    playerTitleRow->addStretch(); // Flexible spacer pushes the evasion indicator to the right edge
    playerTitleRow->addWidget(makeIconLabel(":/ui/ui_icon_evasion.png", 20, playerPanel));
    playerTitleRow->addWidget(lblPlayerEvasion);
    playerLayout->addLayout(playerTitleRow);

    // Player hull integrity bar (green)
    auto* playerHullRow = new QHBoxLayout();
    playerHullRow->addWidget(makeIconLabel(":/ui/ui_icon_hull.png", 22, playerPanel));
    barPlayerHull = makeStatusBar("#34c768", playerPanel);
    playerHullRow->addWidget(barPlayerHull);
    playerLayout->addLayout(playerHullRow);

    // Player shield bar (cyan)
    auto* playerShieldRow = new QHBoxLayout();
    playerShieldRow->addWidget(makeIconLabel(":/ui/ui_icon_shield.png", 22, playerPanel));
    barPlayerShield = makeStatusBar("#28b8eb", playerPanel);
    playerShieldRow->addWidget(barPlayerShield);
    playerLayout->addLayout(playerShieldRow);

    // --- Center Panel (Sector Number, Turn Counter, Return to Menu Button) ---
    auto* centerPanel = new QFrame(this);
    centerPanel->setObjectName("centerHudPanel");
    centerPanel->setFixedHeight(128);
    centerPanel->setStyleSheet(
        "#centerHudPanel { border-image: url(:/ui/ui_panel_frame.png) 16 16 16 16 stretch stretch; }"
    );
    auto* centerLayout = new QVBoxLayout(centerPanel);
    centerLayout->setContentsMargins(16, 12, 16, 12);
    centerLayout->setSpacing(6);

    lblEncounter = new QLabel("SECTOR 1 - COMBAT", centerPanel);
    lblEncounter->setAlignment(Qt::AlignCenter);
    lblEncounter->setStyleSheet("color: #7eeeff; font-family: 'Consolas', monospace; font-size: 15px; font-weight: bold; background: transparent;");

    lblTurn = new QLabel("TURN 1", centerPanel);
    lblTurn->setAlignment(Qt::AlignCenter);
    lblTurn->setStyleSheet("color: #d8ecff; font-family: 'Consolas', monospace; font-size: 13px; background: transparent;");

    // Inherits the global 8-bit QPushButton stylesheet defined in main.cpp
    btnMenu = new QPushButton("Menu", centerPanel);
    btnMenu->setFixedSize(120, 32);

    centerLayout->addWidget(lblEncounter);
    centerLayout->addWidget(lblTurn);
    centerLayout->addWidget(btnMenu, 0, Qt::AlignCenter);

    // --- Enemy Panel (Right) ---
    auto* enemyPanel = new QFrame(this);
    enemyPanel->setObjectName("enemyHudPanel");
    enemyPanel->setFixedSize(390, 128);
    enemyPanel->setStyleSheet(
        "#enemyHudPanel { border-image: url(:/ui/ui_panel_frame.png) 16 16 16 16 stretch stretch; }"
    );
    auto* enemyLayout = new QVBoxLayout(enemyPanel);
    enemyLayout->setContentsMargins(16, 12, 16, 12);
    enemyLayout->setSpacing(5);

    lblEnemyName = new QLabel("ENEMY SHIP", enemyPanel);
    lblEnemyName->setStyleSheet("color: #ff6e7a; font-family: 'Consolas', monospace; font-size: 15px; font-weight: bold; background: transparent;");
    enemyLayout->addWidget(lblEnemyName);

    // Enemy hull bar (crimson red)
    auto* enemyHullRow = new QHBoxLayout();
    enemyHullRow->addWidget(makeIconLabel(":/ui/ui_icon_hull.png", 20, enemyPanel));
    barEnemyHull = makeStatusBar("#d93848", enemyPanel);
    enemyHullRow->addWidget(barEnemyHull);
    enemyLayout->addLayout(enemyHullRow);

    // Enemy shield bar (cyan)
    auto* enemyShieldRow = new QHBoxLayout();
    enemyShieldRow->addWidget(makeIconLabel(":/ui/ui_icon_shield.png", 20, enemyPanel));
    barEnemyShield = makeStatusBar("#28b8eb", enemyPanel);
    enemyShieldRow->addWidget(barEnemyShield);
    enemyLayout->addLayout(enemyShieldRow);

    // Displays the enemy's telegraphed next action so the player can react tactically
    lblEnemyIntent = new QLabel("INTENT: -", enemyPanel);
    lblEnemyIntent->setStyleSheet("color: #ffca55; font-family: 'Consolas', monospace; font-size: 12px; font-weight: bold; background: transparent;");
    enemyLayout->addWidget(lblEnemyIntent);

    // Stretch factor "1" on centerPanel lets it fill the remaining horizontal width between the fixed side panels
    topHudLayout->addWidget(playerPanel);
    topHudLayout->addWidget(centerPanel, 1);
    topHudLayout->addWidget(enemyPanel);
    rootLayout->addLayout(topHudLayout);

    // =========================================================================
    // 2B. CENTER: 8-BIT BATTLE SCENE (QGraphicsView + QGraphicsScene)
    // =========================================================================
    // QGraphicsScene holds 2D game items (ships, later projectiles/effects) in virtual coordinates (1248x320).
    // QGraphicsView displays that scene transparently over bg_combat.png.
    battleScene = new QGraphicsScene(0, 0, 1248, 320, this);
    battleView = new QGraphicsView(battleScene, this);
    battleView->setMinimumHeight(250);
    battleView->setFrameShape(QFrame::NoFrame);
    battleView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    battleView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    battleView->setInteractive(false);
    battleView->setStyleSheet("background: transparent; border: none;");
    rootLayout->addWidget(battleView, 1); // Stretch factor 1 lets the arena absorb extra window height

    // =========================================================================
    // 2C. BOTTOM: ENERGY, HAND CARD AREA & END TURN BUTTON
    // =========================================================================
    auto* bottomLayout = new QHBoxLayout();
    bottomLayout->setSpacing(12);

    // --- Left: Energy & Draw/Discard Pile Counters ---
    auto* resourcePanel = new QFrame(this);
    resourcePanel->setObjectName("resourcePanel");
    resourcePanel->setFixedSize(170, 198);
    resourcePanel->setStyleSheet(
        "#resourcePanel { border-image: url(:/ui/ui_panel_frame.png) 16 16 16 16 stretch stretch; }"
    );
    auto* resourceLayout = new QVBoxLayout(resourcePanel);
    resourceLayout->setContentsMargins(14, 14, 14, 14);
    resourceLayout->setSpacing(10);

    auto* energyRow = new QHBoxLayout();
    energyRow->addWidget(makeIconLabel(":/ui/ui_icon_energy.png", 32, resourcePanel));
    lblEnergy = new QLabel("3 / 3", resourcePanel);
    lblEnergy->setStyleSheet("color: #ffdf55; font-family: 'Consolas', monospace; font-size: 20px; font-weight: bold; background: transparent;");
    energyRow->addWidget(lblEnergy);
    energyRow->addStretch();
    resourceLayout->addLayout(energyRow);

    auto* drawRow = new QHBoxLayout();
    drawRow->addWidget(makeIconLabel(":/ui/ui_icon_deck.png", 26, resourcePanel));
    lblDrawPile = new QLabel("Deck: 0", resourcePanel);
    lblDrawPile->setStyleSheet("color: #d8ecff; font-family: 'Consolas', monospace; font-size: 13px; background: transparent;");
    drawRow->addWidget(lblDrawPile);
    drawRow->addStretch();
    resourceLayout->addLayout(drawRow);

    lblDiscardPile = new QLabel("Discard: 0", resourcePanel);
    lblDiscardPile->setStyleSheet("color: #9ab0c8; font-family: 'Consolas', monospace; font-size: 13px; background: transparent;");
    resourceLayout->addWidget(lblDiscardPile);
    resourceLayout->addStretch();

    // --- Center: Hand Card Container (Dynamically Filled via setHandCards) ---
    auto* handFrame = new QFrame(this);
    handFrame->setObjectName("handFrame");
    handFrame->setFixedHeight(198);
    handFrame->setStyleSheet(
        "#handFrame { border-image: url(:/ui/ui_panel_frame.png) 16 16 16 16 stretch stretch; }"
    );
    auto* handFrameLayout = new QVBoxLayout(handFrame);
    handFrameLayout->setContentsMargins(14, 10, 14, 10);

    // Cards are added to and removed from handLayout dynamically each turn
    handContainer = new QWidget(handFrame);
    handContainer->setStyleSheet("background: transparent;");
    handLayout = new QHBoxLayout(handContainer);
    handLayout->setContentsMargins(0, 0, 0, 0);
    handLayout->setSpacing(10);
    handLayout->setAlignment(Qt::AlignCenter);
    handFrameLayout->addWidget(handContainer);

    // --- Right: End Turn Button ---
    auto* actionPanel = new QFrame(this);
    actionPanel->setObjectName("actionPanel");
    actionPanel->setFixedSize(170, 198);
    actionPanel->setStyleSheet(
        "#actionPanel { border-image: url(:/ui/ui_panel_frame.png) 16 16 16 16 stretch stretch; }"
    );
    auto* actionLayout = new QVBoxLayout(actionPanel);
    actionLayout->setContentsMargins(14, 14, 14, 14);
    actionLayout->addStretch(); // Top and bottom stretch vertically center the button

    btnEndTurn = new QPushButton("End Turn", actionPanel);
    btnEndTurn->setFixedSize(140, 52);
    actionLayout->addWidget(btnEndTurn, 0, Qt::AlignCenter);
    actionLayout->addStretch();

    bottomLayout->addWidget(resourcePanel);
    bottomLayout->addWidget(handFrame, 1); // Hand area takes all remaining horizontal space
    bottomLayout->addWidget(actionPanel);
    rootLayout->addLayout(bottomLayout);

    // Show placeholder text until BattleManager passes actual drawn cards
    setHandCards({});

    // Forward button clicks to BattleWidget's public signals
    connect(btnEndTurn, &QPushButton::clicked, this, &BattleWidget::endTurnClicked);
    connect(btnMenu, &QPushButton::clicked, this, &BattleWidget::backToMenuClicked);
}

// =========================================================================
// 3. BATTLE INITIALIZATION (Receive Ships & Trigger Initial Render)
// =========================================================================
void BattleWidget::startBattle(std::unique_ptr<Ship> selectedPlayerShip,
                               std::unique_ptr<EnemyShip> targetEnemyShip,
                               int stationNumber)
{
    // Transfer ownership FIRST so playerShip is valid before reading its name!
    // If no enemy was supplied, spawn a default enemy so the encounter is immediately testable.
    playerShip = std::move(selectedPlayerShip);
    enemyShip = targetEnemyShip ? std::move(targetEnemyShip) : std::make_unique<XenonI>();
    currentStation = stationNumber;
    currentTurn = 1;

    // Load a fresh ship-specific deck from embedded CSV when starting a new run (station 1)
    if (playerShip && (stationNumber == 1 || (Deck::deck.empty() && Deck::hand.empty() && Deck::discard.empty())))
    {
        QFile file(":/data/cards.csv");
        if (file.open(QIODevice::ReadOnly | QIODevice::Text))
        {
            const std::string csvContent = file.readAll().toStdString();
            Deck::loadFromCsv(csvContent, playerShip->getName());
        }
    }

    // Draw the opening hand (5 cards) from the static Deck and display it in the dock
    Deck::discardHand();
    Deck::drawHand(5);
    setHandCards(Deck::hand);
    updateDeckInfo(static_cast<int>(Deck::deck.size()), static_cast<int>(Deck::discard.size()));

    updateSceneSprites();
    refreshHud();
}

// =========================================================================
// 4. SCENE RENDERING (Place Player & Enemy Sprites in the Arena)
// =========================================================================
void BattleWidget::updateSceneSprites()
{
    // Remove previous pixmap items from the scene (QGraphicsScene::clear() deletes them safely)
    battleScene->clear();
    playerSpriteItem = nullptr;
    enemySpriteItem = nullptr;

    if (playerShip)
    {
        QPixmap playerPix(":/ships/" + QString::fromStdString(playerShip->getSpritePath()));
        if (!playerPix.isNull())
        {
            QPixmap scaled = playerPix.scaled(360, 202, Qt::KeepAspectRatio, Qt::FastTransformation);
            playerSpriteItem = battleScene->addPixmap(scaled);
            playerSpriteItem->setTransformationMode(Qt::FastTransformation);
            // Position player ship in the lower-left (angled diagonally toward upper-right)
            playerSpriteItem->setPos(110, 105);
        }
    }

    if (enemyShip)
    {
        QPixmap enemyPix(":/ships/" + QString::fromStdString(enemyShip->getSpritePath()));
        if (!enemyPix.isNull())
        {
            // Render boss enemies slightly larger than normal enemies for dramatic visual presence
            const int targetW = enemyShip->isBoss() ? 420 : 340;
            const int targetH = enemyShip->isBoss() ? 236 : 192;
            QPixmap scaled = enemyPix.scaled(targetW, targetH, Qt::KeepAspectRatio, Qt::FastTransformation);
            enemySpriteItem = battleScene->addPixmap(scaled);
            enemySpriteItem->setTransformationMode(Qt::FastTransformation);
            // Position enemy ship in the upper-right (angled diagonally toward lower-left)
            enemySpriteItem->setPos(1248 - scaled.width() - 110, 20);
        }
    }
}

// =========================================================================
// 5. HUD SYNCHRONIZATION (Read Core Ship Values Into UI Labels & Bars)
// =========================================================================
void BattleWidget::refreshHud()
{
    lblEncounter->setText(
        enemyShip && enemyShip->isBoss()
            ? QString("SECTOR %1 - BOSS ENCOUNTER").arg(currentStation)
            : QString("SECTOR %1 - COMBAT").arg(currentStation)
    );
    lblTurn->setText(QString("TURN %1").arg(currentTurn));

    if (playerShip)
    {
        lblPlayerName->setText(QString::fromStdString(playerShip->getName()).toUpper());
        lblPlayerEvasion->setText(QString("EVA %1%").arg(playerShip->getEvasion()));

        // Guard max value with std::max(1, ...) so QProgressBar never divides by zero
        barPlayerHull->setRange(0, std::max(1, playerShip->getMaxHull()));
        barPlayerHull->setValue(playerShip->getHull());
        barPlayerHull->setFormat(QString("HULL %1 / %2").arg(playerShip->getHull()).arg(playerShip->getMaxHull()));

        // Shield has no hard cap, so expand the bar maximum dynamically if shield exceeds 25
        const int shieldMax = std::max(25, playerShip->getShield());
        barPlayerShield->setRange(0, shieldMax);
        barPlayerShield->setValue(playerShip->getShield());
        barPlayerShield->setFormat(QString("SHIELD %1").arg(playerShip->getShield()));

        lblEnergy->setText(QString("%1 / 3").arg(playerShip->getEnergy()));
    }

    if (enemyShip)
    {
        const QString bossTag = enemyShip->isBoss() ? " [BOSS]" : "";
        lblEnemyName->setText(QString::fromStdString(enemyShip->getName()).toUpper() + bossTag);

        barEnemyHull->setRange(0, std::max(1, enemyShip->getMaxHull()));
        barEnemyHull->setValue(enemyShip->getHull());
        barEnemyHull->setFormat(QString("HULL %1 / %2").arg(enemyShip->getHull()).arg(enemyShip->getMaxHull()));

        const int enemyShieldMax = std::max(25, enemyShip->getShield());
        barEnemyShield->setRange(0, enemyShieldMax);
        barEnemyShield->setValue(enemyShip->getShield());
        barEnemyShield->setFormat(QString("SHIELD %1").arg(enemyShip->getShield()));

        // Show the enemy's planned next action directly from EnemyShip::getIntent()
        lblEnemyIntent->setText(
            "INTENT: " + QString::fromStdString(enemyShip->getIntent().label)
        );
    }
}

// =========================================================================
// 6. DECK COUNTERS & TURN UPDATES
// =========================================================================
void BattleWidget::updateDeckInfo(int drawCount, int discardCount)
{
    lblDrawPile->setText(QString("Deck: %1").arg(drawCount));
    lblDiscardPile->setText(QString("Discard: %1").arg(discardCount));
}

void BattleWidget::setTurnNumber(int turn)
{
    currentTurn = turn;
    lblTurn->setText(QString("TURN %1").arg(currentTurn));
}

// =========================================================================
// 7. DYNAMIC HAND CARD MANAGEMENT (Clear Old Hand & Spawn Clickable Cards)
// =========================================================================
void BattleWidget::clearHandLayout()
{
    // Remove every item from the QHBoxLayout one by one.
    // deleteLater() schedules each widget for safe deletion after the current Qt event finishes
    // (important when a card button triggers a hand refresh inside its own clicked() handler!).
    while (QLayoutItem* item = handLayout->takeAt(0))
    {
        if (QWidget* w = item->widget())
        {
            w->deleteLater();
        }
        delete item;
    }
}

void BattleWidget::setHandCards(const std::vector<Card>& handCards)
{
    clearHandLayout();

    // If no hand cards have been passed yet, show a subtle hint inside the dock
    if (handCards.empty())
    {
        auto* hint = new QLabel("Hand area ready — pass drawn cards via BattleWidget::setHandCards(...)", handContainer);
        hint->setStyleSheet("color: #7b96b4; font-family: 'Consolas', monospace; font-size: 13px; background: transparent;");
        handLayout->addWidget(hint);
        return;
    }

    // Build one clickable button per card in hand, color-coded by card.type
    for (int i = 0; i < static_cast<int>(handCards.size()); ++i)
    {
        const Card& card = handCards[i];

        // Choose matching 8-bit card frame from resources.qrc based on the card's type
        QString frameRes = ":/ui/ui_card_utility.png";
        if (card.type == "Attack")       frameRes = ":/ui/ui_card_attack.png";
        else if (card.type == "Defense") frameRes = ":/ui/ui_card_defense.png";
        else if (card.type == "Special") frameRes = ":/ui/ui_card_special.png";

        auto* cardBtn = new QPushButton(handContainer);
        cardBtn->setFixedSize(136, 174);
        cardBtn->setText(
            QString("[%1 E]\n%2\n\n%3")
                .arg(card.energy_cost)
                .arg(QString::fromStdString(card.name))
                .arg(QString::fromStdString(card.description))
        );
        cardBtn->setStyleSheet(
            QString(
                "QPushButton {"
                "    border-image: url(%1) 0 0 0 0 stretch stretch;"
                "    color: #eef6ff;"
                "    font-family: 'Consolas', monospace;"
                "    font-size: 10px;"
                "    font-weight: bold;"
                "    padding: 10px 8px;"
                "}"
                "QPushButton:hover {"
                "    color: #7eeeff;"
                "}"
            ).arg(frameRes)
        );

        // Capture loop index "i" by value so clicking this card emits its exact position in hand
        connect(cardBtn, &QPushButton::clicked, this, [this, i] {
            emit cardPlayed(i);
        });
        handLayout->addWidget(cardBtn);
    }
}
