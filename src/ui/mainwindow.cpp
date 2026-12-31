//
// Created by Sharo on 24.12.2026.
//

#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "screens/battlewidget.h"
#include "screens/scoreboardwidget.h"
#include "screens/shipselectwidget.h"

#include "core/battle/BattleManager.h"
#include "core/cards/Deck.h"
#include "core/config/GameConfig.h"
#include "core/ships/player/Asgard.h"
#include "core/ships/player/Katana.h"
#include "core/ships/player/Syn.h"

#include <QColor>
#include <QFile>
#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QMenuBar>
#include <QSettings>
#include <QStatusBar>
#include <QStringList>
#include <QTimer>
#include <QVBoxLayout>

#include <memory>
#include <utility>

namespace
{
constexpr int kEnemyTurnDelayMs = 420;

std::string loadEmbeddedCardsCsv()
{
    QFile file(":/data/cards.csv");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return {};
    }
    return file.readAll().toStdString();
}
} // namespace

// =========================================================================
// 1. CONSTRUCTOR (Main Menu Styling, Callsign Input & Screen Routing)
// =========================================================================
MainWindow::MainWindow(QWidget* parent) :
    QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Hide empty chrome bars so all 1280x720 pixel-art screens render edge-to-edge
    if (menuBar()) menuBar()->hide();
    if (statusBar()) statusBar()->hide();

    setFixedSize(1280, 720);
    ui->mainMenuPage->setFixedSize(1280, 720);
    ui->mainMenuPage->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    ui->mainMenuPage->setAttribute(Qt::WA_StyledBackground, true);
    ui->mainMenuPage->setStyleSheet(
        "#mainMenuPage { border-image: url(:/backgrounds/bg_main_menu.png) 0 0 0 0 stretch stretch; }"
    );

    ui->gvLogo->setStyleSheet(
        "#gvLogo { border-image: url(:/ui/ui_logo_gatebound.png) 0 0 0 0 stretch stretch; }"
    );

    ui->lblMain->setText("Ship names & assets used with permission of Egosoft");
    ui->lblMain->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    ui->lblMain->setStyleSheet(
        "color: #a8c2dc;"
        "font-family: 'Consolas', 'Courier New', monospace;"
        "font-size: 11px;"
        "background: transparent;"
    );

    ui->btnStart->setText("Start");
    ui->btnScore->setText("Scoreboard");
    ui->btnExit->setText("Exit");

    setupCallsignPanel();

    // Build and register all screens in the root QStackedWidget
    shipSelect = new ShipSelectWidget(this);
    scoreBoard = new ScoreBoardWidget(this);
    battleWidget = new BattleWidget(this);
    ui->stackedWidget->addWidget(shipSelect);
    ui->stackedWidget->addWidget(scoreBoard);
    ui->stackedWidget->addWidget(battleWidget);

    // --- Main Menu Navigation ---
    const auto openShipSelect = [this] {
        persistPilotName();
        shipSelect->setPilotName(getPilotName());
        ui->stackedWidget->setCurrentWidget(shipSelect);
    };

    connect(ui->btnStart, &QPushButton::clicked, this, openShipSelect);
    connect(lePilotName, &QLineEdit::returnPressed, this, openShipSelect);

    connect(ui->btnScore, &QPushButton::clicked, this, [this] {
        persistPilotName();
        scoreBoard->refreshScores();
        ui->stackedWidget->setCurrentWidget(scoreBoard);
    });

    connect(ui->btnExit, &QPushButton::clicked, this, [this] {
        persistPilotName();
        close();
    });

    // --- Sub-Screen Return Signals ---
    connect(scoreBoard, &ScoreBoardWidget::backClicked, this, [this] {
        ui->stackedWidget->setCurrentIndex(0);
    });

    connect(shipSelect, &ShipSelectWidget::backClicked, this, [this] {
        ui->stackedWidget->setCurrentIndex(0);
    });

    // --- Ship Selection -> Initialize BattleManager & Launch Run ---
    connect(shipSelect, &ShipSelectWidget::shipSelected, this, [this](ShipType type) {
        std::unique_ptr<Ship> selectedShip;
        switch (type)
        {
            case ShipType::Katana:
                selectedShip = std::make_unique<Katana>();
                activeShipName = "Katana";
                break;
            case ShipType::Syn:
                selectedShip = std::make_unique<Syn>();
                activeShipName = "Syn";
                break;
            case ShipType::Asgard:
                selectedShip = std::make_unique<Asgard>();
                activeShipName = "Asgard";
                break;
            default:
                selectedShip = std::make_unique<Katana>();
                activeShipName = "Katana";
                break;
        }

        ++activeRunToken;
        battleManager = std::make_unique<BattleManager>();
        battleManager->startRun(std::move(selectedShip), loadEmbeddedCardsCsv());

        battleWidget->setPilotName(getPilotName());
        battleWidget->bindBattle(
            battleManager->getPlayerShip(),
            battleManager->getEnemyShip(),
            battleManager->getCurrentSector(),
            battleManager->getCurrentEncounter(),
            battleManager->getNormalEncountersPerSector()
        );
        syncBattleUi();
        ui->stackedWidget->setCurrentWidget(battleWidget);
    });

    // --- Battle Combat Loop Signals -> BattleManager ---
    connect(battleWidget, &BattleWidget::cardPlayed, this, &MainWindow::handleCardPlayed);
    connect(battleWidget, &BattleWidget::endTurnClicked, this, &MainWindow::handleEndTurn);
    connect(battleWidget, &BattleWidget::nextEncounterRequested, this, &MainWindow::handleNextEncounter);

    // --- Battle Exit & Run Completion -> Scoreboard ---
    connect(battleWidget, &BattleWidget::backToMenuClicked, this, [this] {
        abortActiveRun();
        ui->stackedWidget->setCurrentIndex(0);
    });

    connect(battleWidget, &BattleWidget::runFinished, this, [this] {
        const RunResult result = battleManager ? battleManager->getRunResult() : RunResult{};

        ScoreEntry entry;
        entry.pilotName = getPilotName();
        entry.shipName = result.shipName.empty()
            ? activeShipName
            : QString::fromStdString(result.shipName);
        entry.victory = result.victory;
        entry.sectorReached = result.sectorReached;
        entry.turns = result.totalTurns;
        entry.score = result.score;

        abortActiveRun();
        scoreBoard->addScore(entry);
        ui->stackedWidget->setCurrentWidget(scoreBoard);
    });
}

