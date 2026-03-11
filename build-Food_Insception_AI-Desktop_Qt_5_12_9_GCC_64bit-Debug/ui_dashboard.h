/********************************************************************************
** Form generated from reading UI file 'dashboard.ui'
**
** Created by: Qt User Interface Compiler version 5.12.9
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DASHBOARD_H
#define UI_DASHBOARD_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Dashboard
{
public:
    QVBoxLayout *verticalLayout;
    QFrame *Header;
    QHBoxLayout *horizontalLayout_header;
    QPushButton *btnLogout;
    QPushButton *btnClose;
    QSpacerItem *horizontalSpacer_1;
    QLabel *logo;
    QLabel *titleLabel;
    QSpacerItem *horizontalSpacer_2;
    QFrame *contentArea;
    QVBoxLayout *verticalLayout_2;
    QLabel *welcomeLabel;
    QFrame *modulesContainer;
    QGridLayout *gridLayout;
    QFrame *frameHome;
    QVBoxLayout *verticalLayout_home;
    QPushButton *btnHome;
    QLabel *lblHome;
    QFrame *frameSettings;
    QVBoxLayout *verticalLayout_settings;
    QPushButton *btnSettings;
    QLabel *lblSettings;
    QFrame *frameReports;
    QVBoxLayout *verticalLayout_reports;
    QPushButton *btnReports;
    QLabel *lblReports;
    QFrame *frameLogs;
    QVBoxLayout *verticalLayout_logs;
    QPushButton *btnLogs;
    QLabel *lblLogs;
    QFrame *frameHardware;
    QVBoxLayout *verticalLayout_hardware;
    QPushButton *btnHardware;
    QLabel *lblHardware;
    QSpacerItem *horizontalSpacer_3;
    QFrame *Footer;
    QHBoxLayout *horizontalLayout;
    QLabel *footerLeft;
    QSpacerItem *horizontalSpacer_footer;
    QLabel *lblDateTime;
    QSpacerItem *horizontalSpacer;
    QLabel *footerRight;

    void setupUi(QWidget *Dashboard)
    {
        if (Dashboard->objectName().isEmpty())
            Dashboard->setObjectName(QString::fromUtf8("Dashboard"));
        Dashboard->resize(1103, 802);
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(Dashboard->sizePolicy().hasHeightForWidth());
        Dashboard->setSizePolicy(sizePolicy);
        verticalLayout = new QVBoxLayout(Dashboard);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        Header = new QFrame(Dashboard);
        Header->setObjectName(QString::fromUtf8("Header"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(Header->sizePolicy().hasHeightForWidth());
        Header->setSizePolicy(sizePolicy1);
        Header->setMinimumSize(QSize(0, 100));
        Header->setMaximumSize(QSize(16777215, 120));
        Header->setFrameShape(QFrame::NoFrame);
        Header->setFrameShadow(QFrame::Raised);
        horizontalLayout_header = new QHBoxLayout(Header);
        horizontalLayout_header->setSpacing(20);
        horizontalLayout_header->setObjectName(QString::fromUtf8("horizontalLayout_header"));
        horizontalLayout_header->setContentsMargins(25, 18, 25, 18);
        btnLogout = new QPushButton(Header);
        btnLogout->setObjectName(QString::fromUtf8("btnLogout"));
        sizePolicy.setHeightForWidth(btnLogout->sizePolicy().hasHeightForWidth());
        btnLogout->setSizePolicy(sizePolicy);
        btnLogout->setMinimumSize(QSize(70, 70));
        btnLogout->setMaximumSize(QSize(70, 70));
        btnLogout->setCursor(QCursor(Qt::PointingHandCursor));

        horizontalLayout_header->addWidget(btnLogout);

        btnClose = new QPushButton(Header);
        btnClose->setObjectName(QString::fromUtf8("btnClose"));
        sizePolicy.setHeightForWidth(btnClose->sizePolicy().hasHeightForWidth());
        btnClose->setSizePolicy(sizePolicy);
        btnClose->setMinimumSize(QSize(70, 70));
        btnClose->setMaximumSize(QSize(70, 70));
        btnClose->setCursor(QCursor(Qt::PointingHandCursor));

        horizontalLayout_header->addWidget(btnClose);

        horizontalSpacer_1 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_header->addItem(horizontalSpacer_1);

        logo = new QLabel(Header);
        logo->setObjectName(QString::fromUtf8("logo"));
        sizePolicy.setHeightForWidth(logo->sizePolicy().hasHeightForWidth());
        logo->setSizePolicy(sizePolicy);
        logo->setMinimumSize(QSize(120, 90));

        horizontalLayout_header->addWidget(logo);

        titleLabel = new QLabel(Header);
        titleLabel->setObjectName(QString::fromUtf8("titleLabel"));

        horizontalLayout_header->addWidget(titleLabel);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_header->addItem(horizontalSpacer_2);


        verticalLayout->addWidget(Header);

        contentArea = new QFrame(Dashboard);
        contentArea->setObjectName(QString::fromUtf8("contentArea"));
        contentArea->setFrameShape(QFrame::NoFrame);
        contentArea->setFrameShadow(QFrame::Raised);
        verticalLayout_2 = new QVBoxLayout(contentArea);
        verticalLayout_2->setSpacing(30);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(10, 20, 10, 10);
        welcomeLabel = new QLabel(contentArea);
        welcomeLabel->setObjectName(QString::fromUtf8("welcomeLabel"));
        welcomeLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(welcomeLabel);

        modulesContainer = new QFrame(contentArea);
        modulesContainer->setObjectName(QString::fromUtf8("modulesContainer"));
        modulesContainer->setFrameShape(QFrame::NoFrame);
        modulesContainer->setFrameShadow(QFrame::Raised);
        gridLayout = new QGridLayout(modulesContainer);
        gridLayout->setSpacing(30);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(20, 10, 20, 10);
        frameHome = new QFrame(modulesContainer);
        frameHome->setObjectName(QString::fromUtf8("frameHome"));
        QSizePolicy sizePolicy2(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(frameHome->sizePolicy().hasHeightForWidth());
        frameHome->setSizePolicy(sizePolicy2);
        frameHome->setMinimumSize(QSize(280, 200));
        frameHome->setFrameShape(QFrame::NoFrame);
        verticalLayout_home = new QVBoxLayout(frameHome);
        verticalLayout_home->setSpacing(15);
        verticalLayout_home->setObjectName(QString::fromUtf8("verticalLayout_home"));
        verticalLayout_home->setContentsMargins(20, 30, 20, 30);
        btnHome = new QPushButton(frameHome);
        btnHome->setObjectName(QString::fromUtf8("btnHome"));
        btnHome->setMinimumSize(QSize(0, 140));
        btnHome->setCursor(QCursor(Qt::PointingHandCursor));
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/images/camera.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnHome->setIcon(icon);
        btnHome->setIconSize(QSize(90, 90));

        verticalLayout_home->addWidget(btnHome);

        lblHome = new QLabel(frameHome);
        lblHome->setObjectName(QString::fromUtf8("lblHome"));
        lblHome->setAlignment(Qt::AlignCenter);

        verticalLayout_home->addWidget(lblHome);


        gridLayout->addWidget(frameHome, 0, 0, 1, 1);

        frameSettings = new QFrame(modulesContainer);
        frameSettings->setObjectName(QString::fromUtf8("frameSettings"));
        sizePolicy2.setHeightForWidth(frameSettings->sizePolicy().hasHeightForWidth());
        frameSettings->setSizePolicy(sizePolicy2);
        frameSettings->setMinimumSize(QSize(280, 200));
        frameSettings->setFrameShape(QFrame::NoFrame);
        verticalLayout_settings = new QVBoxLayout(frameSettings);
        verticalLayout_settings->setSpacing(15);
        verticalLayout_settings->setObjectName(QString::fromUtf8("verticalLayout_settings"));
        verticalLayout_settings->setContentsMargins(20, 30, 20, 30);
        btnSettings = new QPushButton(frameSettings);
        btnSettings->setObjectName(QString::fromUtf8("btnSettings"));
        btnSettings->setMinimumSize(QSize(0, 140));
        btnSettings->setCursor(QCursor(Qt::PointingHandCursor));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/images/setting.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnSettings->setIcon(icon1);
        btnSettings->setIconSize(QSize(90, 90));

        verticalLayout_settings->addWidget(btnSettings);

        lblSettings = new QLabel(frameSettings);
        lblSettings->setObjectName(QString::fromUtf8("lblSettings"));
        lblSettings->setAlignment(Qt::AlignCenter);

        verticalLayout_settings->addWidget(lblSettings);


        gridLayout->addWidget(frameSettings, 0, 1, 1, 1);

        frameReports = new QFrame(modulesContainer);
        frameReports->setObjectName(QString::fromUtf8("frameReports"));
        sizePolicy2.setHeightForWidth(frameReports->sizePolicy().hasHeightForWidth());
        frameReports->setSizePolicy(sizePolicy2);
        frameReports->setMinimumSize(QSize(280, 200));
        frameReports->setFrameShape(QFrame::NoFrame);
        verticalLayout_reports = new QVBoxLayout(frameReports);
        verticalLayout_reports->setSpacing(15);
        verticalLayout_reports->setObjectName(QString::fromUtf8("verticalLayout_reports"));
        verticalLayout_reports->setContentsMargins(20, 30, 20, 30);
        btnReports = new QPushButton(frameReports);
        btnReports->setObjectName(QString::fromUtf8("btnReports"));
        btnReports->setMinimumSize(QSize(0, 140));
        btnReports->setCursor(QCursor(Qt::PointingHandCursor));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/images/report.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnReports->setIcon(icon2);
        btnReports->setIconSize(QSize(90, 90));

        verticalLayout_reports->addWidget(btnReports);

        lblReports = new QLabel(frameReports);
        lblReports->setObjectName(QString::fromUtf8("lblReports"));
        lblReports->setAlignment(Qt::AlignCenter);

        verticalLayout_reports->addWidget(lblReports);


        gridLayout->addWidget(frameReports, 0, 2, 1, 1);

        frameLogs = new QFrame(modulesContainer);
        frameLogs->setObjectName(QString::fromUtf8("frameLogs"));
        sizePolicy2.setHeightForWidth(frameLogs->sizePolicy().hasHeightForWidth());
        frameLogs->setSizePolicy(sizePolicy2);
        frameLogs->setMinimumSize(QSize(280, 200));
        frameLogs->setFrameShape(QFrame::NoFrame);
        verticalLayout_logs = new QVBoxLayout(frameLogs);
        verticalLayout_logs->setSpacing(15);
        verticalLayout_logs->setObjectName(QString::fromUtf8("verticalLayout_logs"));
        verticalLayout_logs->setContentsMargins(20, 30, 20, 30);
        btnLogs = new QPushButton(frameLogs);
        btnLogs->setObjectName(QString::fromUtf8("btnLogs"));
        btnLogs->setMinimumSize(QSize(0, 140));
        QFont font;
        font.setPointSize(60);
        btnLogs->setFont(font);
        btnLogs->setCursor(QCursor(Qt::PointingHandCursor));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/images/log.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnLogs->setIcon(icon3);
        btnLogs->setIconSize(QSize(90, 90));

        verticalLayout_logs->addWidget(btnLogs);

        lblLogs = new QLabel(frameLogs);
        lblLogs->setObjectName(QString::fromUtf8("lblLogs"));
        lblLogs->setAlignment(Qt::AlignCenter);

        verticalLayout_logs->addWidget(lblLogs);


        gridLayout->addWidget(frameLogs, 1, 0, 1, 1);

        frameHardware = new QFrame(modulesContainer);
        frameHardware->setObjectName(QString::fromUtf8("frameHardware"));
        sizePolicy2.setHeightForWidth(frameHardware->sizePolicy().hasHeightForWidth());
        frameHardware->setSizePolicy(sizePolicy2);
        frameHardware->setMinimumSize(QSize(280, 200));
        frameHardware->setFrameShape(QFrame::NoFrame);
        verticalLayout_hardware = new QVBoxLayout(frameHardware);
        verticalLayout_hardware->setSpacing(15);
        verticalLayout_hardware->setObjectName(QString::fromUtf8("verticalLayout_hardware"));
        verticalLayout_hardware->setContentsMargins(20, 30, 20, 30);
        btnHardware = new QPushButton(frameHardware);
        btnHardware->setObjectName(QString::fromUtf8("btnHardware"));
        btnHardware->setMinimumSize(QSize(0, 140));
        btnHardware->setFont(font);
        btnHardware->setCursor(QCursor(Qt::PointingHandCursor));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/images/hardware.png"), QSize(), QIcon::Normal, QIcon::Off);
        btnHardware->setIcon(icon4);
        btnHardware->setIconSize(QSize(90, 90));

        verticalLayout_hardware->addWidget(btnHardware);

        lblHardware = new QLabel(frameHardware);
        lblHardware->setObjectName(QString::fromUtf8("lblHardware"));
        lblHardware->setAlignment(Qt::AlignCenter);

        verticalLayout_hardware->addWidget(lblHardware);


        gridLayout->addWidget(frameHardware, 1, 1, 1, 1);

        horizontalSpacer_3 = new QSpacerItem(280, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer_3, 1, 2, 1, 1);


        verticalLayout_2->addWidget(modulesContainer);


        verticalLayout->addWidget(contentArea);

        Footer = new QFrame(Dashboard);
        Footer->setObjectName(QString::fromUtf8("Footer"));
        sizePolicy1.setHeightForWidth(Footer->sizePolicy().hasHeightForWidth());
        Footer->setSizePolicy(sizePolicy1);
        Footer->setMinimumSize(QSize(0, 60));
        Footer->setMaximumSize(QSize(16777215, 70));
        Footer->setFrameShape(QFrame::NoFrame);
        Footer->setFrameShadow(QFrame::Raised);
        horizontalLayout = new QHBoxLayout(Footer);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        footerLeft = new QLabel(Footer);
        footerLeft->setObjectName(QString::fromUtf8("footerLeft"));

        horizontalLayout->addWidget(footerLeft);

        horizontalSpacer_footer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_footer);

        lblDateTime = new QLabel(Footer);
        lblDateTime->setObjectName(QString::fromUtf8("lblDateTime"));
        lblDateTime->setEnabled(true);
        QSizePolicy sizePolicy3(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(lblDateTime->sizePolicy().hasHeightForWidth());
        lblDateTime->setSizePolicy(sizePolicy3);

        horizontalLayout->addWidget(lblDateTime);

        horizontalSpacer = new QSpacerItem(258, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        footerRight = new QLabel(Footer);
        footerRight->setObjectName(QString::fromUtf8("footerRight"));

        horizontalLayout->addWidget(footerRight);


        verticalLayout->addWidget(Footer);


        retranslateUi(Dashboard);

        QMetaObject::connectSlotsByName(Dashboard);
    } // setupUi

    void retranslateUi(QWidget *Dashboard)
    {
        Dashboard->setWindowTitle(QApplication::translate("Dashboard", "Dashboard - Food Inspection AI", nullptr));
#ifndef QT_NO_TOOLTIP
        btnLogout->setToolTip(QApplication::translate("Dashboard", "Logout", nullptr));
#endif // QT_NO_TOOLTIP
        btnLogout->setText(QString());
#ifndef QT_NO_TOOLTIP
        btnClose->setToolTip(QApplication::translate("Dashboard", "Close Application", nullptr));
#endif // QT_NO_TOOLTIP
        btnClose->setText(QString());
        logo->setText(QString());
        titleLabel->setText(QApplication::translate("Dashboard", "Food Inspection AI Dashboard", nullptr));
        welcomeLabel->setText(QApplication::translate("Dashboard", "Welcome! Select a Module", nullptr));
#ifndef QT_NO_TOOLTIP
        btnHome->setToolTip(QApplication::translate("Dashboard", "Open Camera Module", nullptr));
#endif // QT_NO_TOOLTIP
        btnHome->setText(QString());
        lblHome->setText(QApplication::translate("Dashboard", "\360\237\223\271 Camera Module", nullptr));
#ifndef QT_NO_TOOLTIP
        btnSettings->setToolTip(QApplication::translate("Dashboard", "Open Settings Module", nullptr));
#endif // QT_NO_TOOLTIP
        btnSettings->setText(QString());
        lblSettings->setText(QApplication::translate("Dashboard", "\342\232\231\357\270\217 Settings Module", nullptr));
#ifndef QT_NO_TOOLTIP
        btnReports->setToolTip(QApplication::translate("Dashboard", "Open Reports Module", nullptr));
#endif // QT_NO_TOOLTIP
        btnReports->setText(QString());
        lblReports->setText(QApplication::translate("Dashboard", "\360\237\223\212 Reports Module", nullptr));
#ifndef QT_NO_TOOLTIP
        btnLogs->setToolTip(QApplication::translate("Dashboard", "Open Logs Module", nullptr));
#endif // QT_NO_TOOLTIP
        btnLogs->setText(QString());
        lblLogs->setText(QApplication::translate("Dashboard", "\360\237\223\213 Logs Module", nullptr));
#ifndef QT_NO_TOOLTIP
        btnHardware->setToolTip(QApplication::translate("Dashboard", "Open Hardware Module", nullptr));
#endif // QT_NO_TOOLTIP
        btnHardware->setText(QString());
        lblHardware->setText(QApplication::translate("Dashboard", "\360\237\224\247 Hardware Module", nullptr));
        footerLeft->setText(QApplication::translate("Dashboard", "\302\251 2026 Food Inspection AI System", nullptr));
        lblDateTime->setText(QString());
        footerRight->setText(QApplication::translate("Dashboard", "\360\237\244\226 Powered by IRS - Ishitva Robotic Systems", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Dashboard: public Ui_Dashboard {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DASHBOARD_H
