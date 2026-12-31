//
// Created by Sharo on 28.12.2026.
//

#include "battlewidget.h"

#include "core/cards/Card.h"
#include "core/config/GameConfig.h"
#include "core/ships/player/Asgard.h"
#include "core/ships/player/Katana.h"
#include "core/ships/player/Syn.h"
#include "ui/components/cardwidget.h"

#include <QFont>
#include <QFrame>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QGraphicsView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLayoutItem>
#include <QPixmap>
#include <QPointF>
#include <QProgressBar>
#include <QPushButton>
#include <QResizeEvent>
#include <QTransform>
#include <QVBoxLayout>
#include <QVariantAnimation>

#include <algorithm>
#include <cmath>

// =========================================================================
// 0. FILE-LOCAL UI FACTORY HELPERS (Only Visible Inside battlewidget.cpp)
// =========================================================================
namespace
{
constexpr qreal kPlayerSpriteX = 110.0;
constexpr qreal kPlayerSpriteY = 105.0;
constexpr qreal kEnemySpriteY  = 20.0;

QLabel* makeIconLabel(const QString& resourcePath, int size, QWidget* parent)
{
    auto* icon = new QLabel(parent);
    QPixmap pix(resourcePath);
    if (!pix.isNull())
    {
        icon->setPixmap(pix.scaled(size, size, Qt::KeepAspectRatio, Qt::FastTransformation));
    }
    icon->setFixedSize(size, size);
    icon->setStyleSheet("background: transparent;");
    return icon;
}

QProgressBar* makeStatusBar(const QString& topColor,
                            const QString& bottomColor,
                            QWidget* parent)
{
    auto* bar = new QProgressBar(parent);
    bar->setFixedHeight(20);
    bar->setTextVisible(true);
    bar->setAlignment(Qt::AlignCenter);

    bar->setStyleSheet(
        QString(
            "QProgressBar {"
            "    background: rgba(8, 13, 26, 225);"
            "    border: 2px solid #445874;"
            "    color: #f4faff;"
            "    font-family: 'Consolas', 'Courier New', monospace;"
            "    font-weight: bold;"
            "    font-size: 11px;"
            "}"
            "QProgressBar::chunk {"
            "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 %1, stop:1 %2);"
            "    border-right: 1px solid rgba(255, 255, 255, 70);"
            "}"
        ).arg(topColor, bottomColor)
    );
    return bar;
}

QString resolveProjectileSprite(const QString& weaponClass)
{
    if (weaponClass.compare("Gatling", Qt::CaseInsensitive) == 0)
        return ":/weapons/proj_gatling.png";
    if (weaponClass.compare("Beam", Qt::CaseInsensitive) == 0)
        return ":/weapons/proj_beam.png";
    if (weaponClass.compare("Missile", Qt::CaseInsensitive) == 0)
        return ":/weapons/missile_light.png";
    if (weaponClass.compare("Torpedo", Qt::CaseInsensitive) == 0)
        return ":/weapons/missile_torpedo.png";
    if (weaponClass.compare("Swarm", Qt::CaseInsensitive) == 0)
        return ":/weapons/missile_swarm.png";
    return ":/weapons/proj_laser.png";
}
} // namespace

// =========================================================================
// 1. CONSTRUCTOR (Apply Combat Background & Build Full Screen Layout)
// =========================================================================
BattleWidget::BattleWidget(QWidget* parent)
    : QWidget(parent)
{
    setObjectName("BattleWidget");
    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet(
        "#BattleWidget { border-image: url(:/backgrounds/bg_combat.png) 0 0 0 0 stretch stretch; }"
    );

    setupUi();
    setupResultOverlay();
}

