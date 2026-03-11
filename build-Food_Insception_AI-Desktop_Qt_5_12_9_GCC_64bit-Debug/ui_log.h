/********************************************************************************
** Form generated from reading UI file 'log.ui'
**
** Created by: Qt User Interface Compiler version 5.12.9
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOG_H
#define UI_LOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Log
{
public:
    QVBoxLayout *verticalLayout;
    QFrame *frameHeader_2;
    QHBoxLayout *horizontalLayout_5;
    QPushButton *btnClose;
    QPushButton *btnBack;
    QSpacerItem *horizontalSpacer_5;
    QLabel *label_6;
    QSpacerItem *horizontalSpacer_6;
    QPushButton *backButton;
    QFrame *headerFrame;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout;
    QLabel *lblTitle;
    QSpacerItem *horizontalSpacer;
    QPushButton *btnRefresh;
    QPushButton *btnClear;
    QPushButton *btnExport;
    QLabel *lblSubtitle;
    QFrame *filterFrame;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label;
    QComboBox *levelFilter;
    QSpacerItem *horizontalSpacer_2;
    QLabel *label_2;
    QLineEdit *searchEdit;
    QSpacerItem *horizontalSpacer_3;
    QTableWidget *logTable;
    QFrame *statusFrame;
    QHBoxLayout *horizontalLayout_3;
    QLabel *lblTotalLogs;
    QSpacerItem *horizontalSpacer_4;
    QLabel *lblLastUpdated;
    QFrame *Footer;
    QHBoxLayout *horizontalLayout_4;
    QLabel *footerLeft;
    QSpacerItem *horizontalSpacer_footer;
    QLabel *lblDateTime;
    QSpacerItem *horizontalSpacer_7;
    QLabel *footerRight;

    void setupUi(QWidget *Log)
    {
        if (Log->objectName().isEmpty())
            Log->setObjectName(QString::fromUtf8("Log"));
        Log->resize(1200, 800);
        verticalLayout = new QVBoxLayout(Log);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        frameHeader_2 = new QFrame(Log);
        frameHeader_2->setObjectName(QString::fromUtf8("frameHeader_2"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(frameHeader_2->sizePolicy().hasHeightForWidth());
        frameHeader_2->setSizePolicy(sizePolicy);
        frameHeader_2->setMinimumSize(QSize(0, 100));
        frameHeader_2->setMaximumSize(QSize(16777215, 110));
        frameHeader_2->setFrameShape(QFrame::NoFrame);
        horizontalLayout_5 = new QHBoxLayout(frameHeader_2);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        btnClose = new QPushButton(frameHeader_2);
        btnClose->setObjectName(QString::fromUtf8("btnClose"));
        QSizePolicy sizePolicy1(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(btnClose->sizePolicy().hasHeightForWidth());
        btnClose->setSizePolicy(sizePolicy1);
        btnClose->setMinimumSize(QSize(68, 68));
        btnClose->setMaximumSize(QSize(68, 68));
        btnClose->setCursor(QCursor(Qt::PointingHandCursor));

        horizontalLayout_5->addWidget(btnClose);

        btnBack = new QPushButton(frameHeader_2);
        btnBack->setObjectName(QString::fromUtf8("btnBack"));
        sizePolicy1.setHeightForWidth(btnBack->sizePolicy().hasHeightForWidth());
        btnBack->setSizePolicy(sizePolicy1);
        btnBack->setMinimumSize(QSize(68, 68));
        btnBack->setMaximumSize(QSize(68, 68));
        btnBack->setCursor(QCursor(Qt::PointingHandCursor));

        horizontalLayout_5->addWidget(btnBack);

        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_5);

        label_6 = new QLabel(frameHeader_2);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        sizePolicy1.setHeightForWidth(label_6->sizePolicy().hasHeightForWidth());
        label_6->setSizePolicy(sizePolicy1);
        label_6->setMinimumSize(QSize(110, 85));

        horizontalLayout_5->addWidget(label_6);

        horizontalSpacer_6 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_6);

        backButton = new QPushButton(frameHeader_2);
        backButton->setObjectName(QString::fromUtf8("backButton"));
        sizePolicy1.setHeightForWidth(backButton->sizePolicy().hasHeightForWidth());
        backButton->setSizePolicy(sizePolicy1);
        backButton->setMinimumSize(QSize(68, 68));
        backButton->setMaximumSize(QSize(68, 68));
        backButton->setCursor(QCursor(Qt::PointingHandCursor));

        horizontalLayout_5->addWidget(backButton);


        verticalLayout->addWidget(frameHeader_2);

        headerFrame = new QFrame(Log);
        headerFrame->setObjectName(QString::fromUtf8("headerFrame"));
        headerFrame->setFrameShape(QFrame::NoFrame);
        verticalLayout_2 = new QVBoxLayout(headerFrame);
        verticalLayout_2->setSpacing(5);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 10);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        lblTitle = new QLabel(headerFrame);
        lblTitle->setObjectName(QString::fromUtf8("lblTitle"));

        horizontalLayout->addWidget(lblTitle);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        btnRefresh = new QPushButton(headerFrame);
        btnRefresh->setObjectName(QString::fromUtf8("btnRefresh"));
        btnRefresh->setMinimumSize(QSize(100, 36));
        btnRefresh->setCursor(QCursor(Qt::PointingHandCursor));

        horizontalLayout->addWidget(btnRefresh);

        btnClear = new QPushButton(headerFrame);
        btnClear->setObjectName(QString::fromUtf8("btnClear"));
        btnClear->setMinimumSize(QSize(100, 36));
        btnClear->setCursor(QCursor(Qt::PointingHandCursor));

        horizontalLayout->addWidget(btnClear);

        btnExport = new QPushButton(headerFrame);
        btnExport->setObjectName(QString::fromUtf8("btnExport"));
        btnExport->setMinimumSize(QSize(100, 36));
        btnExport->setCursor(QCursor(Qt::PointingHandCursor));

        horizontalLayout->addWidget(btnExport);


        verticalLayout_2->addLayout(horizontalLayout);

        lblSubtitle = new QLabel(headerFrame);
        lblSubtitle->setObjectName(QString::fromUtf8("lblSubtitle"));

        verticalLayout_2->addWidget(lblSubtitle);


        verticalLayout->addWidget(headerFrame);

        filterFrame = new QFrame(Log);
        filterFrame->setObjectName(QString::fromUtf8("filterFrame"));
        filterFrame->setFrameShape(QFrame::NoFrame);
        horizontalLayout_2 = new QHBoxLayout(filterFrame);
        horizontalLayout_2->setSpacing(10);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(filterFrame);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout_2->addWidget(label);

        levelFilter = new QComboBox(filterFrame);
        levelFilter->addItem(QString());
        levelFilter->addItem(QString());
        levelFilter->addItem(QString());
        levelFilter->addItem(QString());
        levelFilter->addItem(QString());
        levelFilter->setObjectName(QString::fromUtf8("levelFilter"));
        levelFilter->setMinimumSize(QSize(150, 36));
        levelFilter->setCursor(QCursor(Qt::PointingHandCursor));

        horizontalLayout_2->addWidget(levelFilter);

        horizontalSpacer_2 = new QSpacerItem(20, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);

        label_2 = new QLabel(filterFrame);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout_2->addWidget(label_2);

        searchEdit = new QLineEdit(filterFrame);
        searchEdit->setObjectName(QString::fromUtf8("searchEdit"));
        searchEdit->setMinimumSize(QSize(300, 36));

        horizontalLayout_2->addWidget(searchEdit);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_3);


        verticalLayout->addWidget(filterFrame);

        logTable = new QTableWidget(Log);
        logTable->setObjectName(QString::fromUtf8("logTable"));
        logTable->setFrameShape(QFrame::NoFrame);

        verticalLayout->addWidget(logTable);

        statusFrame = new QFrame(Log);
        statusFrame->setObjectName(QString::fromUtf8("statusFrame"));
        statusFrame->setMaximumSize(QSize(16777215, 40));
        statusFrame->setFrameShape(QFrame::NoFrame);
        horizontalLayout_3 = new QHBoxLayout(statusFrame);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(0, 5, 0, 0);
        lblTotalLogs = new QLabel(statusFrame);
        lblTotalLogs->setObjectName(QString::fromUtf8("lblTotalLogs"));

        horizontalLayout_3->addWidget(lblTotalLogs);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer_4);

        lblLastUpdated = new QLabel(statusFrame);
        lblLastUpdated->setObjectName(QString::fromUtf8("lblLastUpdated"));

        horizontalLayout_3->addWidget(lblLastUpdated);


        verticalLayout->addWidget(statusFrame);

        Footer = new QFrame(Log);
        Footer->setObjectName(QString::fromUtf8("Footer"));
        sizePolicy.setHeightForWidth(Footer->sizePolicy().hasHeightForWidth());
        Footer->setSizePolicy(sizePolicy);
        Footer->setMinimumSize(QSize(0, 60));
        Footer->setMaximumSize(QSize(16777215, 70));
        Footer->setFrameShape(QFrame::NoFrame);
        Footer->setFrameShadow(QFrame::Raised);
        horizontalLayout_4 = new QHBoxLayout(Footer);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        footerLeft = new QLabel(Footer);
        footerLeft->setObjectName(QString::fromUtf8("footerLeft"));

        horizontalLayout_4->addWidget(footerLeft);

        horizontalSpacer_footer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_footer);

        lblDateTime = new QLabel(Footer);
        lblDateTime->setObjectName(QString::fromUtf8("lblDateTime"));
        QSizePolicy sizePolicy2(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(lblDateTime->sizePolicy().hasHeightForWidth());
        lblDateTime->setSizePolicy(sizePolicy2);

        horizontalLayout_4->addWidget(lblDateTime);

        horizontalSpacer_7 = new QSpacerItem(258, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_4->addItem(horizontalSpacer_7);

        footerRight = new QLabel(Footer);
        footerRight->setObjectName(QString::fromUtf8("footerRight"));

        horizontalLayout_4->addWidget(footerRight);


        verticalLayout->addWidget(Footer);


        retranslateUi(Log);

        QMetaObject::connectSlotsByName(Log);
    } // setupUi

    void retranslateUi(QWidget *Log)
    {
        Log->setWindowTitle(QApplication::translate("Log", "System Logs", nullptr));
#ifndef QT_NO_TOOLTIP
        btnClose->setToolTip(QApplication::translate("Log", "Close", nullptr));
#endif // QT_NO_TOOLTIP
        btnClose->setText(QString());
#ifndef QT_NO_TOOLTIP
        btnBack->setToolTip(QApplication::translate("Log", "Close", nullptr));
#endif // QT_NO_TOOLTIP
        btnBack->setText(QString());
        label_6->setText(QString());
#ifndef QT_NO_TOOLTIP
        backButton->setToolTip(QApplication::translate("Log", "Home", nullptr));
#endif // QT_NO_TOOLTIP
        backButton->setText(QString());
        lblTitle->setText(QApplication::translate("Log", "System Logs", nullptr));
        btnRefresh->setText(QApplication::translate("Log", "\360\237\224\204 Refresh", nullptr));
        btnClear->setText(QApplication::translate("Log", "\360\237\227\221\357\270\217 Clear", nullptr));
        btnExport->setText(QApplication::translate("Log", "\360\237\223\245 Export", nullptr));
        lblSubtitle->setText(QApplication::translate("Log", "Monitor all application and system activities", nullptr));
        label->setText(QApplication::translate("Log", "Level:", nullptr));
        levelFilter->setItemText(0, QApplication::translate("Log", "All", nullptr));
        levelFilter->setItemText(1, QApplication::translate("Log", "Info", nullptr));
        levelFilter->setItemText(2, QApplication::translate("Log", "Warning", nullptr));
        levelFilter->setItemText(3, QApplication::translate("Log", "Error", nullptr));
        levelFilter->setItemText(4, QApplication::translate("Log", "Debug", nullptr));

        label_2->setText(QApplication::translate("Log", "Search:", nullptr));
        searchEdit->setPlaceholderText(QApplication::translate("Log", "Search logs...", nullptr));
        lblTotalLogs->setText(QApplication::translate("Log", "Total Logs: 0 | Visible: 0", nullptr));
        lblLastUpdated->setText(QApplication::translate("Log", "Last Updated: --:--:--", nullptr));
        footerLeft->setText(QApplication::translate("Log", "\302\251 2026 Food Inspection AI System", nullptr));
        lblDateTime->setText(QString());
        footerRight->setText(QApplication::translate("Log", "\360\237\244\226 Powered by IRS - Ishitva Robotic Systems", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Log: public Ui_Log {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOG_H
