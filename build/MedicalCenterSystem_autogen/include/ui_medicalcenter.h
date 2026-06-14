/********************************************************************************
** Form generated from reading UI file 'medicalcenter.ui'
**
** Created by: Qt User Interface Compiler version 6.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MEDICALCENTER_H
#define UI_MEDICALCENTER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MedicalCenter
{
public:
    QWidget *centralwidget;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MedicalCenter)
    {
        if (MedicalCenter->objectName().isEmpty())
            MedicalCenter->setObjectName("MedicalCenter");
        MedicalCenter->resize(800, 600);
        centralwidget = new QWidget(MedicalCenter);
        centralwidget->setObjectName("centralwidget");
        MedicalCenter->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MedicalCenter);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 23));
        MedicalCenter->setMenuBar(menubar);
        statusbar = new QStatusBar(MedicalCenter);
        statusbar->setObjectName("statusbar");
        MedicalCenter->setStatusBar(statusbar);

        retranslateUi(MedicalCenter);

        QMetaObject::connectSlotsByName(MedicalCenter);
    } // setupUi

    void retranslateUi(QMainWindow *MedicalCenter)
    {
        MedicalCenter->setWindowTitle(QCoreApplication::translate("MedicalCenter", "MedicalCenter", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MedicalCenter: public Ui_MedicalCenter {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MEDICALCENTER_H
