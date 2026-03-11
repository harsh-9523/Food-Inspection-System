/********************************************************************************
** Form generated from reading UI file 'home.ui'
**
** Created by: Qt User Interface Compiler version 5.12.9
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HOME_H
#define UI_HOME_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Home
{
public:
    QVBoxLayout *verticalLayout;
    QFrame *Header;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *btnClose;
    QPushButton *backButton;
    QSpacerItem *horizontalSpacer_16;
    QLabel *label_19;
    QSpacerItem *horizontalSpacer_17;
    QSpacerItem *horizontalSpacer_18;
    QPushButton *reportButton;
    QFrame *Counter;
    QHBoxLayout *horizontalLayout_5;
    QFrame *frame_3;
    QHBoxLayout *horizontalLayout_3;
    QLabel *lblGood;
    QLabel *lblBad;
    QLabel *lblFoodName;
    QLabel *lblStatus;
    QLabel *lblConfidence;
    QFrame *camera;
    QVBoxLayout *verticalLayout_2;
    QLabel *cameraLabel;
    QFrame *frame;
    QHBoxLayout *horizontalLayout;
    QPushButton *btnStart;
    QPushButton *btnStop;
    QSpacerItem *horizontalSpacer_19;
    QFrame *frame_4;
    QHBoxLayout *horizontalLayout_4;
    QLabel *lbltotal;
    QSpacerItem *horizontalSpacer_20;
    QFrame *Footer;
    QHBoxLayout *horizontalLayout_6;
    QLabel *footerLeft;
    QSpacerItem *horizontalSpacer_footer;
    QLabel *lblDateTime;
    QSpacerItem *horizontalSpacer;
    QLabel *footerRight;

    void setupUi(QWidget *Home)
    {
        if (Home->objectName().isEmpty())
            Home->setObjectName(QString::fromUtf8("Home"));
        Home->resize(1191, 798);
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(Home->sizePolicy().hasHeightForWidth());
        Home->setSizePolicy(sizePolicy);
        verticalLayout = new QVBoxLayout(Home);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        Header = new QFrame(Home);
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
        horizontalLayout_2 = new QHBoxLayout(Header);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        btnClose = new QPushButton(Header);
        btnClose->setObjectName(QString::fromUtf8("btnClose"));
        sizePolicy.setHeightForWidth(btnClose->sizePolicy().hasHeightForWidth());
        btnClose->setSizePolicy(sizePolicy);
        btnClose->setMinimumSize(QSize(70, 70));
        btnClose->setMaximumSize(QSize(70, 70));
        btnClose->setCursor(QCursor(Qt::PointingHandCursor));

        horizontalLayout_2->addWidget(btnClose);

        backButton = new QPushButton(Header);
        backButton->setObjectName(QString::fromUtf8("backButton"));
        sizePolicy.setHeightForWidth(backButton->sizePolicy().hasHeightForWidth());
        backButton->setSizePolicy(sizePolicy);
        backButton->setMinimumSize(QSize(70, 70));
        backButton->setMaximumSize(QSize(70, 70));
        backButton->setCursor(QCursor(Qt::PointingHandCursor));

        horizontalLayout_2->addWidget(backButton);

        horizontalSpacer_16 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_16);

        label_19 = new QLabel(Header);
        label_19->setObjectName(QString::fromUtf8("label_19"));
        sizePolicy.setHeightForWidth(label_19->sizePolicy().hasHeightForWidth());
        label_19->setSizePolicy(sizePolicy);
        label_19->setMinimumSize(QSize(120, 90));

        horizontalLayout_2->addWidget(label_19);

        horizontalSpacer_17 = new QSpacerItem(70, 20, QSizePolicy::Minimum, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_17);

        horizontalSpacer_18 = new QSpacerItem(328, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_18);

        reportButton = new QPushButton(Header);
        reportButton->setObjectName(QString::fromUtf8("reportButton"));
        sizePolicy.setHeightForWidth(reportButton->sizePolicy().hasHeightForWidth());
        reportButton->setSizePolicy(sizePolicy);
        reportButton->setMinimumSize(QSize(85, 85));
        reportButton->setMaximumSize(QSize(85, 85));
        reportButton->setCursor(QCursor(Qt::PointingHandCursor));

        horizontalLayout_2->addWidget(reportButton);


        verticalLayout->addWidget(Header);

        Counter = new QFrame(Home);
        Counter->setObjectName(QString::fromUtf8("Counter"));
        QSizePolicy sizePolicy2(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(Counter->sizePolicy().hasHeightForWidth());
        Counter->setSizePolicy(sizePolicy2);
        Counter->setMaximumSize(QSize(100000, 120));
        Counter->setFrameShape(QFrame::NoFrame);
        Counter->setFrameShadow(QFrame::Raised);
        horizontalLayout_5 = new QHBoxLayout(Counter);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        frame_3 = new QFrame(Counter);
        frame_3->setObjectName(QString::fromUtf8("frame_3"));
        QSizePolicy sizePolicy3(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(frame_3->sizePolicy().hasHeightForWidth());
        frame_3->setSizePolicy(sizePolicy3);
        frame_3->setMinimumSize(QSize(950, 0));
        frame_3->setFrameShape(QFrame::NoFrame);
        horizontalLayout_3 = new QHBoxLayout(frame_3);
        horizontalLayout_3->setSpacing(20);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        lblGood = new QLabel(frame_3);
        lblGood->setObjectName(QString::fromUtf8("lblGood"));

        horizontalLayout_3->addWidget(lblGood);

        lblBad = new QLabel(frame_3);
        lblBad->setObjectName(QString::fromUtf8("lblBad"));

        horizontalLayout_3->addWidget(lblBad);

        lblFoodName = new QLabel(frame_3);
        lblFoodName->setObjectName(QString::fromUtf8("lblFoodName"));

        horizontalLayout_3->addWidget(lblFoodName);

        lblStatus = new QLabel(frame_3);
        lblStatus->setObjectName(QString::fromUtf8("lblStatus"));

        horizontalLayout_3->addWidget(lblStatus);

        lblConfidence = new QLabel(frame_3);
        lblConfidence->setObjectName(QString::fromUtf8("lblConfidence"));

        horizontalLayout_3->addWidget(lblConfidence);


        horizontalLayout_5->addWidget(frame_3);


        verticalLayout->addWidget(Counter);

        camera = new QFrame(Home);
        camera->setObjectName(QString::fromUtf8("camera"));
        sizePolicy3.setHeightForWidth(camera->sizePolicy().hasHeightForWidth());
        camera->setSizePolicy(sizePolicy3);
        camera->setFrameShape(QFrame::NoFrame);
        camera->setFrameShadow(QFrame::Raised);
        verticalLayout_2 = new QVBoxLayout(camera);
        verticalLayout_2->setSpacing(0);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(10, 10, 10, 10);
        cameraLabel = new QLabel(camera);
        cameraLabel->setObjectName(QString::fromUtf8("cameraLabel"));
        QSizePolicy sizePolicy4(QSizePolicy::Ignored, QSizePolicy::Ignored);
        sizePolicy4.setHorizontalStretch(0);
        sizePolicy4.setVerticalStretch(0);
        sizePolicy4.setHeightForWidth(cameraLabel->sizePolicy().hasHeightForWidth());
        cameraLabel->setSizePolicy(sizePolicy4);
        cameraLabel->setScaledContents(false);
        cameraLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(cameraLabel);

        frame = new QFrame(camera);
        frame->setObjectName(QString::fromUtf8("frame"));
        frame->setEnabled(true);
        sizePolicy.setHeightForWidth(frame->sizePolicy().hasHeightForWidth());
        frame->setSizePolicy(sizePolicy);
        frame->setMaximumSize(QSize(10000, 110));
        frame->setFrameShape(QFrame::NoFrame);
        frame->setFrameShadow(QFrame::Raised);
        horizontalLayout = new QHBoxLayout(frame);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        btnStart = new QPushButton(frame);
        btnStart->setObjectName(QString::fromUtf8("btnStart"));
        sizePolicy.setHeightForWidth(btnStart->sizePolicy().hasHeightForWidth());
        btnStart->setSizePolicy(sizePolicy);
        btnStart->setMinimumSize(QSize(90, 90));
        btnStart->setMaximumSize(QSize(80, 80));
        btnStart->setCursor(QCursor(Qt::PointingHandCursor));

        horizontalLayout->addWidget(btnStart);

        btnStop = new QPushButton(frame);
        btnStop->setObjectName(QString::fromUtf8("btnStop"));
        sizePolicy.setHeightForWidth(btnStop->sizePolicy().hasHeightForWidth());
        btnStop->setSizePolicy(sizePolicy);
        btnStop->setMinimumSize(QSize(90, 90));
        btnStop->setMaximumSize(QSize(80, 80));
        btnStop->setCursor(QCursor(Qt::PointingHandCursor));

        horizontalLayout->addWidget(btnStop);

        horizontalSpacer_19 = new QSpacerItem(100, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_19);

        frame_4 = new QFrame(frame);
        frame_4->setObjectName(QString::fromUtf8("frame_4"));
        frame_4->setEnabled(true);
        sizePolicy.setHeightForWidth(frame_4->sizePolicy().hasHeightForWidth());
        frame_4->setSizePolicy(sizePolicy);
        frame_4->setMaximumSize(QSize(500, 120));
        frame_4->setFrameShape(QFrame::NoFrame);
        frame_4->setFrameShadow(QFrame::Raised);
        horizontalLayout_4 = new QHBoxLayout(frame_4);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        lbltotal = new QLabel(frame_4);
        lbltotal->setObjectName(QString::fromUtf8("lbltotal"));

        horizontalLayout_4->addWidget(lbltotal);


        horizontalLayout->addWidget(frame_4);

        horizontalSpacer_20 = new QSpacerItem(200, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_20);


        verticalLayout_2->addWidget(frame);


        verticalLayout->addWidget(camera);

        Footer = new QFrame(Home);
        Footer->setObjectName(QString::fromUtf8("Footer"));
        sizePolicy1.setHeightForWidth(Footer->sizePolicy().hasHeightForWidth());
        Footer->setSizePolicy(sizePolicy1);
        Footer->setMinimumSize(QSize(0, 60));
        Footer->setMaximumSize(QSize(16777215, 70));
        Footer->setFrameShape(QFrame::NoFrame);
        Footer->setFrameShadow(QFrame::Raised);
        horizontalLayout_6 = new QHBoxLayout(Footer);
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        footerLeft = new QLabel(Footer);
        footerLeft->setObjectName(QString::fromUtf8("footerLeft"));

        horizontalLayout_6->addWidget(footerLeft);

        horizontalSpacer_footer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer_footer);

        lblDateTime = new QLabel(Footer);
        lblDateTime->setObjectName(QString::fromUtf8("lblDateTime"));
        lblDateTime->setEnabled(true);
        lblDateTime->setCursor(QCursor(Qt::ArrowCursor));

        horizontalLayout_6->addWidget(lblDateTime);

        horizontalSpacer = new QSpacerItem(258, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_6->addItem(horizontalSpacer);

        footerRight = new QLabel(Footer);
        footerRight->setObjectName(QString::fromUtf8("footerRight"));

        horizontalLayout_6->addWidget(footerRight);


        verticalLayout->addWidget(Footer);


        retranslateUi(Home);

        QMetaObject::connectSlotsByName(Home);
    } // setupUi

    void retranslateUi(QWidget *Home)
    {
        Home->setWindowTitle(QApplication::translate("Home", "Vision Analytics Dashboard", nullptr));
#ifndef QT_NO_TOOLTIP
        btnClose->setToolTip(QApplication::translate("Home", "Close Application", nullptr));
#endif // QT_NO_TOOLTIP
        btnClose->setText(QString());
#ifndef QT_NO_TOOLTIP
        backButton->setToolTip(QApplication::translate("Home", "Close Application", nullptr));
#endif // QT_NO_TOOLTIP
        backButton->setText(QString());
        label_19->setText(QString());
#ifndef QT_NO_TOOLTIP
        reportButton->setToolTip(QApplication::translate("Home", "View Reports", nullptr));
#endif // QT_NO_TOOLTIP
        reportButton->setText(QString());
        lblGood->setText(QApplication::translate("Home", "\342\234\205 Good: 0", nullptr));
        lblBad->setText(QApplication::translate("Home", "\342\235\214 Bad: 0", nullptr));
        lblFoodName->setText(QApplication::translate("Home", "\360\237\215\216 Food: --", nullptr));
        lblStatus->setText(QApplication::translate("Home", "\360\237\224\215 Status: --", nullptr));
        lblConfidence->setText(QApplication::translate("Home", "\360\237\223\210 Confidence: --", nullptr));
        cameraLabel->setText(QApplication::translate("Home", "<html><head/><body>\n"
"<p align=\"center\">\n"
"<span style=\"font-size:28px; color:#00d4ff;\">\360\237\223\271 Live Camera Feed</span><br/><br/>\n"
"<img src=\":/images/camera.png\" width=\"180\" height=\"180\" /><br/><br/>\n"
"<span style=\"font-size:18px; color:#a0a0a0;\">Waiting for camera input...</span>\n"
"</p>\n"
"</body></html>", nullptr));
#ifndef QT_NO_TOOLTIP
        btnStart->setToolTip(QApplication::translate("Home", "Start Detection", nullptr));
#endif // QT_NO_TOOLTIP
        btnStart->setText(QString());
#ifndef QT_NO_TOOLTIP
        btnStop->setToolTip(QApplication::translate("Home", "Stop Detection", nullptr));
#endif // QT_NO_TOOLTIP
        btnStop->setText(QString());
        lbltotal->setText(QApplication::translate("Home", "\360\237\223\212 Total: 0", nullptr));
        footerLeft->setText(QApplication::translate("Home", "\302\251 2026 Food Inspection AI System", nullptr));
        lblDateTime->setText(QString());
        footerRight->setText(QApplication::translate("Home", "\360\237\244\226 Powered by IRS - Ishitva Robotic Systems", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Home: public Ui_Home {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HOME_H
