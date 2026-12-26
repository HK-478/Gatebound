//
// Created by Sharo on 25.12.2026.
//

#ifndef GATEBOUND_SHIPSELECTWIDGET_H
#define GATEBOUND_SHIPSELECTWIDGET_H

#include <QWidget>


QT_BEGIN_NAMESPACE

namespace Ui
{
    class ShipSelectWidget;
}

QT_END_NAMESPACE

class ShipSelectWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ShipSelectWidget(QWidget* parent = nullptr);
    ~ShipSelectWidget() override;

signals:
    void backClicked();

private:
    Ui::ShipSelectWidget* ui;
};


#endif //GATEBOUND_SHIPSELECTWIDGET_H