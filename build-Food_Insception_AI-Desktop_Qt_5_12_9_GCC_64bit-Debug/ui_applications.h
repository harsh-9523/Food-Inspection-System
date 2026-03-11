/********************************************************************************
** Form generated from reading UI file 'applications.ui'
**
** Created by: Qt User Interface Compiler version 5.12.9
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_APPLICATIONS_H
#define UI_APPLICATIONS_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Applications
{
public:

    void setupUi(QWidget *Applications)
    {
        if (Applications->objectName().isEmpty())
            Applications->setObjectName(QString::fromUtf8("Applications"));
        Applications->resize(1138, 790);

        retranslateUi(Applications);

        QMetaObject::connectSlotsByName(Applications);
    } // setupUi

    void retranslateUi(QWidget *Applications)
    {
        Applications->setWindowTitle(QApplication::translate("Applications", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Applications: public Ui_Applications {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_APPLICATIONS_H
