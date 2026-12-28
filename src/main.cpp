#include <QApplication>
#include "ui/mainwindow.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    app.setStyleSheet(
        "QPushButton {"
        "    border: none;"
        "    outline: none;"
        "    background: transparent;"
        "    border-image: url(:/ui/ui_btn_normal.png) 0 0 0 0 stretch stretch;"
        "    color: #d8ecff;"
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
    );

    MainWindow w;
    w.resize(1280, 720);
    w.show();

    return app.exec();
}
