//
// Created by Sharo on 25.12.2026.
//

// You may need to build the project (run Qt uic code generator) to get "ui_ShipSelectWidget.h" resolved

#include "shipselectwidget.h"

#include <QPushButton>

#include "ui_ShipSelectWidget.h"


ShipSelectWidget::ShipSelectWidget(QWidget* parent) :
    QWidget(parent), ui(new Ui::ShipSelectWidget)
{
    ui->setupUi(this);

    ui->pbtnBack->setText(tr("Back"));

    connect(ui->pbtnBack, &QPushButton::clicked, this, &ShipSelectWidget::backClicked);
}

ShipSelectWidget::~ShipSelectWidget()
{
    delete ui;
}