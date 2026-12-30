//
// Created by Sharo on 25.12.2026.
//

#ifndef GATEBOUND_SHIPSELECTWIDGET_H
#define GATEBOUND_SHIPSELECTWIDGET_H

#include <QWidget>

// Forward declarations avoid unnecessary header includes in this header file
class QFrame;
class QGraphicsView;
class QLabel;
class QListView;
class Ship;

// =========================================================================
// 1. SHIP SELECTION ENUM (Passed via Signal to MainWindow)
// =========================================================================
enum class ShipType
{
    Katana,
    Syn,
    Asgard
};

QT_BEGIN_NAMESPACE

namespace Ui
{
    class ShipSelectWidget;
}

QT_END_NAMESPACE

// =========================================================================
// 2. SHIP SELECT WIDGET (Screen 1: Preview & Choose a Player Ship)
// =========================================================================
class ShipSelectWidget : public QWidget
{
    Q_OBJECT // Required macro so Qt's Meta-Object Compiler (MOC) enables signals/slots

public:
    explicit ShipSelectWidget(QWidget* parent = nullptr);
    ~ShipSelectWidget() override;

    // Updates the header banner with the pilot callsign entered on the Main Menu
    void setPilotName(const QString& pilotName);

signals:
    // Emitted when the user clicks "Back" to return to the Main Menu
    void backClicked();

    // Emitted when the user selects one of the three playable ships
    void shipSelected(ShipType shipType);

private:
    // Helper that styles one ship card, renders its 8-bit sprite, and lists its stats
    void setupShipCard(QFrame* frame,
                       QGraphicsView* view,
                       QListView* listView,
                       const Ship& ship,
                       const QString& shipClass,
                       const QString& specialInfo);

    // Pointer to the widgets created in Qt Designer (shipselectwidget.ui)
    Ui::ShipSelectWidget* ui;
    QLabel* lblHeader = nullptr;
    QLabel* lblPilotBanner = nullptr;
};


#endif //GATEBOUND_SHIPSELECTWIDGET_H