// =========================================================================
// 2. BATTLE MANAGER <-> BATTLE WIDGET BRIDGE
// =========================================================================
void MainWindow::syncBattleUi()
{
    if (!battleManager || !battleWidget)
    {
        return;
    }

    Ship* pship = battleManager->getPlayerShip();
    QStringList statusParts;
    if (const auto* katana = dynamic_cast<const Katana*>(pship))
    {
        statusParts << QString("POINT DEFENSE: -%1 DMG/HIT").arg(katana->getPointDefence());
    }
    else if (const auto* syn = dynamic_cast<const Syn*>(pship))
    {
        statusParts << QString("GATLING BARRAGE: %1 (+%2 HIT)")
                           .arg(syn->getGatlingBarrage())
                           .arg(syn->getBonusGatlingHits());
    }
    else if (const auto* asgard = dynamic_cast<const Asgard*>(pship))
    {
        statusParts << QString("SHIELD BOOST: +%1/TURN").arg(asgard->getShieldBoost());
    }

    if (battleManager->getMissileIntercepts() > 0)
    {
        statusParts << QString("CIWS x%1").arg(battleManager->getMissileIntercepts());
    }
    if (battleManager->getBeamOverloaded())
    {
        statusParts << QString("BEAM OVERLOAD (-%1 NRG NEXT)")
                           .arg(GameConfig::combat().overloadBeamEnergyPenalty);
    }

    battleWidget->setTurnNumber(battleManager->getCurrentTurn());
    battleWidget->updatePlayerStatus(statusParts.join("  |  "));
    battleWidget->updateEnemyStatus(battleManager->getEnemyLockOn());
    battleWidget->updateDeckInfo(
        static_cast<int>(Deck::deck.size()),
        static_cast<int>(Deck::discard.size()),
        static_cast<int>(Deck::exhaust.size())
    );
    battleWidget->setHandCards(Deck::hand);
    battleWidget->setPlayerInputEnabled(battleManager->getBattleState() == BattleState::PlayerTurn);
    battleWidget->refreshHud();
}

