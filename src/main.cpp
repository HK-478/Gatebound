#include <QApplication>
#include <QPushButton>
#include "ui/mainwindow.h"

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);
    QPushButton button("Hello world!", nullptr);
    button.resize(800, 600);
    button.show();
    return QApplication::exec();
}