// =========================================================================
// 2. UI LAYOUT CONSTRUCTION (Top HUD, Center Arena, Bottom Hand Dock)
// =========================================================================
void BattleWidget::setupUi()
{
    auto* rootLayout = new QVBoxLayout(this);
    rootLayout->setContentsMargins(16, 10, 16, 10);
    rootLayout->setSpacing(8);

    // =========================================================================
    // 2A. TOP HUD (Player Status | Sector/Turn | Enemy Status & Intent)
    // =========================================================================
    auto* topHudLayout = new QHBoxLayout();
    topHudLayout->setSpacing(14);

    // --- Player Panel (Left) ---
    auto* playerPanel = new QFrame(this);
    playerPanel->setObjectName("playerHudPanel");
    playerPanel->setFixedSize(400, 138);
    playerPanel->setStyleSheet(
        "#playerHudPanel { border-image: url(:/ui/ui_panel_frame.png) 16 16 16 16 stretch stretch; }"
    );
    auto* playerLayout = new QVBoxLayout(playerPanel);
    playerLayout->setContentsMargins(16, 10, 16, 10);
    playerLayout->setSpacing(5);

    auto* playerTitleRow = new QHBoxLayout();
    lblPlayerName = new QLabel("PLAYER SHIP", playerPanel);
    lblPlayerName->setStyleSheet("color: #ffffff; font-family: 'Consolas', monospace; font-size: 14px; font-weight: bold; background: transparent;");
    lblPlayerEvasion = new QLabel("EVA 0%", playerPanel);
    lblPlayerEvasion->setStyleSheet("color: #7eeeff; font-family: 'Consolas', monospace; font-size: 12px; font-weight: bold; background: transparent;");
    playerTitleRow->addWidget(lblPlayerName);
    playerTitleRow->addStretch();
    playerTitleRow->addWidget(makeIconLabel(":/ui/ui_icon_evasion.png", 18, playerPanel));
    playerTitleRow->addWidget(lblPlayerEvasion);
    playerLayout->addLayout(playerTitleRow);

    auto* playerHullRow = new QHBoxLayout();
    playerHullRow->addWidget(makeIconLabel(":/ui/ui_icon_hull.png", 20, playerPanel));
    barPlayerHull = makeStatusBar("#28b45a", "#176f36", playerPanel);
    playerHullRow->addWidget(barPlayerHull);
    playerLayout->addLayout(playerHullRow);

    auto* playerShieldRow = new QHBoxLayout();
    playerShieldRow->addWidget(makeIconLabel(":/ui/ui_icon_shield.png", 20, playerPanel));
    barPlayerShield = makeStatusBar("#229fd6", "#135f8a", playerPanel);
    playerShieldRow->addWidget(barPlayerShield);
    playerLayout->addLayout(playerShieldRow);

    lblPlayerStatus = new QLabel("SYSTEMS: NOMINAL", playerPanel);
    lblPlayerStatus->setStyleSheet("color: #ffdf55; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold; background: transparent;");
    playerLayout->addWidget(lblPlayerStatus);

    // --- Center Panel (Sector Number, Turn Counter, Pilot Tag, Menu Button) ---
    auto* centerPanel = new QFrame(this);
    centerPanel->setObjectName("centerHudPanel");
    centerPanel->setFixedHeight(138);
    centerPanel->setStyleSheet(
        "#centerHudPanel { border-image: url(:/ui/ui_panel_frame.png) 16 16 16 16 stretch stretch; }"
    );
    auto* centerLayout = new QVBoxLayout(centerPanel);
    centerLayout->setContentsMargins(14, 10, 14, 10);
    centerLayout->setSpacing(4);

    lblEncounter = new QLabel("SECTOR 1 - COMBAT", centerPanel);
    lblEncounter->setAlignment(Qt::AlignCenter);
    lblEncounter->setStyleSheet("color: #7eeeff; font-family: 'Consolas', monospace; font-size: 15px; font-weight: bold; background: transparent;");

    lblTurn = new QLabel("TURN 1", centerPanel);
    lblTurn->setAlignment(Qt::AlignCenter);
    lblTurn->setStyleSheet("color: #d8ecff; font-family: 'Consolas', monospace; font-size: 13px; background: transparent;");

    lblPilotTag = new QLabel("PILOT: COMMANDER", centerPanel);
    lblPilotTag->setAlignment(Qt::AlignCenter);
    lblPilotTag->setStyleSheet("color: #9ab8d4; font-family: 'Consolas', monospace; font-size: 11px; background: transparent;");

    btnMenu = new QPushButton("Menu", centerPanel);
    btnMenu->setFixedSize(120, 32);

    centerLayout->addWidget(lblEncounter);
    centerLayout->addWidget(lblTurn);
    centerLayout->addWidget(lblPilotTag);
    centerLayout->addWidget(btnMenu, 0, Qt::AlignCenter);

    // --- Enemy Panel (Right) ---
    auto* enemyPanel = new QFrame(this);
    enemyPanel->setObjectName("enemyHudPanel");
    enemyPanel->setFixedSize(400, 138);
    enemyPanel->setStyleSheet(
        "#enemyHudPanel { border-image: url(:/ui/ui_panel_frame.png) 16 16 16 16 stretch stretch; }"
    );
    auto* enemyLayout = new QVBoxLayout(enemyPanel);
    enemyLayout->setContentsMargins(16, 10, 16, 10);
    enemyLayout->setSpacing(5);

    auto* enemyTitleRow = new QHBoxLayout();
    lblEnemyName = new QLabel("ENEMY SHIP", enemyPanel);
    lblEnemyName->setStyleSheet("color: #ff6e7a; font-family: 'Consolas', monospace; font-size: 14px; font-weight: bold; background: transparent;");
    lblEnemyLockIcon = makeIconLabel(":/ui/ui_icon_missile.png", 18, enemyPanel);
    lblEnemyLockOn = new QLabel("", enemyPanel);
    lblEnemyLockOn->setStyleSheet("color: #ff9b55; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold; background: transparent;");
    lblEnemyLockIcon->setVisible(false);
    lblEnemyLockOn->setVisible(false);
    enemyTitleRow->addWidget(lblEnemyName);
    enemyTitleRow->addStretch();
    enemyTitleRow->addWidget(lblEnemyLockIcon);
    enemyTitleRow->addWidget(lblEnemyLockOn);
    enemyLayout->addLayout(enemyTitleRow);

    auto* enemyHullRow = new QHBoxLayout();
    enemyHullRow->addWidget(makeIconLabel(":/ui/ui_icon_hull.png", 20, enemyPanel));
    barEnemyHull = makeStatusBar("#d1384a", "#861d2b", enemyPanel);
    enemyHullRow->addWidget(barEnemyHull);
    enemyLayout->addLayout(enemyHullRow);

    auto* enemyShieldRow = new QHBoxLayout();
    enemyShieldRow->addWidget(makeIconLabel(":/ui/ui_icon_shield.png", 20, enemyPanel));
    barEnemyShield = makeStatusBar("#229fd6", "#135f8a", enemyPanel);
    enemyShieldRow->addWidget(barEnemyShield);
    enemyLayout->addLayout(enemyShieldRow);

    lblEnemyIntent = new QLabel("INTENT: -", enemyPanel);
    lblEnemyIntent->setStyleSheet("color: #ffca55; font-family: 'Consolas', monospace; font-size: 11px; font-weight: bold; background: transparent;");
    enemyLayout->addWidget(lblEnemyIntent);

    topHudLayout->addWidget(playerPanel);
    topHudLayout->addWidget(centerPanel, 1);
    topHudLayout->addWidget(enemyPanel);
    rootLayout->addLayout(topHudLayout);

    // =========================================================================
    // 2B. CENTER: 8-BIT BATTLE SCENE & TACTICAL COMBAT BANNER
    // =========================================================================
    battleScene = new QGraphicsScene(0, 0, 1248, 300, this);
    battleView = new QGraphicsView(battleScene, this);
    battleView->setMinimumHeight(230);
    battleView->setFrameShape(QFrame::NoFrame);
    battleView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    battleView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    battleView->setInteractive(false);
    battleView->setStyleSheet("background: transparent; border: none;");
    rootLayout->addWidget(battleView, 1);

    lblCombatBanner = new QLabel("COMBAT LINK ESTABLISHED  //  SELECT A CARD TO ENGAGE", this);
    lblCombatBanner->setAlignment(Qt::AlignCenter);
    lblCombatBanner->setFixedHeight(24);
    lblCombatBanner->setStyleSheet(
        "color: #d8ecff;"
        "background: rgba(8, 13, 26, 165);"
        "border: 1px solid #264a6c;"
        "font-family: 'Consolas', monospace;"
        "font-size: 12px;"
        "font-weight: bold;"
        "padding: 2px 10px;"
    );
    rootLayout->addWidget(lblCombatBanner);

    // =========================================================================
    // 2C. BOTTOM: ENERGY, DECK/EXHAUST COUNTERS, HAND DOCK & END TURN BUTTON
    // =========================================================================
    auto* bottomLayout = new QHBoxLayout();
    bottomLayout->setSpacing(12);

    auto* resourcePanel = new QFrame(this);
    resourcePanel->setObjectName("resourcePanel");
    resourcePanel->setFixedSize(172, 224);
    resourcePanel->setStyleSheet(
        "#resourcePanel { border-image: url(:/ui/ui_panel_frame.png) 16 16 16 16 stretch stretch; }"
    );
    auto* resourceLayout = new QVBoxLayout(resourcePanel);
    resourceLayout->setContentsMargins(14, 14, 14, 14);
    resourceLayout->setSpacing(9);

    auto* energyRow = new QHBoxLayout();
    energyRow->addWidget(makeIconLabel(":/ui/ui_icon_energy.png", 32, resourcePanel));
    lblEnergy = new QLabel("3 / 3", resourcePanel);
    lblEnergy->setStyleSheet("color: #ffdf55; font-family: 'Consolas', monospace; font-size: 20px; font-weight: bold; background: transparent;");
    energyRow->addWidget(lblEnergy);
    energyRow->addStretch();
    resourceLayout->addLayout(energyRow);

    auto* drawRow = new QHBoxLayout();
    drawRow->addWidget(makeIconLabel(":/ui/ui_icon_deck.png", 24, resourcePanel));
    lblDrawPile = new QLabel("Deck: 0", resourcePanel);
    lblDrawPile->setStyleSheet("color: #d8ecff; font-family: 'Consolas', monospace; font-size: 13px; background: transparent;");
    drawRow->addWidget(lblDrawPile);
    drawRow->addStretch();
    resourceLayout->addLayout(drawRow);

    lblDiscardPile = new QLabel("Discard: 0", resourcePanel);
    lblDiscardPile->setStyleSheet("color: #9ab0c8; font-family: 'Consolas', monospace; font-size: 13px; background: transparent;");
    resourceLayout->addWidget(lblDiscardPile);

    lblExhaustPile = new QLabel("Exhaust: 0", resourcePanel);
    lblExhaustPile->setStyleSheet("color: #e89b62; font-family: 'Consolas', monospace; font-size: 12px; background: transparent;");
    resourceLayout->addWidget(lblExhaustPile);
    resourceLayout->addStretch();

    auto* handFrame = new QFrame(this);
    handFrame->setObjectName("handFrame");
    handFrame->setFixedHeight(224);
    handFrame->setStyleSheet(
        "#handFrame { border-image: url(:/ui/ui_panel_frame.png) 16 16 16 16 stretch stretch; }"
    );
    auto* handFrameLayout = new QVBoxLayout(handFrame);
    handFrameLayout->setContentsMargins(10, 5, 10, 7);

    handContainer = new QWidget(handFrame);
    handContainer->setStyleSheet("background: transparent;");
    handLayout = new QHBoxLayout(handContainer);
    handLayout->setContentsMargins(0, 0, 0, 0);
    handLayout->setSpacing(10);
    handLayout->setAlignment(Qt::AlignCenter);
    handFrameLayout->addWidget(handContainer);

    auto* actionPanel = new QFrame(this);
    actionPanel->setObjectName("actionPanel");
    actionPanel->setFixedSize(172, 224);
    actionPanel->setStyleSheet(
        "#actionPanel { border-image: url(:/ui/ui_panel_frame.png) 16 16 16 16 stretch stretch; }"
    );
    auto* actionLayout = new QVBoxLayout(actionPanel);
    actionLayout->setContentsMargins(14, 14, 14, 14);
    actionLayout->addStretch();

    btnEndTurn = new QPushButton("End Turn", actionPanel);
    btnEndTurn->setFixedSize(140, 52);
    actionLayout->addWidget(btnEndTurn, 0, Qt::AlignCenter);
    actionLayout->addStretch();

    bottomLayout->addWidget(resourcePanel);
    bottomLayout->addWidget(handFrame, 1);
    bottomLayout->addWidget(actionPanel);
    rootLayout->addLayout(bottomLayout);

    setHandCards({});

    connect(btnEndTurn, &QPushButton::clicked, this, &BattleWidget::endTurnClicked);
    connect(btnMenu, &QPushButton::clicked, this, &BattleWidget::backToMenuClicked);
}

