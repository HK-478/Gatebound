//
// Created by Sharo on 24.12.2026.
//

#ifndef GATEBOUND_MAINWINDOW_H
#define GATEBOUND_MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>


QT_BEGIN_NAMESPACE

namespace Ui
{
    class MainWindow;
}

QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow* ui;
};


#endif //GATEBOUND_MAINWINDOW_H