#include "medicalcenter.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MedicalCenter w;
    w.show();
    return QCoreApplication::exec();
}
