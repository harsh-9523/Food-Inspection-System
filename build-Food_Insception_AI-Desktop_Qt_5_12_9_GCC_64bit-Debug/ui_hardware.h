/********************************************************************************
** Form generated from reading UI file 'hardware.ui'
**
** Created by: Qt User Interface Compiler version 5.12.9
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HARDWARE_H
#define UI_HARDWARE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Hardware
{
public:
    QVBoxLayout *mainVLayout;
    QFrame *frameHeader;
    QHBoxLayout *hLayoutHeader;
    QPushButton *btnClose;
    QPushButton *btnBack;
    QSpacerItem *hSpacer1;
    QLabel *lblLogo;
    QSpacerItem *hSpacer2;
    QPushButton *backButton;
    QLabel *lblPageTitle;
    QScrollArea *scrollArea;
    QWidget *scrollContents;
    QVBoxLayout *scrollVLayout;
    QHBoxLayout *row1;
    QFrame *cardCpuTemp;
    QVBoxLayout *vCpuTemp;
    QLabel *lblCpuTempTitle;
    QLabel *lblCpuTempValue;
    QProgressBar *barCpuTemp;
    QFrame *cardCpuUsage;
    QVBoxLayout *vCpuUsage;
    QLabel *lblCpuUsageTitle;
    QLabel *lblCpuUsageValue;
    QProgressBar *barCpuUsage;
    QFrame *cardCpuFreq;
    QVBoxLayout *vCpuFreq;
    QLabel *lblCpuFreqTitle;
    QLabel *lblCpuFreqValue;
    QFrame *cardGpuTemp;
    QVBoxLayout *vGpuTemp;
    QLabel *lblGpuTempTitle;
    QLabel *lblGpuTempValue;
    QHBoxLayout *row2;
    QFrame *cardRam;
    QVBoxLayout *vRam;
    QLabel *lblRamTitle;
    QLabel *lblRamValue;
    QProgressBar *barRam;
    QFrame *cardStorage;
    QVBoxLayout *vStorage;
    QLabel *lblStorageTitle;
    QLabel *lblStorageValue;
    QProgressBar *barStorage;
    QHBoxLayout *row3;
    QFrame *cardUptime;
    QVBoxLayout *vUptime;
    QLabel *lblUptimeTitle;
    QLabel *lblUptimeValue;
    QFrame *cardInternet;
    QVBoxLayout *vInternet;
    QLabel *lblInternetTitle;
    QLabel *lblInternetValue;
    QFrame *cardNetwork;
    QVBoxLayout *vNetwork;
    QLabel *lblNetworkTitle;
    QLabel *lblNetworkValue;
    QFrame *cardSysInfo;
    QHBoxLayout *hSysInfo;
    QVBoxLayout *vboxLayout;
    QLabel *lblHostnameTitle;
    QLabel *lblHostnameValue;
    QSpacerItem *hSysInfoSp1;
    QVBoxLayout *vboxLayout1;
    QLabel *lblKernelTitle;
    QLabel *lblKernelValue;
    QSpacerItem *hSysInfoSp2;
    QVBoxLayout *vboxLayout2;
    QLabel *lblArchTitle;
    QLabel *lblArchValue;
    QSpacerItem *hSysInfoSp3;
    QVBoxLayout *vboxLayout3;
    QLabel *lblQtVersionTitle;
    QLabel *lblQtVersionValue;
    QSpacerItem *vBottomSpacer;
    QFrame *Footer;
    QHBoxLayout *hLayoutFooter;
    QLabel *footerLeft;
    QSpacerItem *hFooterSp1;
    QLabel *lblDateTime;
    QSpacerItem *hFooterSp2;
    QLabel *footerRight;

    void setupUi(QWidget *Hardware)
    {
        if (Hardware->objectName().isEmpty())
            Hardware->setObjectName(QString::fromUtf8("Hardware"));
        Hardware->resize(1556, 871);
        mainVLayout = new QVBoxLayout(Hardware);
        mainVLayout->setSpacing(8);
        mainVLayout->setObjectName(QString::fromUtf8("mainVLayout"));
        mainVLayout->setContentsMargins(10, 10, 10, 10);
        frameHeader = new QFrame(Hardware);
        frameHeader->setObjectName(QString::fromUtf8("frameHeader"));
        frameHeader->setMinimumSize(QSize(0, 100));
        frameHeader->setMaximumSize(QSize(16777215, 110));
        frameHeader->setFrameShape(QFrame::NoFrame);
        hLayoutHeader = new QHBoxLayout(frameHeader);
        hLayoutHeader->setSpacing(8);
        hLayoutHeader->setObjectName(QString::fromUtf8("hLayoutHeader"));
        hLayoutHeader->setContentsMargins(10, 8, 10, 8);
        btnClose = new QPushButton(frameHeader);
        btnClose->setObjectName(QString::fromUtf8("btnClose"));
        btnClose->setMinimumSize(QSize(68, 68));
        btnClose->setMaximumSize(QSize(68, 68));
        btnClose->setCursor(QCursor(Qt::PointingHandCursor));

        hLayoutHeader->addWidget(btnClose);

        btnBack = new QPushButton(frameHeader);
        btnBack->setObjectName(QString::fromUtf8("btnBack"));
        btnBack->setMinimumSize(QSize(68, 68));
        btnBack->setMaximumSize(QSize(68, 68));
        btnBack->setCursor(QCursor(Qt::PointingHandCursor));

        hLayoutHeader->addWidget(btnBack);

        hSpacer1 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        hLayoutHeader->addItem(hSpacer1);

        lblLogo = new QLabel(frameHeader);
        lblLogo->setObjectName(QString::fromUtf8("lblLogo"));
        lblLogo->setMinimumSize(QSize(110, 85));
        lblLogo->setMaximumSize(QSize(110, 85));

        hLayoutHeader->addWidget(lblLogo);

        hSpacer2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        hLayoutHeader->addItem(hSpacer2);

        backButton = new QPushButton(frameHeader);
        backButton->setObjectName(QString::fromUtf8("backButton"));
        backButton->setMinimumSize(QSize(68, 68));
        backButton->setMaximumSize(QSize(68, 68));
        backButton->setCursor(QCursor(Qt::PointingHandCursor));

        hLayoutHeader->addWidget(backButton);


        mainVLayout->addWidget(frameHeader);

        lblPageTitle = new QLabel(Hardware);
        lblPageTitle->setObjectName(QString::fromUtf8("lblPageTitle"));
        lblPageTitle->setAlignment(Qt::AlignCenter);
        lblPageTitle->setMaximumSize(QSize(16777215, 50));

        mainVLayout->addWidget(lblPageTitle);

        scrollArea = new QScrollArea(Hardware);
        scrollArea->setObjectName(QString::fromUtf8("scrollArea"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(scrollArea->sizePolicy().hasHeightForWidth());
        scrollArea->setSizePolicy(sizePolicy);
        scrollArea->setWidgetResizable(true);
        scrollArea->setFrameShape(QFrame::NoFrame);
        scrollContents = new QWidget();
        scrollContents->setObjectName(QString::fromUtf8("scrollContents"));
        scrollVLayout = new QVBoxLayout(scrollContents);
        scrollVLayout->setSpacing(14);
        scrollVLayout->setObjectName(QString::fromUtf8("scrollVLayout"));
        scrollVLayout->setContentsMargins(20, 14, 20, 14);
        row1 = new QHBoxLayout();
        row1->setSpacing(14);
        row1->setObjectName(QString::fromUtf8("row1"));
        cardCpuTemp = new QFrame(scrollContents);
        cardCpuTemp->setObjectName(QString::fromUtf8("cardCpuTemp"));
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(cardCpuTemp->sizePolicy().hasHeightForWidth());
        cardCpuTemp->setSizePolicy(sizePolicy1);
        cardCpuTemp->setMinimumSize(QSize(0, 160));
        vCpuTemp = new QVBoxLayout(cardCpuTemp);
        vCpuTemp->setSpacing(6);
        vCpuTemp->setObjectName(QString::fromUtf8("vCpuTemp"));
        vCpuTemp->setContentsMargins(18, 14, 18, 14);
        lblCpuTempTitle = new QLabel(cardCpuTemp);
        lblCpuTempTitle->setObjectName(QString::fromUtf8("lblCpuTempTitle"));

        vCpuTemp->addWidget(lblCpuTempTitle);

        lblCpuTempValue = new QLabel(cardCpuTemp);
        lblCpuTempValue->setObjectName(QString::fromUtf8("lblCpuTempValue"));
        lblCpuTempValue->setAlignment(Qt::AlignCenter);

        vCpuTemp->addWidget(lblCpuTempValue);

        barCpuTemp = new QProgressBar(cardCpuTemp);
        barCpuTemp->setObjectName(QString::fromUtf8("barCpuTemp"));
        barCpuTemp->setMinimum(0);
        barCpuTemp->setMaximum(100);
        barCpuTemp->setValue(0);
        barCpuTemp->setTextVisible(false);

        vCpuTemp->addWidget(barCpuTemp);


        row1->addWidget(cardCpuTemp);

        cardCpuUsage = new QFrame(scrollContents);
        cardCpuUsage->setObjectName(QString::fromUtf8("cardCpuUsage"));
        cardCpuUsage->setMinimumSize(QSize(0, 160));
        vCpuUsage = new QVBoxLayout(cardCpuUsage);
        vCpuUsage->setSpacing(6);
        vCpuUsage->setObjectName(QString::fromUtf8("vCpuUsage"));
        vCpuUsage->setContentsMargins(18, 14, 18, 14);
        lblCpuUsageTitle = new QLabel(cardCpuUsage);
        lblCpuUsageTitle->setObjectName(QString::fromUtf8("lblCpuUsageTitle"));

        vCpuUsage->addWidget(lblCpuUsageTitle);

        lblCpuUsageValue = new QLabel(cardCpuUsage);
        lblCpuUsageValue->setObjectName(QString::fromUtf8("lblCpuUsageValue"));
        lblCpuUsageValue->setAlignment(Qt::AlignCenter);

        vCpuUsage->addWidget(lblCpuUsageValue);

        barCpuUsage = new QProgressBar(cardCpuUsage);
        barCpuUsage->setObjectName(QString::fromUtf8("barCpuUsage"));
        barCpuUsage->setMinimum(0);
        barCpuUsage->setMaximum(100);
        barCpuUsage->setValue(0);
        barCpuUsage->setTextVisible(false);

        vCpuUsage->addWidget(barCpuUsage);


        row1->addWidget(cardCpuUsage);

        cardCpuFreq = new QFrame(scrollContents);
        cardCpuFreq->setObjectName(QString::fromUtf8("cardCpuFreq"));
        cardCpuFreq->setMinimumSize(QSize(0, 160));
        vCpuFreq = new QVBoxLayout(cardCpuFreq);
        vCpuFreq->setSpacing(6);
        vCpuFreq->setObjectName(QString::fromUtf8("vCpuFreq"));
        vCpuFreq->setContentsMargins(18, 14, 18, 14);
        lblCpuFreqTitle = new QLabel(cardCpuFreq);
        lblCpuFreqTitle->setObjectName(QString::fromUtf8("lblCpuFreqTitle"));

        vCpuFreq->addWidget(lblCpuFreqTitle);

        lblCpuFreqValue = new QLabel(cardCpuFreq);
        lblCpuFreqValue->setObjectName(QString::fromUtf8("lblCpuFreqValue"));
        lblCpuFreqValue->setAlignment(Qt::AlignCenter);

        vCpuFreq->addWidget(lblCpuFreqValue);


        row1->addWidget(cardCpuFreq);

        cardGpuTemp = new QFrame(scrollContents);
        cardGpuTemp->setObjectName(QString::fromUtf8("cardGpuTemp"));
        cardGpuTemp->setMinimumSize(QSize(0, 160));
        vGpuTemp = new QVBoxLayout(cardGpuTemp);
        vGpuTemp->setSpacing(6);
        vGpuTemp->setObjectName(QString::fromUtf8("vGpuTemp"));
        vGpuTemp->setContentsMargins(18, 14, 18, 14);
        lblGpuTempTitle = new QLabel(cardGpuTemp);
        lblGpuTempTitle->setObjectName(QString::fromUtf8("lblGpuTempTitle"));

        vGpuTemp->addWidget(lblGpuTempTitle);

        lblGpuTempValue = new QLabel(cardGpuTemp);
        lblGpuTempValue->setObjectName(QString::fromUtf8("lblGpuTempValue"));
        lblGpuTempValue->setAlignment(Qt::AlignCenter);

        vGpuTemp->addWidget(lblGpuTempValue);


        row1->addWidget(cardGpuTemp);


        scrollVLayout->addLayout(row1);

        row2 = new QHBoxLayout();
        row2->setSpacing(14);
        row2->setObjectName(QString::fromUtf8("row2"));
        cardRam = new QFrame(scrollContents);
        cardRam->setObjectName(QString::fromUtf8("cardRam"));
        sizePolicy1.setHeightForWidth(cardRam->sizePolicy().hasHeightForWidth());
        cardRam->setSizePolicy(sizePolicy1);
        cardRam->setMinimumSize(QSize(0, 160));
        vRam = new QVBoxLayout(cardRam);
        vRam->setSpacing(6);
        vRam->setObjectName(QString::fromUtf8("vRam"));
        vRam->setContentsMargins(18, 14, 18, 14);
        lblRamTitle = new QLabel(cardRam);
        lblRamTitle->setObjectName(QString::fromUtf8("lblRamTitle"));

        vRam->addWidget(lblRamTitle);

        lblRamValue = new QLabel(cardRam);
        lblRamValue->setObjectName(QString::fromUtf8("lblRamValue"));
        lblRamValue->setAlignment(Qt::AlignCenter);

        vRam->addWidget(lblRamValue);

        barRam = new QProgressBar(cardRam);
        barRam->setObjectName(QString::fromUtf8("barRam"));
        barRam->setMinimum(0);
        barRam->setMaximum(100);
        barRam->setValue(0);
        barRam->setTextVisible(false);

        vRam->addWidget(barRam);


        row2->addWidget(cardRam);

        cardStorage = new QFrame(scrollContents);
        cardStorage->setObjectName(QString::fromUtf8("cardStorage"));
        sizePolicy1.setHeightForWidth(cardStorage->sizePolicy().hasHeightForWidth());
        cardStorage->setSizePolicy(sizePolicy1);
        cardStorage->setMinimumSize(QSize(0, 160));
        vStorage = new QVBoxLayout(cardStorage);
        vStorage->setSpacing(6);
        vStorage->setObjectName(QString::fromUtf8("vStorage"));
        vStorage->setContentsMargins(18, 14, 18, 14);
        lblStorageTitle = new QLabel(cardStorage);
        lblStorageTitle->setObjectName(QString::fromUtf8("lblStorageTitle"));

        vStorage->addWidget(lblStorageTitle);

        lblStorageValue = new QLabel(cardStorage);
        lblStorageValue->setObjectName(QString::fromUtf8("lblStorageValue"));
        lblStorageValue->setAlignment(Qt::AlignCenter);

        vStorage->addWidget(lblStorageValue);

        barStorage = new QProgressBar(cardStorage);
        barStorage->setObjectName(QString::fromUtf8("barStorage"));
        barStorage->setMinimum(0);
        barStorage->setMaximum(100);
        barStorage->setValue(0);
        barStorage->setTextVisible(false);

        vStorage->addWidget(barStorage);


        row2->addWidget(cardStorage);


        scrollVLayout->addLayout(row2);

        row3 = new QHBoxLayout();
        row3->setSpacing(14);
        row3->setObjectName(QString::fromUtf8("row3"));
        cardUptime = new QFrame(scrollContents);
        cardUptime->setObjectName(QString::fromUtf8("cardUptime"));
        sizePolicy1.setHeightForWidth(cardUptime->sizePolicy().hasHeightForWidth());
        cardUptime->setSizePolicy(sizePolicy1);
        cardUptime->setMinimumSize(QSize(0, 130));
        vUptime = new QVBoxLayout(cardUptime);
        vUptime->setSpacing(6);
        vUptime->setObjectName(QString::fromUtf8("vUptime"));
        vUptime->setContentsMargins(18, 14, 18, 14);
        lblUptimeTitle = new QLabel(cardUptime);
        lblUptimeTitle->setObjectName(QString::fromUtf8("lblUptimeTitle"));

        vUptime->addWidget(lblUptimeTitle);

        lblUptimeValue = new QLabel(cardUptime);
        lblUptimeValue->setObjectName(QString::fromUtf8("lblUptimeValue"));
        lblUptimeValue->setAlignment(Qt::AlignCenter);

        vUptime->addWidget(lblUptimeValue);


        row3->addWidget(cardUptime);

        cardInternet = new QFrame(scrollContents);
        cardInternet->setObjectName(QString::fromUtf8("cardInternet"));
        cardInternet->setMinimumSize(QSize(0, 130));
        vInternet = new QVBoxLayout(cardInternet);
        vInternet->setSpacing(6);
        vInternet->setObjectName(QString::fromUtf8("vInternet"));
        vInternet->setContentsMargins(18, 14, 18, 14);
        lblInternetTitle = new QLabel(cardInternet);
        lblInternetTitle->setObjectName(QString::fromUtf8("lblInternetTitle"));

        vInternet->addWidget(lblInternetTitle);

        lblInternetValue = new QLabel(cardInternet);
        lblInternetValue->setObjectName(QString::fromUtf8("lblInternetValue"));
        lblInternetValue->setAlignment(Qt::AlignCenter);

        vInternet->addWidget(lblInternetValue);


        row3->addWidget(cardInternet);

        cardNetwork = new QFrame(scrollContents);
        cardNetwork->setObjectName(QString::fromUtf8("cardNetwork"));
        sizePolicy1.setHeightForWidth(cardNetwork->sizePolicy().hasHeightForWidth());
        cardNetwork->setSizePolicy(sizePolicy1);
        cardNetwork->setMinimumSize(QSize(0, 130));
        vNetwork = new QVBoxLayout(cardNetwork);
        vNetwork->setSpacing(6);
        vNetwork->setObjectName(QString::fromUtf8("vNetwork"));
        vNetwork->setContentsMargins(18, 14, 18, 14);
        lblNetworkTitle = new QLabel(cardNetwork);
        lblNetworkTitle->setObjectName(QString::fromUtf8("lblNetworkTitle"));

        vNetwork->addWidget(lblNetworkTitle);

        lblNetworkValue = new QLabel(cardNetwork);
        lblNetworkValue->setObjectName(QString::fromUtf8("lblNetworkValue"));
        lblNetworkValue->setAlignment(Qt::AlignLeft);

        vNetwork->addWidget(lblNetworkValue);


        row3->addWidget(cardNetwork);


        scrollVLayout->addLayout(row3);

        cardSysInfo = new QFrame(scrollContents);
        cardSysInfo->setObjectName(QString::fromUtf8("cardSysInfo"));
        cardSysInfo->setMinimumSize(QSize(0, 130));
        hSysInfo = new QHBoxLayout(cardSysInfo);
        hSysInfo->setSpacing(40);
        hSysInfo->setObjectName(QString::fromUtf8("hSysInfo"));
        hSysInfo->setContentsMargins(30, 18, 30, 18);
        vboxLayout = new QVBoxLayout();
        vboxLayout->setObjectName(QString::fromUtf8("vboxLayout"));
        lblHostnameTitle = new QLabel(cardSysInfo);
        lblHostnameTitle->setObjectName(QString::fromUtf8("lblHostnameTitle"));

        vboxLayout->addWidget(lblHostnameTitle);

        lblHostnameValue = new QLabel(cardSysInfo);
        lblHostnameValue->setObjectName(QString::fromUtf8("lblHostnameValue"));

        vboxLayout->addWidget(lblHostnameValue);


        hSysInfo->addLayout(vboxLayout);

        hSysInfoSp1 = new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        hSysInfo->addItem(hSysInfoSp1);

        vboxLayout1 = new QVBoxLayout();
        vboxLayout1->setObjectName(QString::fromUtf8("vboxLayout1"));
        lblKernelTitle = new QLabel(cardSysInfo);
        lblKernelTitle->setObjectName(QString::fromUtf8("lblKernelTitle"));

        vboxLayout1->addWidget(lblKernelTitle);

        lblKernelValue = new QLabel(cardSysInfo);
        lblKernelValue->setObjectName(QString::fromUtf8("lblKernelValue"));

        vboxLayout1->addWidget(lblKernelValue);


        hSysInfo->addLayout(vboxLayout1);

        hSysInfoSp2 = new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        hSysInfo->addItem(hSysInfoSp2);

        vboxLayout2 = new QVBoxLayout();
        vboxLayout2->setObjectName(QString::fromUtf8("vboxLayout2"));
        lblArchTitle = new QLabel(cardSysInfo);
        lblArchTitle->setObjectName(QString::fromUtf8("lblArchTitle"));

        vboxLayout2->addWidget(lblArchTitle);

        lblArchValue = new QLabel(cardSysInfo);
        lblArchValue->setObjectName(QString::fromUtf8("lblArchValue"));

        vboxLayout2->addWidget(lblArchValue);


        hSysInfo->addLayout(vboxLayout2);

        hSysInfoSp3 = new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        hSysInfo->addItem(hSysInfoSp3);

        vboxLayout3 = new QVBoxLayout();
        vboxLayout3->setObjectName(QString::fromUtf8("vboxLayout3"));
        lblQtVersionTitle = new QLabel(cardSysInfo);
        lblQtVersionTitle->setObjectName(QString::fromUtf8("lblQtVersionTitle"));

        vboxLayout3->addWidget(lblQtVersionTitle);

        lblQtVersionValue = new QLabel(cardSysInfo);
        lblQtVersionValue->setObjectName(QString::fromUtf8("lblQtVersionValue"));

        vboxLayout3->addWidget(lblQtVersionValue);


        hSysInfo->addLayout(vboxLayout3);


        scrollVLayout->addWidget(cardSysInfo);

        vBottomSpacer = new QSpacerItem(20, 20, QSizePolicy::Minimum, QSizePolicy::Expanding);

        scrollVLayout->addItem(vBottomSpacer);

        scrollArea->setWidget(scrollContents);

        mainVLayout->addWidget(scrollArea);

        Footer = new QFrame(Hardware);
        Footer->setObjectName(QString::fromUtf8("Footer"));
        Footer->setMinimumSize(QSize(0, 55));
        Footer->setMaximumSize(QSize(16777215, 65));
        Footer->setFrameShape(QFrame::NoFrame);
        hLayoutFooter = new QHBoxLayout(Footer);
        hLayoutFooter->setObjectName(QString::fromUtf8("hLayoutFooter"));
        hLayoutFooter->setContentsMargins(10, -1, 10, -1);
        footerLeft = new QLabel(Footer);
        footerLeft->setObjectName(QString::fromUtf8("footerLeft"));

        hLayoutFooter->addWidget(footerLeft);

        hFooterSp1 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        hLayoutFooter->addItem(hFooterSp1);

        lblDateTime = new QLabel(Footer);
        lblDateTime->setObjectName(QString::fromUtf8("lblDateTime"));
        lblDateTime->setAlignment(Qt::AlignCenter);

        hLayoutFooter->addWidget(lblDateTime);

        hFooterSp2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        hLayoutFooter->addItem(hFooterSp2);

        footerRight = new QLabel(Footer);
        footerRight->setObjectName(QString::fromUtf8("footerRight"));

        hLayoutFooter->addWidget(footerRight);


        mainVLayout->addWidget(Footer);


        retranslateUi(Hardware);

        QMetaObject::connectSlotsByName(Hardware);
    } // setupUi

    void retranslateUi(QWidget *Hardware)
    {
        Hardware->setWindowTitle(QApplication::translate("Hardware", "Hardware Monitor", nullptr));
#ifndef QT_NO_TOOLTIP
        btnClose->setToolTip(QApplication::translate("Hardware", "Close", nullptr));
#endif // QT_NO_TOOLTIP
        btnClose->setText(QString());
#ifndef QT_NO_TOOLTIP
        btnBack->setToolTip(QApplication::translate("Hardware", "Back", nullptr));
#endif // QT_NO_TOOLTIP
        btnBack->setText(QString());
        lblLogo->setText(QString());
#ifndef QT_NO_TOOLTIP
        backButton->setToolTip(QApplication::translate("Hardware", "Home", nullptr));
#endif // QT_NO_TOOLTIP
        backButton->setText(QString());
        lblPageTitle->setText(QApplication::translate("Hardware", "\342\232\231\357\270\217  Hardware Monitor", nullptr));
        lblCpuTempTitle->setText(QApplication::translate("Hardware", "\360\237\214\241\357\270\217  CPU Temperature", nullptr));
        lblCpuTempValue->setText(QApplication::translate("Hardware", "-- \302\260C", nullptr));
        lblCpuUsageTitle->setText(QApplication::translate("Hardware", "\360\237\226\245\357\270\217  CPU Usage", nullptr));
        lblCpuUsageValue->setText(QApplication::translate("Hardware", "-- %", nullptr));
        lblCpuFreqTitle->setText(QApplication::translate("Hardware", "\342\232\241  CPU Frequency", nullptr));
        lblCpuFreqValue->setText(QApplication::translate("Hardware", "-- MHz", nullptr));
        lblGpuTempTitle->setText(QApplication::translate("Hardware", "\360\237\216\256  GPU Temperature", nullptr));
        lblGpuTempValue->setText(QApplication::translate("Hardware", "-- \302\260C", nullptr));
        lblRamTitle->setText(QApplication::translate("Hardware", "\360\237\247\240  RAM Usage", nullptr));
        lblRamValue->setText(QApplication::translate("Hardware", "-- MB / -- MB  (--%)", nullptr));
        lblStorageTitle->setText(QApplication::translate("Hardware", "\360\237\222\276  Storage (Root /)", nullptr));
        lblStorageValue->setText(QApplication::translate("Hardware", "-- GB / -- GB  (--%)", nullptr));
        lblUptimeTitle->setText(QApplication::translate("Hardware", "\342\217\261\357\270\217  System Uptime", nullptr));
        lblUptimeValue->setText(QApplication::translate("Hardware", "--", nullptr));
        lblInternetTitle->setText(QApplication::translate("Hardware", "\360\237\214\220  Internet Connectivity", nullptr));
        lblInternetValue->setText(QApplication::translate("Hardware", "Checking...", nullptr));
        lblNetworkTitle->setText(QApplication::translate("Hardware", "\360\237\223\241  Network Interfaces", nullptr));
        lblNetworkValue->setText(QApplication::translate("Hardware", "--", nullptr));
        lblHostnameTitle->setText(QApplication::translate("Hardware", "\360\237\226\245\357\270\217  Hostname", nullptr));
        lblHostnameValue->setText(QApplication::translate("Hardware", "--", nullptr));
        lblKernelTitle->setText(QApplication::translate("Hardware", "\360\237\220\247  Kernel", nullptr));
        lblKernelValue->setText(QApplication::translate("Hardware", "--", nullptr));
        lblArchTitle->setText(QApplication::translate("Hardware", "\342\232\231\357\270\217  Architecture", nullptr));
        lblArchValue->setText(QApplication::translate("Hardware", "--", nullptr));
        lblQtVersionTitle->setText(QApplication::translate("Hardware", "\360\237\224\267  Qt Version", nullptr));
        lblQtVersionValue->setText(QApplication::translate("Hardware", "--", nullptr));
        footerLeft->setText(QApplication::translate("Hardware", "\302\251 2026 Food Inspection AI System", nullptr));
        lblDateTime->setText(QString());
        footerRight->setText(QApplication::translate("Hardware", "\360\237\244\226 Powered by IRS \342\200\223 Ishitva Robotic Systems", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Hardware: public Ui_Hardware {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HARDWARE_H
