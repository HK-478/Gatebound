//
// Created by hendrikkr on 26.12.2026.
//

// You may need to build the project (run Qt uic code generator) to get "ui_ScoreBoardWidget.h" resolved

#include "scoreboardwidget.h"
#include "ui_scoreboardwidget.h"
#include <QPushButton>


ScoreBoardWidget::ScoreBoardWidget(QWidget *parent) : QWidget(parent), ui(new Ui::ScoreBoardWidget) {
    ui->setupUi(this);

    setAttribute(Qt::WA_StyledBackground, true);
    setStyleSheet(
        "#ScoreBoardWidget { border-image: url(:/backgrounds/bg_scoreboard.png) 0 0 0 0 stretch stretch; }"
    );

    ui->pbtnBack->setText("Back");

    connect(ui->pbtnBack, &QPushButton::clicked, this, &ScoreBoardWidget::backClicked);
}

ScoreBoardWidget::~ScoreBoardWidget() {
    delete ui;
}
