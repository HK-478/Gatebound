//
// Created by Sharo on 24.12.2026.
//

#ifndef GATEBOUND_MAINWINDOW_H
#define GATEBOUND_MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QtGlobal>
#include <memory>

class BattleManager;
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
// MAIN WINDOW (Root Screen Router, BattleManager Bridge & Score Handoff)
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

    // BattleManager <-> BattleWidget synchronization & combat event handlers
    void syncBattleUi();
    void handleCardPlayed(int handIndex);
    void handleEndTurn();
    void handleNextEncounter(int selectedRewardIndex);
    void abortActiveRun();

    Ui::MainWindow* ui = nullptr;
    QLineEdit* lePilotName = nullptr;

    ShipSelectWidget* shipSelect = nullptr;
    ScoreBoardWidget* scoreBoard = nullptr;
    BattleWidget* battleWidget = nullptr;

    std::unique_ptr<BattleManager> battleManager;
    QString activeShipName;
    quint64 activeRunToken = 0;
};


#endif //GATEBOUND_MAINWINDOW_H
