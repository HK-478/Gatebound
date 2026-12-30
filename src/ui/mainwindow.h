//
// Created by Sharo on 24.12.2026.
//

#ifndef GATEBOUND_MAINWINDOW_H
#define GATEBOUND_MAINWINDOW_H

#include <QMainWindow>
#include <QString>

class BattleWidget;
class QLineEdit;
class ScoreBoardWidget;
class ShipSelectWidget;

QT_BEGIN_NAMESPACE

namespace Ui
{
    class MainWindow;
}

QT_END_NAMESPACE

// =========================================================================
// MAIN WINDOW (Root Screen Router, Pilot Callsign Input & Score Handoff)
// =========================================================================
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

    // Returns the trimmed pilot callsign entered on the Main Menu (defaults to "Commander")
    QString getPilotName() const;

private:
    void setupCallsignPanel();
    void persistPilotName() const;

    Ui::MainWindow* ui = nullptr;
    QLineEdit* lePilotName = nullptr;

    ShipSelectWidget* shipSelect = nullptr;
    ScoreBoardWidget* scoreBoard = nullptr;
    BattleWidget* battleWidget = nullptr;

    QString activeShipName;

    // TODO: Store std::unique_ptr<BattleManager> battleManager here once BattleManager
    //       is implemented and connect battleWidget->cardPlayed / endTurnClicked to it.
};


#endif //GATEBOUND_MAINWINDOW_H
