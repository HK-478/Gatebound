//
// Created by Sharo on 28.12.2026.
//

// You may need to build the project (run Qt uic code generator) to get "ui_CardWidget.h" resolved

#include "cardwidget.h"
#include "ui_CardWidget.h"


CardWidget::CardWidget(QWidget* parent) :
    QWidget(parent), ui(new Ui::CardWidget)
{
    ui->setupUi(this);
}

CardWidget::~CardWidget()
{
    delete ui;
}