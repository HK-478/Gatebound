//
// Created by Sharo on 25.12.2026.
//

// You may need to build the project (run Qt uic code generator) to get "ui_ShipSelectWidget.h" resolved

#include "shipselectwidget.h"

#include <QPushButton>

#include "ui_shipselectwidget.h"


ShipSelectWidget::ShipSelectWidget(QWidget* parent) :
    QWidget(parent), ui(new Ui::ShipSelectWidget)
{
    ui->setupUi(this);

    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet(
        "#ShipSelectWidget { border-image: url(:/backgrounds/bg_ship_select.png) 0 0 0 0 stretch stretch; }"
    );

    ui->pbtnBack->setText(tr("Back"));
    ui->pbtnSelectKatana->setText(tr("Select"));
    ui->pbtnSelectSyn->setText(tr("Select"));
    ui->pbtnSelectAsgard->setText(tr("Select"));

    connect(ui->pbtnBack, &QPushButton::clicked, this, &ShipSelectWidget::backClicked);
}

ShipSelectWidget::~ShipSelectWidget()
{
    delete ui;
}