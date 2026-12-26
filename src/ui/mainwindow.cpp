//
// Created by Sharo on 24.12.2026.
//

// You may need to build the project (run Qt uic code generator) to get "ui_MainWindow.h" resolved

#include "mainwindow.h"
#include "ui_MainWindow.h"
#include "shipselectwidget.h"
#include "scoreboardwidget.h"


MainWindow::MainWindow(QWidget* parent) :
    QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    ui->lblMain->setText("Ship names & assets used with permission of Egosoft");
    ui->btnStart->setText("Start");
    ui->btnScore->setText("Score");
    ui->btnExit->setText("Exit");

    auto* shipSelect = new ShipSelectWidget;
    auto* scoreBoard = new ScoreBoardWidget;
    ui->stackedWidget->addWidget(shipSelect);
    ui->stackedWidget->addWidget(scoreBoard);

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
}

MainWindow::~MainWindow()
{
    delete ui;
}