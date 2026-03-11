/********************************************************************************
** Form generated from reading UI file 'applicationmanager.ui'
**
** Created by: Qt User Interface Compiler version 5.12.9
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_APPLICATIONMANAGER_H
#define UI_APPLICATIONMANAGER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_applicationmanager
{
public:

    void setupUi(QWidget *applicationmanager)
    {
        if (applicationmanager->objectName().isEmpty())
            applicationmanager->setObjectName(QString::fromUtf8("applicationmanager"));
        applicationmanager->resize(1058, 695);

        retranslateUi(applicationmanager);

        QMetaObject::connectSlotsByName(applicationmanager);
    } // setupUi

    void retranslateUi(QWidget *applicationmanager)
    {
        applicationmanager->setWindowTitle(QApplication::translate("applicationmanager", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class applicationmanager: public Ui_applicationmanager {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_APPLICATIONMANAGER_H
