//
// Created by Sharo on 28.12.2026.
//

#ifndef GATEBOUND_CARDWIDGET_H
#define GATEBOUND_CARDWIDGET_H

#include <QWidget>


QT_BEGIN_NAMESPACE

namespace Ui
{
    class CardWidget;
}

QT_END_NAMESPACE

class CardWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CardWidget(QWidget* parent = nullptr);
    ~CardWidget() override;

private:
    Ui::CardWidget* ui;
};


#endif //GATEBOUND_CARDWIDGET_H