void MainWindow::handleCardPlayed(int handIndex)
{
    if (!battleManager || battleManager->getBattleState() != BattleState::PlayerTurn)
    {
        return;
    }

    if (!battleManager->playCard(handIndex))
    {
        return;
    }

    const CardPlayReport& report = battleManager->getLastCardPlayReport();
    const Card& card = report.card;

    // 1. Visual weapon & floating-number feedback
    if (report.totalHitsAttempted > 0)
    {
        battleWidget->playWeaponEffect(QString::fromStdString(card.weaponClass), true);
        const int totalDmg = report.totalShieldAbsorbed + report.totalHullDamage;
        if (totalDmg > 0)
        {
            battleWidget->spawnFloatingText(QString("-%1").arg(totalDmg), QColor("#ff6e7a"), true);
        }
        else if (report.hitsDodged > 0)
        {
            battleWidget->spawnFloatingText("EVADED!", QColor("#7eeeff"), true);
        }
    }

    if (card.shield > 0)
    {
        battleWidget->spawnFloatingText(QString("+%1 SHD").arg(card.shield), QColor("#48dcff"), false);
    }
    else if (card.hullRepair > 0)
    {
        battleWidget->spawnFloatingText(QString("+%1 HULL").arg(card.hullRepair), QColor("#52e078"), false);
    }
    else if (card.evasion > 0)
    {
        battleWidget->spawnFloatingText(QString("+%1% EVA").arg(card.evasion), QColor("#6ef5c8"), false);
    }
    else if (card.energyGain > 0)
    {
        battleWidget->spawnFloatingText(QString("+%1 NRG").arg(card.energyGain), QColor("#ffdf55"), false);
    }

    // 2. Tactical combat banner summary
    QStringList logParts;
    logParts << QString("PLAYED %1").arg(QString::fromStdString(card.name).toUpper());
    if (report.totalHitsAttempted > 0)
    {
        const int totalDmg = report.totalShieldAbsorbed + report.totalHullDamage;
        if (report.hitsLanded > 0 && report.hitsDodged > 0)
        {
            logParts << QString("%1 DMG (%2 HIT, %3 EVADED)")
                            .arg(totalDmg)
                            .arg(report.hitsLanded)
                            .arg(report.hitsDodged);
        }
        else if (report.hitsLanded > 0)
        {
            logParts << QString("%1 DMG (%2 HIT%3)")
                            .arg(totalDmg)
                            .arg(report.hitsLanded)
                            .arg(report.hitsLanded > 1 ? "S" : "");
        }
        else
        {
            logParts << "TARGET EVADED ALL HITS!";
        }
    }
    if (card.shield > 0)      logParts << QString("+%1 SHIELD").arg(card.shield);
    if (card.evasion > 0)     logParts << QString("+%1% EVA").arg(card.evasion);
    if (card.hullRepair > 0)  logParts << QString("+%1 HULL").arg(card.hullRepair);
    if (card.drawCards > 0)   logParts << QString("DRAW %1").arg(card.drawCards);
    battleWidget->showCombatMessage(logParts.join("  //  "), QColor("#d8ecff"));

    // 3. Refresh UI & check for Victory / RunComplete
    syncBattleUi();

    const BattleState state = battleManager->getBattleState();
    if (state == BattleState::Victory || state == BattleState::RunComplete)
    {
        const bool runComplete = (state == BattleState::RunComplete);
        QString summary;
        if (runComplete)
        {
            summary = "ALL 3 SECTORS SECURED — XENON BATTLESHIP DESTROYED!";
        }
        else if (battleManager->isBossEncounter())
        {
            summary = QString("SECTOR %1 BOSS DESTROYED! HULL REPAIRS (+%2%) READY FOR JUMP TO SECTOR %3.")
                          .arg(battleManager->getCurrentSector())
                          .arg(GameConfig::combat().sectorRepairPercent)
                          .arg(battleManager->getCurrentSector() + 1);
        }
        else
        {
            const bool nextIsBoss = (battleManager->getCurrentEncounter() >= battleManager->getNormalEncountersPerSector());
            summary = nextIsBoss
                ? QString("ALL SECTOR %1 PATROLS CLEARED! FIELD REPAIR (+%2%) — BOSS INCOMING!")
                      .arg(battleManager->getCurrentSector())
                      .arg(GameConfig::combat().encounterRepairPercent)
                : QString("HOSTILE DESTROYED! FIELD REPAIR (+%1%) BEFORE NEXT WAVE.")
                      .arg(GameConfig::combat().encounterRepairPercent);
        }

        battleWidget->showBattleResult(
            true,
            runComplete,
            battleManager->getScore(),
            battleManager->getTotalTurns(),
            summary,
            battleManager->getPendingRewardChoices()
        );
    }
}