// =========================================================================
// 2D. BATTLE RESULT OVERLAY (Wave/Sector Cleared, 1-of-3 Card Rewards & Run Summary)
// =========================================================================
void BattleWidget::setupResultOverlay()
{
    resultOverlay = new QWidget(this);
    resultOverlay->setObjectName("battleResultOverlay");
    resultOverlay->setStyleSheet("#battleResultOverlay { background: rgba(4, 8, 18, 190); }");
    resultOverlay->setVisible(false);

    auto* overlayLayout = new QVBoxLayout(resultOverlay);
    overlayLayout->setAlignment(Qt::AlignCenter);

    resultDialogFrame = new QFrame(resultOverlay);
    resultDialogFrame->setObjectName("battleResultPanel");
    resultDialogFrame->setFixedSize(500, 300);
    resultDialogFrame->setStyleSheet(
        "#battleResultPanel { border-image: url(:/ui/ui_panel_frame.png) 16 16 16 16 stretch stretch; }"
    );

    auto* panelLayout = new QVBoxLayout(resultDialogFrame);
    panelLayout->setContentsMargins(26, 20, 26, 20);
    panelLayout->setSpacing(10);

    lblResultTitle = new QLabel("SECTOR CLEARED", resultDialogFrame);
    lblResultTitle->setAlignment(Qt::AlignCenter);
    lblResultTitle->setStyleSheet(
        "color: #52e078;"
        "font-family: 'Consolas', monospace;"
        "font-size: 24px;"
        "font-weight: bold;"
        "letter-spacing: 2px;"
        "background: transparent;"
    );

    lblResultDetails = new QLabel("", resultDialogFrame);
    lblResultDetails->setAlignment(Qt::AlignCenter);
    lblResultDetails->setWordWrap(true);
    lblResultDetails->setStyleSheet(
        "color: #d8ecff;"
        "font-family: 'Consolas', monospace;"
        "font-size: 12px;"
        "background: transparent;"
    );

    // Optional 1-of-3 Universal Card Reward Picker (shown after every non-final Victory)
    rewardSection = new QWidget(resultDialogFrame);
    rewardSection->setStyleSheet("background: transparent;");
    auto* rewardLayout = new QVBoxLayout(rewardSection);
    rewardLayout->setContentsMargins(0, 4, 0, 4);
    rewardLayout->setSpacing(6);

    lblRewardPrompt = new QLabel("SELECT 1 OF 3 UNIVERSAL FLEET CARDS (OR SKIP)", rewardSection);
    lblRewardPrompt->setAlignment(Qt::AlignCenter);
    lblRewardPrompt->setStyleSheet(
        "color: #7eeeff;"
        "font-family: 'Consolas', monospace;"
        "font-size: 12px;"
        "font-weight: bold;"
        "letter-spacing: 1px;"
        "background: transparent;"
    );

    auto* rewardCardsHost = new QWidget(rewardSection);
    rewardCardsHost->setStyleSheet("background: transparent;");
    rewardCardsLayout = new QHBoxLayout(rewardCardsHost);
    rewardCardsLayout->setContentsMargins(0, 0, 0, 0);
    rewardCardsLayout->setSpacing(18);
    rewardCardsLayout->setAlignment(Qt::AlignCenter);

    rewardLayout->addWidget(lblRewardPrompt);
    rewardLayout->addWidget(rewardCardsHost);
    rewardSection->setVisible(false);

    auto* buttonRow = new QHBoxLayout();
    buttonRow->setSpacing(14);
    btnResultPrimary = new QPushButton("Continue", resultDialogFrame);
    btnResultPrimary->setFixedSize(215, 44);
    btnResultMenu = new QPushButton("Main Menu", resultDialogFrame);
    btnResultMenu->setFixedSize(160, 44);

    buttonRow->addStretch();
    buttonRow->addWidget(btnResultPrimary);
    buttonRow->addWidget(btnResultMenu);
    buttonRow->addStretch();

    panelLayout->addWidget(lblResultTitle);
    panelLayout->addWidget(lblResultDetails);
    panelLayout->addWidget(rewardSection, 1);
    panelLayout->addLayout(buttonRow);
    overlayLayout->addWidget(resultDialogFrame);

    connect(btnResultPrimary, &QPushButton::clicked, this, [this] {
        if (lastResultVictory && !lastResultRunComplete)
        {
            const int chosen = selectedRewardIndex;
            hideBattleResult();
            emit nextEncounterRequested(chosen);
        }
        else
        {
            emit runFinished();
        }
    });

    connect(btnResultMenu, &QPushButton::clicked, this, &BattleWidget::backToMenuClicked);
}

