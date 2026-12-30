//
// Created by Sharo on 24.12.2026.
//

#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "screens/battlewidget.h"
#include "screens/scoreboardwidget.h"
#include "screens/shipselectwidget.h"

#include "core/cards/Deck.h"
#include "core/ships/player/Asgard.h"
#include "core/ships/player/Katana.h"
#include "core/ships/player/Syn.h"

#include <QFrame>
#include <QLabel>
#include <QLineEdit>
#include <QMenuBar>
#include <QSettings>
#include <QStatusBar>
#include <QVBoxLayout>

#include <memory>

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
    auto openShipSelect = [this] {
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

    // --- Ship Selection -> Launch Battle ---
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
        }

        battleWidget->setPilotName(getPilotName());

        // TODO: Hand off run initialization & turn handling to BattleManager once implemented,
        //       and connect battleWidget->cardPlayed & battleWidget->endTurnClicked to it.
        battleWidget->startBattle(std::move(selectedShip));
        ui->stackedWidget->setCurrentWidget(battleWidget);
    });

    // --- Battle Exit & Run Completion -> Scoreboard ---
    connect(battleWidget, &BattleWidget::backToMenuClicked, this, [this] {
        // TODO: Abort/reset BattleManager here once connected.
        battleWidget->hideBattleResult();
        Deck::clear();
        ui->stackedWidget->setCurrentIndex(0);
    });

    connect(battleWidget, &BattleWidget::runFinished, this,
            [this](bool victory, int score, int sectorReached, int turns) {
        ScoreEntry entry;
        entry.pilotName = getPilotName();
        entry.shipName = battleWidget->getPlayerShip()
            ? QString::fromStdString(battleWidget->getPlayerShip()->getName())
            : activeShipName;
        entry.victory = victory;
        entry.sectorReached = sectorReached;
        entry.turns = turns;
        entry.score = score;

        battleWidget->hideBattleResult();
        Deck::clear();
        scoreBoard->addScore(entry);
        ui->stackedWidget->setCurrentWidget(scoreBoard);
    });
}

// =========================================================================
// 2. PILOT CALLSIGN PANEL (Main Menu Name Entry for High Scores)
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
    QSettings settings;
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
// 3. DESTRUCTOR
// =========================================================================
MainWindow::~MainWindow()
{
    persistPilotName();
    delete ui;
}