void MainWindow::handleEndTurn()
{
    if (!battleManager || !battleManager->beginEnemyTurn())
    {
        return;
    }

    const EnemyShip* eship = battleManager->getEnemyShip();
    const QString intentText = eship
        ? QString::fromStdString(eship->getIntent().label).toUpper()
        : QString("EXECUTING MANEUVER");

    battleWidget->setPlayerInputEnabled(false);
    battleWidget->setHandCards(Deck::hand);
    battleWidget->updateDeckInfo(
        static_cast<int>(Deck::deck.size()),
        static_cast<int>(Deck::discard.size()),
        static_cast<int>(Deck::exhaust.size())
    );
    battleWidget->showCombatMessage("ENEMY TURN  //  " + intentText, QColor("#ffca55"));

    const quint64 runToken = activeRunToken;
    QTimer::singleShot(kEnemyTurnDelayMs, this, [this, runToken] {
        if (runToken != activeRunToken || !battleManager)
        {
            return;
        }

        const EnemyActionReport report = battleManager->executeEnemyTurn();

        // Enemy visual feedback
        if (report.intent.damage > 0 && report.intent.hits > 0)
        {
            battleWidget->playWeaponEffect("Laser", false);
            const int totalTaken = report.totalShieldAbsorbed + report.totalHullDamage;
            if (totalTaken > 0)
            {
                battleWidget->spawnFloatingText(QString("-%1").arg(totalTaken), QColor("#ff6e7a"), false);
            }
            else if (report.blockedHits > 0 && report.hitsDodged == 0)
            {
                battleWidget->spawnFloatingText("INTERCEPTED!", QColor("#7eeeff"), false);
            }
            else if (report.hitsDodged > 0)
            {
                battleWidget->spawnFloatingText("EVADED!", QColor("#6ef5c8"), false);
            }
            else
            {
                battleWidget->spawnFloatingText("DEFLECTED!", QColor("#48dcff"), false);
            }
        }

        if (report.shieldGained > 0)
        {
            battleWidget->spawnFloatingText(QString("+%1 SHD").arg(report.shieldGained), QColor("#48dcff"), true);
        }
        else if (report.hullHealed > 0)
        {
            battleWidget->spawnFloatingText(QString("+%1 HULL").arg(report.hullHealed), QColor("#52e078"), true);
        }

        QStringList logParts;
        logParts << QString("ENEMY: %1").arg(QString::fromStdString(report.intent.label).toUpper());
        if (report.blockedHits > 0)  logParts << QString("%1 INTERCEPTED").arg(report.blockedHits);
        if (report.hitsDodged > 0)   logParts << QString("%1 EVADED").arg(report.hitsDodged);
        if (report.totalHullDamage > 0)
            logParts << QString("-%1 HULL").arg(report.totalHullDamage);
        else if (report.totalShieldAbsorbed > 0)
            logParts << QString("-%1 SHIELD").arg(report.totalShieldAbsorbed);

        syncBattleUi();

        if (battleManager->getBattleState() == BattleState::Defeat)
        {
            battleWidget->showCombatMessage("HULL INTEGRITY CRITICAL — VESSEL LOST", QColor("#ff6e7a"));
            battleWidget->showBattleResult(
                false,
                true,
                battleManager->getScore(),
                battleManager->getTotalTurns(),
                "YOUR VESSEL WAS DESTROYED IN COMBAT."
            );
            return;
        }

        logParts << QString("TURN %1 — YOUR MOVE").arg(battleManager->getCurrentTurn());
        battleWidget->showCombatMessage(logParts.join("  //  "), QColor("#7eeeff"));
    });
}