void BattleWidget::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    if (resultOverlay)
    {
        resultOverlay->setGeometry(rect());
    }
}

// =========================================================================
// 3. BATTLE INITIALIZATION & CONFIGURATION
// =========================================================================
void BattleWidget::setPilotName(const QString& pilotName)
{
    pilotCallsign = pilotName.trimmed().isEmpty() ? QString("Commander") : pilotName.trimmed();
    if (lblPilotTag)
    {
        lblPilotTag->setText("PILOT: " + pilotCallsign.toUpper());
    }
}

void BattleWidget::setMaxEnergy(int maxEnergy)
{
    playerMaxEnergy = std::max(1, maxEnergy);
    refreshHud();
}

void BattleWidget::bindBattle(Ship* player,
                              EnemyShip* enemy,
                              int sectorNumber,
                              int encounterNumber,
                              int normalEncountersPerSector)
{
    hideBattleResult();
    customPlayerStatus.clear();
    enemyLockOnStacks = 0;
    playerInputEnabled = true;

    playerShip = player;
    enemyShip = enemy;
    currentSector = std::max(1, sectorNumber);
    currentEncounter = std::max(1, encounterNumber);
    normalEncountersInSector = std::max(1, normalEncountersPerSector);
    currentTurn = 1;

    if (playerShip)
    {
        playerMaxEnergy = std::max(1, playerShip->getMaxEnergy());
    }

    updateSceneSprites();
    updateEnemyStatus(0);
    setPlayerInputEnabled(true);

    if (enemyShip)
    {
        const QString enemyName = QString::fromStdString(enemyShip->getName()).toUpper();
        if (enemyShip->isBoss() || isBossEncounter())
        {
            showCombatMessage(
                QString("WARNING — SECTOR %1 BOSS DETECTED: %2  //  YOUR MOVE")
                    .arg(currentSector)
                    .arg(enemyName),
                QColor("#ff6e7a")
            );
        }
        else
        {
            showCombatMessage(
                QString("SECTOR %1 WAVE %2/%3 — HOSTILE: %4  //  YOUR MOVE")
                    .arg(currentSector)
                    .arg(currentEncounter)
                    .arg(normalEncountersInSector)
                    .arg(enemyName),
                QColor("#7eeeff")
            );
        }
    }
    else
    {
        showCombatMessage("COMBAT LINK ESTABLISHED", QColor("#7eeeff"));
    }

    refreshHud();
}

