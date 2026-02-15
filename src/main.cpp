#include <QApplication>
#include "ui/MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    qRegisterMetaType<DroneState>("DroneState");
    MainWindow w;
    w.show();
    return a.exec();
}