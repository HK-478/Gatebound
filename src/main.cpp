#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include "core/config/GameConfig.h"
#include "ui/mainwindow.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    // Application metadata used by QStandardPaths (high-score storage) & QSettings (saved callsign)
    QCoreApplication::setOrganizationName("Gatebound");
    QCoreApplication::setApplicationName("Gatebound");
    QCoreApplication::setApplicationVersion("0.9");

    // Load central balance config BEFORE building UI (external config.ini next to .exe overrides resource)
    const QString externalConfigPath = QDir(QCoreApplication::applicationDirPath()).filePath("config.ini");
    QFile configFile(QFile::exists(externalConfigPath) ? externalConfigPath : QString(":/data/config.ini"));
    if (configFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        GameConfig::loadFromIni(configFile.readAll().toStdString());
    }

    // Global 8-bit retro-sci-fi styling for buttons, inputs, tooltips, and dialogs
    app.setStyleSheet(
        "QPushButton {"
        "    border: none;"
        "    outline: none;"
        "    background: transparent;"
        "    border-image: url(:/ui/ui_btn_normal.png) 0 0 0 0 stretch stretch;"
        "    color: #d8ecff;"
        "    font-family: 'Consolas', 'Courier New', monospace;"
        "    font-weight: bold;"
        "    font-size: 14px;"
        "    padding: 0px;"
        "}"
        "QPushButton:hover {"
        "    border-image: url(:/ui/ui_btn_hover.png) 0 0 0 0 stretch stretch;"
        "    color: #ffffff;"
        "}"
        "QPushButton:pressed {"
        "    border-image: url(:/ui/ui_btn_pressed.png) 0 0 0 0 stretch stretch;"
        "    color: #ffbe55;"
        "    padding-top: 2px;"
        "}"
        "QPushButton:disabled {"
        "    color: #5b718a;"
        "}"
        "QLineEdit {"
        "    background: rgba(8, 13, 26, 215);"
        "    border: 2px solid #2e5d84;"
        "    border-radius: 3px;"
        "    color: #f0f8ff;"
        "    font-family: 'Consolas', 'Courier New', monospace;"
        "    font-size: 14px;"
        "    font-weight: bold;"
        "    padding: 4px 10px;"
        "    selection-background-color: #28b8eb;"
        "    selection-color: #060b14;"
        "}"
        "QLineEdit:focus {"
        "    border: 2px solid #48dcff;"
        "    background: rgba(12, 22, 42, 235);"
        "}"
        "QToolTip {"
        "    background-color: #091120;"
        "    color: #d8ecff;"
        "    border: 2px solid #3c7ca8;"
        "    padding: 6px 8px;"
        "    font-family: 'Segoe UI', sans-serif;"
        "    font-size: 12px;"
        "}"
        "QMessageBox {"
        "    background-color: #0b1426;"
        "}"
        "QMessageBox QLabel {"
        "    color: #d8ecff;"
        "    font-family: 'Consolas', 'Courier New', monospace;"
        "    font-size: 13px;"
        "}"
        "QMessageBox QPushButton {"
        "    min-width: 96px;"
        "    min-height: 32px;"
        "}"
    );

    MainWindow w;
    w.setFixedSize(1280, 720);
    w.show();

    return app.exec();
}