// =========================================================================
// 4. SCENE RENDERING & ANIMATIONS (Ships, Projectiles, Floating Numbers)
// =========================================================================
void BattleWidget::updateSceneSprites()
{
    ++sceneRevision;
    battleScene->clear();
    playerSpriteItem = nullptr;
    enemySpriteItem = nullptr;

    if (playerShip)
    {
        QPixmap playerPix(":/ships/" + QString::fromStdString(playerShip->getSpritePath()));
        if (!playerPix.isNull())
        {
            QPixmap scaled = playerPix.scaled(350, 196, Qt::KeepAspectRatio, Qt::FastTransformation);
            playerSpriteItem = battleScene->addPixmap(scaled);
            playerSpriteItem->setTransformationMode(Qt::FastTransformation);
            playerSpriteItem->setPos(kPlayerSpriteX, kPlayerSpriteY);
        }
    }

    if (enemyShip)
    {
        QPixmap enemyPix(":/ships/" + QString::fromStdString(enemyShip->getSpritePath()));
        if (!enemyPix.isNull())
        {
            const int targetW = enemyShip->isBoss() ? 410 : 330;
            const int targetH = enemyShip->isBoss() ? 230 : 186;
            QPixmap scaled = enemyPix.scaled(targetW, targetH, Qt::KeepAspectRatio, Qt::FastTransformation);
            enemySpriteItem = battleScene->addPixmap(scaled);
            enemySpriteItem->setTransformationMode(Qt::FastTransformation);
            enemySpriteItem->setPos(1248.0 - scaled.width() - 110.0, kEnemySpriteY);
        }
    }
}

