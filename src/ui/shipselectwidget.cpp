//
// Created by Sharo on 25.12.2026.
//

// You may need to build the project (run Qt uic code generator) to get "ui_ShipSelectWidget.h" resolved

#include "shipselectwidget.h"
#include "ui_ShipSelectWidget.h"


ShipSelectWidget::ShipSelectWidget(QWidget* parent) :
    QWidget(parent), ui(new Ui::ShipSelectWidget)
{
    ui->setupUi(this);
}

ShipSelectWidget::~ShipSelectWidget()
{
    delete ui;
}