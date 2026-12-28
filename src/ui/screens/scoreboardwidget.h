//
// Created by hendrikkr on 26.12.2026.
//

#ifndef GATEBOUND_SCOREBOARDWIDGET_H
#define GATEBOUND_SCOREBOARDWIDGET_H

#include <QWidget>


QT_BEGIN_NAMESPACE

namespace Ui {
    class ScoreBoardWidget;
}

QT_END_NAMESPACE

class ScoreBoardWidget : public QWidget {
    Q_OBJECT

public:
    explicit ScoreBoardWidget(QWidget *parent = nullptr);

    ~ScoreBoardWidget() override;

signals:
    void backClicked();

private:
    Ui::ScoreBoardWidget *ui;
};


#endif //GATEBOUND_SCOREBOARDWIDGET_H
