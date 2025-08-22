#include "clientwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    ClientWindow w;
    w.setWindowTitle("Client Application");
    w.resize(300, 200);
    w.show();
    return a.exec();
} 