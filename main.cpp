#include "randommap.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    RandomMap w;
    w.show();
    return a.exec();
}
