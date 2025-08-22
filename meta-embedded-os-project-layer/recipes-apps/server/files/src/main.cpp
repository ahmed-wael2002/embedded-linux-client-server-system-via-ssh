#include "serverwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    ServerWindow w;
    w.setWindowTitle("Server Application");
    w.resize(300, 200);
    w.show();
    return a.exec();
} 