void MainWindow::handleNextEncounter(int selectedRewardIndex)
{
    if (!battleManager || battleManager->getBattleState() != BattleState::Victory)
    {
        return;
    }

    if (selectedRewardIndex >= 0)
    {
        battleManager->selectRewardCard(selectedRewardIndex);
    }
    else
    {
        battleManager->skipReward();
    }

    battleManager->advanceToNextEncounter();
    if (battleManager->getBattleState() == BattleState::RunComplete)
    {
        battleWidget->showBattleResult(
            true,
            true,
            battleManager->getScore(),
            battleManager->getTotalTurns(),
            "ALL SECTORS SECURED!"
        );
        return;
    }

    battleWidget->bindBattle(
        battleManager->getPlayerShip(),
        battleManager->getEnemyShip(),
        battleManager->getCurrentSector(),
        battleManager->getCurrentEncounter(),
        battleManager->getNormalEncountersPerSector()
    );
    syncBattleUi();
}

void MainWindow::abortActiveRun()
{
    ++activeRunToken;
    battleWidget->hideBattleResult();
    battleWidget->bindBattle(nullptr, nullptr);
    battleManager.reset();
    Deck::clear();
}

// =========================================================================
// 3. PILOT CALLSIGN PANEL (Main Menu Name Entry for High Scores)
// =========================================================================
void MainWindow::setupCallsignPanel()
{
    auto* callsignPanel = new QFrame(ui->mainMenuPage);
    callsignPanel->setObjectName("callsignPanel");
    callsignPanel->setGeometry(465, 224, 350, 84);
    callsignPanel->setStyleSheet(
        "#callsignPanel { border-image: url(:/ui/ui_panel_frame.png) 16 16 16 16 stretch stretch; }"
    );

    auto* layout = new QVBoxLayout(callsignPanel);
    layout->setContentsMargins(18, 10, 18, 12);
    layout->setSpacing(6);

    auto* lblCallsign = new QLabel("PILOT CALLSIGN (FOR SCOREBOARD)", callsignPanel);
    lblCallsign->setAlignment(Qt::AlignCenter);
    lblCallsign->setStyleSheet(
        "color: #7eeeff;"
        "font-family: 'Consolas', 'Courier New', monospace;"
        "font-size: 11px;"
        "font-weight: bold;"
        "letter-spacing: 1px;"
        "background: transparent;"
    );

    lePilotName = new QLineEdit(callsignPanel);
    lePilotName->setObjectName("lePilotName");
    lePilotName->setMaxLength(18);
    lePilotName->setAlignment(Qt::AlignCenter);
    lePilotName->setPlaceholderText("Enter callsign...");
    lePilotName->setToolTip("Your pilot callsign will be saved with your runs on the Scoreboard.");

    // Restore the last used callsign across sessions so players don't have to retype it
    const QSettings settings;
    const QString savedName = settings.value("pilot/callsign", "").toString().trimmed();
    if (!savedName.isEmpty())
    {
        lePilotName->setText(savedName);
    }

    layout->addWidget(lblCallsign);
    layout->addWidget(lePilotName);
}

QString MainWindow::getPilotName() const
{
    if (!lePilotName)
    {
        return "Commander";
    }

    const QString trimmed = lePilotName->text().trimmed();
    return trimmed.isEmpty() ? QString("Commander") : trimmed;
}

void MainWindow::persistPilotName() const
{
    if (!lePilotName)
    {
        return;
    }

    QSettings settings;
    settings.setValue("pilot/callsign", lePilotName->text().trimmed());
}

// =========================================================================
// 4. DESTRUCTOR
// =========================================================================
MainWindow::~MainWindow()
{
    ++activeRunToken;
    persistPilotName();
    delete ui;
}