void BattleWidget::playWeaponEffect(const QString& weaponClass, bool playerToEnemy)
{
    if (!playerSpriteItem || !enemySpriteItem)
    {
        return;
    }

    QPixmap projPix(resolveProjectileSprite(weaponClass));
    if (projPix.isNull())
    {
        triggerShipHitShake(playerToEnemy);
        return;
    }

    QPixmap scaled = projPix.scaled(86, 42, Qt::KeepAspectRatio, Qt::FastTransformation);
    if (!playerToEnemy)
    {
        scaled = scaled.transformed(QTransform().scale(-1.0, 1.0), Qt::FastTransformation);
    }

    const QPointF playerCenter = playerSpriteItem->sceneBoundingRect().center();
    const QPointF enemyCenter  = enemySpriteItem->sceneBoundingRect().center();
    const QPointF startPos = (playerToEnemy ? playerCenter : enemyCenter)
                           - QPointF(scaled.width() / 2.0, scaled.height() / 2.0);
    const QPointF endPos   = (playerToEnemy ? enemyCenter : playerCenter)
                           - QPointF(scaled.width() / 2.0, scaled.height() / 2.0);

    auto* item = battleScene->addPixmap(scaled);
    item->setTransformationMode(Qt::FastTransformation);
    item->setZValue(20);
    item->setPos(startPos);

    const quint64 rev = sceneRevision;
    auto* anim = new QVariantAnimation(this);
    anim->setDuration(240);
    anim->setStartValue(0.0);
    anim->setEndValue(1.0);
    anim->setEasingCurve(QEasingCurve::InQuad);

    connect(anim, &QVariantAnimation::valueChanged, this, [this, item, rev, startPos, endPos](const QVariant& val) {
        if (sceneRevision != rev)
        {
            return;
        }
        const qreal t = val.toReal();
        item->setPos(startPos + (endPos - startPos) * t);
    });

    connect(anim, &QVariantAnimation::finished, this, [this, item, rev, playerToEnemy] {
        if (sceneRevision == rev)
        {
            battleScene->removeItem(item);
            delete item;
            triggerShipHitShake(playerToEnemy);
        }
    });

    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

void BattleWidget::triggerShipHitShake(bool onEnemy)
{
    QGraphicsPixmapItem* target = onEnemy ? enemySpriteItem : playerSpriteItem;
    if (!target)
    {
        return;
    }

    const QPointF origin = target->pos();
    const quint64 rev = sceneRevision;
    auto* anim = new QVariantAnimation(this);
    anim->setDuration(200);
    anim->setStartValue(0.0);
    anim->setEndValue(1.0);

    connect(anim, &QVariantAnimation::valueChanged, this, [this, target, rev, origin](const QVariant& val) {
        if (sceneRevision != rev)
        {
            return;
        }
        const qreal t = val.toReal();
        const qreal dx = std::sin(t * 25.0) * (1.0 - t) * 10.0;
        target->setPos(origin.x() + dx, origin.y());
    });

    connect(anim, &QVariantAnimation::finished, this, [this, target, rev, origin] {
        if (sceneRevision == rev)
        {
            target->setPos(origin);
        }
    });

    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

void BattleWidget::spawnFloatingText(const QString& text, const QColor& color, bool onEnemy)
{
    QGraphicsPixmapItem* anchor = onEnemy ? enemySpriteItem : playerSpriteItem;
    const QPointF startPos = anchor
        ? QPointF(anchor->sceneBoundingRect().center().x() - 40.0, anchor->sceneBoundingRect().top() + 8.0)
        : QPointF(onEnemy ? 920.0 : 240.0, onEnemy ? 50.0 : 120.0);

    auto* item = battleScene->addText(text);
    QFont f("Consolas");
    f.setBold(true);
    f.setPixelSize(18);
    item->setFont(f);
    item->setDefaultTextColor(color);
    item->setZValue(30);
    item->setPos(startPos);

    const quint64 rev = sceneRevision;
    auto* anim = new QVariantAnimation(this);
    anim->setDuration(750);
    anim->setStartValue(0.0);
    anim->setEndValue(1.0);
    anim->setEasingCurve(QEasingCurve::OutCubic);

    connect(anim, &QVariantAnimation::valueChanged, this, [this, item, rev, startPos](const QVariant& val) {
        if (sceneRevision != rev)
        {
            return;
        }
        const qreal t = val.toReal();
        item->setPos(startPos.x(), startPos.y() - 36.0 * t);
        item->setOpacity(1.0 - t * t);
    });

    connect(anim, &QVariantAnimation::finished, this, [this, item, rev] {
        if (sceneRevision == rev)
        {
            battleScene->removeItem(item);
            delete item;
        }
    });

    anim->start(QAbstractAnimation::DeleteWhenStopped);
}

// =========================================================================
// 5. HUD SYNCHRONIZATION & STATUS UPDATES
// =========================================================================
QString BattleWidget::buildDefaultPlayerPassiveText() const
{
    if (const auto* katana = dynamic_cast<const Katana*>(playerShip))
    {
        return QString("POINT DEFENSE: -%1 DMG/HIT").arg(katana->getPointDefence());
    }
    if (const auto* syn = dynamic_cast<const Syn*>(playerShip))
    {
        return QString("GATLING BARRAGE: %1 (+%2 HIT)")
            .arg(syn->getGatlingBarrage())
            .arg(syn->getBonusGatlingHits());
    }
    if (const auto* asgard = dynamic_cast<const Asgard*>(playerShip))
    {
        return QString("SHIELD BOOST: +%1/TURN").arg(asgard->getShieldBoost());
    }
    return "SYSTEMS: NOMINAL";
}

void BattleWidget::updatePlayerStatus(const QString& statusText)
{
    customPlayerStatus = statusText;
    if (lblPlayerStatus)
    {
        lblPlayerStatus->setText(customPlayerStatus.isEmpty() ? buildDefaultPlayerPassiveText() : customPlayerStatus);
    }
}

void BattleWidget::updateEnemyStatus(int lockOnStacks, const QString& extraStatus)
{
    enemyLockOnStacks = std::max(0, lockOnStacks);
    const bool showBadge = enemyLockOnStacks > 0 || !extraStatus.isEmpty();

    if (lblEnemyLockIcon)
    {
        lblEnemyLockIcon->setVisible(enemyLockOnStacks > 0);
    }
    if (lblEnemyLockOn)
    {
        QString label;
        if (enemyLockOnStacks > 0)
        {
            label = QString("LOCK-ON x%1").arg(enemyLockOnStacks);
        }
        if (!extraStatus.isEmpty())
        {
            label = label.isEmpty() ? extraStatus : (label + " | " + extraStatus);
        }
        lblEnemyLockOn->setText(label);
        lblEnemyLockOn->setVisible(showBadge);
    }
}

void BattleWidget::showCombatMessage(const QString& message, const QColor& color)
{
    if (!lblCombatBanner)
    {
        return;
    }

    lblCombatBanner->setText(message);
    lblCombatBanner->setStyleSheet(
        QString(
            "color: %1;"
            "background: rgba(8, 13, 26, 175);"
            "border: 1px solid #264a6c;"
            "font-family: 'Consolas', monospace;"
            "font-size: 12px;"
            "font-weight: bold;"
            "padding: 2px 10px;"
        ).arg(color.name())
    );
}

void BattleWidget::setPlayerInputEnabled(bool enabled)
{
    playerInputEnabled = enabled;
    if (btnEndTurn)
    {
        btnEndTurn->setEnabled(enabled);
    }
    updateHandPlayability();
}

void BattleWidget::clearRewardLayout()
{
    if (!rewardCardsLayout)
    {
        return;
    }

    while (QLayoutItem* item = rewardCardsLayout->takeAt(0))
    {
        if (QWidget* w = item->widget())
        {
            w->deleteLater();
        }
        delete item;
    }
    displayedRewardChoices.clear();
    selectedRewardIndex = -1;
    hasRewardChoices = false;
}

void BattleWidget::populateRewardChoices(const std::vector<Card>& rewardChoices)
{
    clearRewardLayout();

    if (rewardChoices.empty() || !rewardSection || !rewardCardsLayout)
    {
        if (rewardSection)
        {
            rewardSection->setVisible(false);
        }
        if (resultDialogFrame)
        {
            resultDialogFrame->setFixedSize(500, 300);
        }
        return;
    }

    displayedRewardChoices = rewardChoices;
    hasRewardChoices = true;
    selectedRewardIndex = -1;

    if (lblRewardPrompt)
    {
        lblRewardPrompt->setText("CHOOSE 1 OF 3 UNIVERSAL FLEET CARDS TO ADD TO YOUR DECK (OR SKIP)");
        lblRewardPrompt->setStyleSheet(
            "color: #7eeeff;"
            "font-family: 'Consolas', monospace;"
            "font-size: 12px;"
            "font-weight: bold;"
            "letter-spacing: 1px;"
            "background: transparent;"
        );
    }

    for (int i = 0; i < static_cast<int>(displayedRewardChoices.size()); ++i)
    {
        auto* cardWidget = new CardWidget(displayedRewardChoices[static_cast<std::size_t>(i)], i, rewardSection);
        cardWidget->setCardWidth(152);
        cardWidget->setPlayable(true);
        cardWidget->setSelected(false);
        applyCardModifiers(cardWidget);

        connect(cardWidget, &CardWidget::clicked, this, [this](int idx) {
            selectRewardCard(idx);
        });
        rewardCardsLayout->addWidget(cardWidget);
    }

    rewardSection->setVisible(true);
    if (resultDialogFrame)
    {
        resultDialogFrame->setFixedSize(650, 505);
    }
}

void BattleWidget::selectRewardCard(int choiceIndex)
{
    if (!hasRewardChoices || choiceIndex < 0 || choiceIndex >= static_cast<int>(displayedRewardChoices.size()))
    {
        return;
    }

    // Clicking the already selected reward toggles it off (allowing the player to skip)
    selectedRewardIndex = (selectedRewardIndex == choiceIndex) ? -1 : choiceIndex;

    if (rewardCardsLayout)
    {
        for (int i = 0; i < rewardCardsLayout->count(); ++i)
        {
            if (QLayoutItem* item = rewardCardsLayout->itemAt(i))
            {
                if (auto* cw = qobject_cast<CardWidget*>(item->widget()))
                {
                    cw->setSelected(cw->getHandIndex() == selectedRewardIndex);
                }
            }
        }
    }

    if (lblRewardPrompt)
    {
        if (selectedRewardIndex >= 0)
        {
            const QString chosenName = QString::fromStdString(
                displayedRewardChoices[static_cast<std::size_t>(selectedRewardIndex)].name
            ).toUpper();
            lblRewardPrompt->setText(QString("SELECTED REWARD: %1  (CLICK AGAIN TO UNSELECT)").arg(chosenName));
            lblRewardPrompt->setStyleSheet(
                "color: #ffdf55;"
                "font-family: 'Consolas', monospace;"
                "font-size: 12px;"
                "font-weight: bold;"
                "letter-spacing: 1px;"
                "background: transparent;"
            );
        }
        else
        {
            lblRewardPrompt->setText("CHOOSE 1 OF 3 UNIVERSAL FLEET CARDS TO ADD TO YOUR DECK (OR SKIP)");
            lblRewardPrompt->setStyleSheet(
                "color: #7eeeff;"
                "font-family: 'Consolas', monospace;"
                "font-size: 12px;"
                "font-weight: bold;"
                "letter-spacing: 1px;"
                "background: transparent;"
            );
        }
    }

    updateResultPrimaryButtonText();
}

void BattleWidget::updateResultPrimaryButtonText()
{
    if (!btnResultPrimary)
    {
        return;
    }

    if (!lastResultVictory || lastResultRunComplete)
    {
        btnResultPrimary->setText("View Scoreboard");
        return;
    }

    const bool bossFight = isBossEncounter() || (enemyShip && enemyShip->isBoss());
    const QString nextStep = bossFight
        ? QString("Next Sector")
        : (currentEncounter >= normalEncountersInSector ? QString("Engage Boss") : QString("Next Wave"));

    if (!hasRewardChoices)
    {
        btnResultPrimary->setText(nextStep);
    }
    else if (selectedRewardIndex >= 0)
    {
        btnResultPrimary->setText("Take Card & " + nextStep);
    }
    else
    {
        btnResultPrimary->setText("Skip & " + nextStep);
    }
}

void BattleWidget::showBattleResult(bool victory,
                                    bool runComplete,
                                    int score,
                                    int totalTurns,
                                    const QString& summary,
                                    const std::vector<Card>& rewardChoices)
{
    lastResultVictory = victory;
    lastResultRunComplete = runComplete;
    lastResultScore = score;

    setPlayerInputEnabled(false);

    const bool bossFight = isBossEncounter() || (enemyShip && enemyShip->isBoss());

    if (victory && runComplete)
    {
        lblResultTitle->setText("VICTORY — GATE SECURED!");
        lblResultTitle->setStyleSheet("color: #ffdf55; font-family: 'Consolas', monospace; font-size: 24px; font-weight: bold; letter-spacing: 2px; background: transparent;");
    }
    else if (victory && bossFight)
    {
        lblResultTitle->setText(QString("SECTOR %1 CLEARED!").arg(currentSector));
        lblResultTitle->setStyleSheet("color: #ffdf55; font-family: 'Consolas', monospace; font-size: 24px; font-weight: bold; letter-spacing: 2px; background: transparent;");
    }
    else if (victory)
    {
        lblResultTitle->setText(
            QString("WAVE %1/%2 CLEARED!").arg(currentEncounter).arg(normalEncountersInSector)
        );
        lblResultTitle->setStyleSheet("color: #52e078; font-family: 'Consolas', monospace; font-size: 24px; font-weight: bold; letter-spacing: 2px; background: transparent;");
    }
    else
    {
        lblResultTitle->setText("HULL BREACHED — DEFEAT");
        lblResultTitle->setStyleSheet("color: #ff6e7a; font-family: 'Consolas', monospace; font-size: 24px; font-weight: bold; letter-spacing: 2px; background: transparent;");
    }

    const QString shipName = playerShip ? QString::fromStdString(playerShip->getName()) : "Unknown";
    const QString stageTag = bossFight
        ? QString("SECTOR %1 (BOSS)").arg(currentSector)
        : QString("SECTOR %1 (WAVE %2/%3)").arg(currentSector).arg(currentEncounter).arg(normalEncountersInSector);

    QString details = QString("PILOT: %1   |   SHIP: %2   |   STAGE: %3   |   TURNS: %4   |   SCORE: %5")
        .arg(pilotCallsign.toUpper())
        .arg(shipName.toUpper())
        .arg(stageTag)
        .arg(totalTurns)
        .arg(score);

    if (!summary.trimmed().isEmpty())
    {
        details += "\n" + summary.trimmed();
    }

    lblResultDetails->setText(details);

    if (victory && !runComplete)
    {
        populateRewardChoices(rewardChoices);
    }
    else
    {
        populateRewardChoices({});
    }
    updateResultPrimaryButtonText();

    resultOverlay->setGeometry(rect());
    resultOverlay->raise();
    resultOverlay->setVisible(true);
}

void BattleWidget::hideBattleResult()
{
    clearRewardLayout();
    if (resultOverlay)
    {
        resultOverlay->setVisible(false);
    }
}

void BattleWidget::refreshHud()
{
    const bool bossFight = isBossEncounter() || (enemyShip && enemyShip->isBoss());
    lblEncounter->setText(
        bossFight
            ? QString("SECTOR %1  •  BOSS FIGHT").arg(currentSector)
            : QString("SECTOR %1  •  WAVE %2 / %3")
                  .arg(currentSector)
                  .arg(currentEncounter)
                  .arg(normalEncountersInSector)
    );
    lblTurn->setText(QString("TURN %1").arg(currentTurn));

    if (playerShip)
    {
        lblPlayerName->setText(QString::fromStdString(playerShip->getName()).toUpper());
        lblPlayerEvasion->setText(QString("EVA %1%").arg(playerShip->getEvasion()));

        barPlayerHull->setRange(0, std::max(1, playerShip->getMaxHull()));
        barPlayerHull->setValue(playerShip->getHull());
        barPlayerHull->setFormat(QString("HULL %1 / %2").arg(playerShip->getHull()).arg(playerShip->getMaxHull()));

        const int shieldMax = std::max(25, playerShip->getShield());
        barPlayerShield->setRange(0, shieldMax);
        barPlayerShield->setValue(playerShip->getShield());
        barPlayerShield->setFormat(QString("SHIELD %1").arg(playerShip->getShield()));

        const int baseMaxEnergy = playerShip->getMaxEnergy() > 0 ? playerShip->getMaxEnergy() : playerMaxEnergy;
        const int displayMaxEnergy = std::max(baseMaxEnergy, playerShip->getEnergy());
        lblEnergy->setText(QString("%1 / %2").arg(playerShip->getEnergy()).arg(displayMaxEnergy));

        lblPlayerStatus->setText(
            customPlayerStatus.isEmpty() ? buildDefaultPlayerPassiveText() : customPlayerStatus
        );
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

        lblEnemyIntent->setText(
            "INTENT: " + QString::fromStdString(enemyShip->getIntent().label)
        );
    }

    updateHandPlayability();
}

// =========================================================================
// 6. DECK COUNTERS & TURN UPDATES
// =========================================================================
void BattleWidget::updateDeckInfo(int drawCount, int discardCount, int exhaustCount)
{
    lblDrawPile->setText(QString("Deck: %1").arg(drawCount));
    lblDiscardPile->setText(QString("Discard: %1").arg(discardCount));
    if (lblExhaustPile)
    {
        lblExhaustPile->setText(QString("Exhaust: %1").arg(exhaustCount));
    }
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
    while (QLayoutItem* item = handLayout->takeAt(0))
    {
        if (QWidget* w = item->widget())
        {
            w->deleteLater();
        }
        delete item;
    }
}

void BattleWidget::applyCardModifiers(CardWidget* cardWidget) const
{
    if (!cardWidget)
    {
        return;
    }

    const Card& card = cardWidget->getCard();
    int bonusPerHit = 0;
    int flatBonus = 0;
    int bonusHits = 0;

    if (card.damage > 0)
    {
        if (card.weaponClass == "Gatling")
        {
            if (const auto* syn = dynamic_cast<const Syn*>(playerShip))
            {
                bonusHits = syn->getBonusGatlingHits();
            }
        }

        if (card.weaponClass == "Missile" && enemyLockOnStacks > 0)
        {
            bonusPerHit += enemyLockOnStacks * GameConfig::combat().lockOnDamagePerStack;
        }

        if (card.specialEffect == "SHIELD_DAMAGE_BONUS" && playerShip)
        {
            flatBonus += (playerShip->getShield() * card.specialValue) / 100;
        }
    }

    cardWidget->setDamageModifiers(bonusPerHit, flatBonus, bonusHits);
}

void BattleWidget::updateHandPlayability()
{
    for (int i = 0; i < handLayout->count(); ++i)
    {
        if (QLayoutItem* item = handLayout->itemAt(i))
        {
            if (auto* cardWidget = qobject_cast<CardWidget*>(item->widget()))
            {
                const bool canAfford = playerInputEnabled
                    && (!playerShip || playerShip->getEnergy() >= cardWidget->getCard().energyCost);
                cardWidget->setPlayable(canAfford);
                applyCardModifiers(cardWidget);
            }
        }
    }
}

void BattleWidget::setHandCards(const std::vector<Card>& handCards)
{
    clearHandLayout();

    if (handCards.empty())
    {
        auto* hint = new QLabel("No cards in hand", handContainer);
        hint->setStyleSheet("color: #7b96b4; font-family: 'Consolas', monospace; font-size: 13px; background: transparent;");
        handLayout->addWidget(hint);
        return;
    }

    const int cardCount = static_cast<int>(handCards.size());
    const int availableWidth = handContainer->width() > 200 ? handContainer->width() : 856;
    int spacing = cardCount <= 5 ? 10 : (cardCount == 6 ? 6 : 4);
    int cardWidth = CardWidget::kDefaultCardWidth;
    if (cardCount * cardWidth + (cardCount - 1) * spacing > availableWidth)
    {
        cardWidth = std::clamp(
            (availableWidth - (cardCount - 1) * spacing) / cardCount,
            104,
            CardWidget::kDefaultCardWidth
        );
    }
    handLayout->setSpacing(spacing);

    for (int i = 0; i < cardCount; ++i)
    {
        const Card& card = handCards[i];
        auto* cardWidget = new CardWidget(card, i, handContainer);
        cardWidget->setCardWidth(cardWidth);
        cardWidget->setPlayable(playerInputEnabled && (!playerShip || playerShip->getEnergy() >= card.energyCost));
        applyCardModifiers(cardWidget);

        connect(cardWidget, &CardWidget::clicked, this, &BattleWidget::cardPlayed);
        handLayout->addWidget(cardWidget);
    }
}
