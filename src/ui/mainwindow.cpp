//
// Created by Sharo on 24.12.2026.
//

// You may need to build the project (run Qt uic code generator) to get "ui_MainWindow.h" resolved

#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "screens/BattleWidget.h"
#include "screens/shipselectwidget.h"
#include "screens/scoreboardwidget.h"

#include "core/ships/player/Asgard.h"
#include "core/ships/player/Katana.h"
#include "core/ships/player/Syn.h"

#include <memory>


MainWindow::MainWindow(QWidget* parent) :
    QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->mainMenuPage->setFixedSize(1280, 720);
    ui->mainMenuPage->setMaximumSize(1280, 720);
    ui->mainMenuPage->setMinimumSize(1280, 720);
    ui->mainMenuPage->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    statusBar()->setSizeGripEnabled(false);

    ui->mainMenuPage->setAttribute(Qt::WA_StyledBackground, true);
    ui->mainMenuPage->setStyleSheet(
        "#mainMenuPage { border-image: url(:/backgrounds/bg_main_menu.png) 0 0 0 0 stretch stretch; }"
    );

    ui->gvLogo->setStyleSheet(
        "#gvLogo { border-image: url(:/ui/ui_logo_gatebound.png) 0 0 0 0 stretch stretch; }"
    );

    ui->lblMain->setText("Ship names & assets used with permission of Egosoft");
    ui->lblMain->setStyleSheet("color: #c8d8e8; background: transparent;");
    ui->btnStart->setText("Start");
    ui->btnScore->setText("Score");
    ui->btnExit->setText("Exit");

    auto* shipSelect = new ShipSelectWidget;
    auto* scoreBoard = new ScoreBoardWidget;
    auto* battleWidget = new BattleWidget;
    ui->stackedWidget->addWidget(shipSelect);
    ui->stackedWidget->addWidget(scoreBoard);
    ui->stackedWidget->addWidget(battleWidget);

    connect(ui->btnStart, &QPushButton::clicked, this, [this, shipSelect]
    {
        ui->stackedWidget->setCurrentWidget(shipSelect);
    });

    connect(ui->btnScore, &QPushButton::clicked, this, [this, scoreBoard]
    {
        ui->stackedWidget->setCurrentWidget(scoreBoard);
    });

    connect(ui->btnExit, &QPushButton::clicked, this, &MainWindow::close);

    connect(scoreBoard, &ScoreBoardWidget::backClicked, this, [this] {
        ui->stackedWidget->setCurrentIndex(0);
    });

    connect(shipSelect, &ShipSelectWidget::backClicked, this, [this] {
        ui->stackedWidget->setCurrentIndex(0);
    });

    connect(shipSelect, &ShipSelectWidget::shipSelected, this, [this, battleWidget](ShipType type) {
        std::unique_ptr<Ship> selectedShip;
        switch (type)
        {
            case ShipType::Katana:
                selectedShip = std::make_unique<Katana>();
                break;
            case ShipType::Syn:
                selectedShip = std::make_unique<Syn>();
                break;
            case ShipType::Asgard:
                selectedShip = std::make_unique<Asgard>();
                break;
        }

        battleWidget->startBattle(std::move(selectedShip));
        ui->stackedWidget->setCurrentWidget(battleWidget);
    });

    connect(battleWidget, &BattleWidget::backToMenuClicked, this, [this] {
        ui->stackedWidget->setCurrentIndex(0);
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}