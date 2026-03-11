/********************************************************************************
** Form generated from reading UI file 'report.ui'
**
** Created by: Qt User Interface Compiler version 5.12.9
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_REPORT_H
#define UI_REPORT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Report
{
public:
    QVBoxLayout *verticalLayout;
    QWidget *widgettop;
    QHBoxLayout *horizontalLayout_4;
    QFrame *frameHeader_2;
    QHBoxLayout *horizontalLayout_5;
    QPushButton *btnClose;
    QPushButton *btnBack;
    QSpacerItem *horizontalSpacer_3;
    QLabel *label_6;
    QSpacerItem *horizontalSpacer_4;
    QPushButton *backButton;
    QFrame *frame_2;
    QHBoxLayout *horizontalLayout;
    QFrame *frame_3;
    QHBoxLayout *horizontalLayout_3;
    QLabel *lblFoodName;
    QLabel *lblCategory;
    QLabel *lblGoodPercent;
    QLabel *lblConfGood;
    QLabel *lblConfBad;
    QFrame *frameBottom;
    QHBoxLayout *horizontalLayout_2;
    QWidget *widgetMiddle;
    QVBoxLayout *verticalLayout_2;
    QWidget *frameChart_2;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label;
    QFrame *frame;
    QVBoxLayout *verticalLayout_3;
    QWidget *widget;
    QHBoxLayout *horizontalLayout_7;
    QLabel *bed_2;
    QLabel *good_2;
    QLabel *lbltotal;
    QTextEdit *textEdit;
    QWidget *sessionDetails;
    QVBoxLayout *verticalLayout_5;
    QLabel *startTime;
    QLabel *endTime;
    QLabel *totalTime;
    QLabel *actualTime;
    QLabel *lblTemperature;
    QPushButton *btnExport;
    QFrame *Footer;
    QHBoxLayout *horizontalLayout_8;
    QLabel *footerLeft;
    QSpacerItem *horizontalSpacer_footer;
    QLabel *lblDateTime;
    QSpacerItem *horizontalSpacer;
    QLabel *footerRight;

    void setupUi(QWidget *Report)
    {
        if (Report->objectName().isEmpty())
            Report->setObjectName(QString::fromUtf8("Report"));
        Report->resize(1219, 871);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(Report->sizePolicy().hasHeightForWidth());
        Report->setSizePolicy(sizePolicy);
        verticalLayout = new QVBoxLayout(Report);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        widgettop = new QWidget(Report);
        widgettop->setObjectName(QString::fromUtf8("widgettop"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(widgettop->sizePolicy().hasHeightForWidth());
        widgettop->setSizePolicy(sizePolicy1);
        widgettop->setMinimumSize(QSize(120, 0));
        widgettop->setMaximumSize(QSize(16777215, 120));
        horizontalLayout_4 = new QHBoxLayout(widgettop);
        horizontalLayout_4->setSpacing(0);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        horizontalLayout_4->setContentsMargins(0, 0, 0, 0);
        frameHeader_2 = new QFrame(widgettop);
        frameHeader_2->setObjectName(QString::fromUtf8("frameHeader_2"));
        sizePolicy1.setHeightForWidth(frameHeader_2->sizePolicy().hasHeightForWidth());
        frameHeader_2->setSizePolicy(sizePolicy1);
        frameHeader_2->setMinimumSize(QSize(0, 100));
        frameHeader_2->setMaximumSize(QSize(16777215, 110));
        frameHeader_2->setFrameShape(QFrame::NoFrame);
        horizontalLayout_5 = new QHBoxLayout(frameHeader_2);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        btnClose = new QPushButton(frameHeader_2);
        btnClose->setObjectName(QString::fromUtf8("btnClose"));
        QSizePolicy sizePolicy2(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(btnClose->sizePolicy().hasHeightForWidth());
        btnClose->setSizePolicy(sizePolicy2);
        btnClose->setMinimumSize(QSize(68, 68));
        btnClose->setMaximumSize(QSize(68, 68));
        btnClose->setCursor(QCursor(Qt::PointingHandCursor));

        horizontalLayout_5->addWidget(btnClose);

        btnBack = new QPushButton(frameHeader_2);
        btnBack->setObjectName(QString::fromUtf8("btnBack"));
        sizePolicy2.setHeightForWidth(btnBack->sizePolicy().hasHeightForWidth());
        btnBack->setSizePolicy(sizePolicy2);
        btnBack->setMinimumSize(QSize(68, 68));
        btnBack->setMaximumSize(QSize(68, 68));
        btnBack->setCursor(QCursor(Qt::PointingHandCursor));

        horizontalLayout_5->addWidget(btnBack);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_3);

        label_6 = new QLabel(frameHeader_2);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        sizePolicy2.setHeightForWidth(label_6->sizePolicy().hasHeightForWidth());
        label_6->setSizePolicy(sizePolicy2);
        label_6->setMinimumSize(QSize(110, 85));

        horizontalLayout_5->addWidget(label_6);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer_4);

        backButton = new QPushButton(frameHeader_2);
        backButton->setObjectName(QString::fromUtf8("backButton"));
        sizePolicy2.setHeightForWidth(backButton->sizePolicy().hasHeightForWidth());
        backButton->setSizePolicy(sizePolicy2);
        backButton->setMinimumSize(QSize(68, 68));
        backButton->setMaximumSize(QSize(68, 68));
        backButton->setCursor(QCursor(Qt::PointingHandCursor));

        horizontalLayout_5->addWidget(backButton);


        horizontalLayout_4->addWidget(frameHeader_2);


        verticalLayout->addWidget(widgettop);

        frame_2 = new QFrame(Report);
        frame_2->setObjectName(QString::fromUtf8("frame_2"));
        QSizePolicy sizePolicy3(QSizePolicy::Minimum, QSizePolicy::Fixed);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(frame_2->sizePolicy().hasHeightForWidth());
        frame_2->setSizePolicy(sizePolicy3);
        frame_2->setMaximumSize(QSize(16777215, 110));
        frame_2->setFrameShape(QFrame::NoFrame);
        horizontalLayout = new QHBoxLayout(frame_2);
        horizontalLayout->setSpacing(10);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(20, 15, 20, 15);
        frame_3 = new QFrame(frame_2);
        frame_3->setObjectName(QString::fromUtf8("frame_3"));
        QSizePolicy sizePolicy4(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy4.setHorizontalStretch(0);
        sizePolicy4.setVerticalStretch(0);
        sizePolicy4.setHeightForWidth(frame_3->sizePolicy().hasHeightForWidth());
        frame_3->setSizePolicy(sizePolicy4);
        frame_3->setMinimumSize(QSize(950, 0));
        frame_3->setFrameShape(QFrame::NoFrame);
        horizontalLayout_3 = new QHBoxLayout(frame_3);
        horizontalLayout_3->setSpacing(20);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        lblFoodName = new QLabel(frame_3);
        lblFoodName->setObjectName(QString::fromUtf8("lblFoodName"));

        horizontalLayout_3->addWidget(lblFoodName);

        lblCategory = new QLabel(frame_3);
        lblCategory->setObjectName(QString::fromUtf8("lblCategory"));

        horizontalLayout_3->addWidget(lblCategory);

        lblGoodPercent = new QLabel(frame_3);
        lblGoodPercent->setObjectName(QString::fromUtf8("lblGoodPercent"));

        horizontalLayout_3->addWidget(lblGoodPercent);

        lblConfGood = new QLabel(frame_3);
        lblConfGood->setObjectName(QString::fromUtf8("lblConfGood"));

        horizontalLayout_3->addWidget(lblConfGood);

        lblConfBad = new QLabel(frame_3);
        lblConfBad->setObjectName(QString::fromUtf8("lblConfBad"));

        horizontalLayout_3->addWidget(lblConfBad);


        horizontalLayout->addWidget(frame_3);


        verticalLayout->addWidget(frame_2);

        frameBottom = new QFrame(Report);
        frameBottom->setObjectName(QString::fromUtf8("frameBottom"));
        frameBottom->setFrameShape(QFrame::NoFrame);
        horizontalLayout_2 = new QHBoxLayout(frameBottom);
        horizontalLayout_2->setSpacing(20);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        widgetMiddle = new QWidget(frameBottom);
        widgetMiddle->setObjectName(QString::fromUtf8("widgetMiddle"));
        verticalLayout_2 = new QVBoxLayout(widgetMiddle);
        verticalLayout_2->setSpacing(10);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(15, 15, 15, 15);
        frameChart_2 = new QWidget(widgetMiddle);
        frameChart_2->setObjectName(QString::fromUtf8("frameChart_2"));
        QSizePolicy sizePolicy5(QSizePolicy::Minimum, QSizePolicy::Expanding);
        sizePolicy5.setHorizontalStretch(0);
        sizePolicy5.setVerticalStretch(0);
        sizePolicy5.setHeightForWidth(frameChart_2->sizePolicy().hasHeightForWidth());
        frameChart_2->setSizePolicy(sizePolicy5);
        horizontalLayout_6 = new QHBoxLayout(frameChart_2);
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        label = new QLabel(frameChart_2);
        label->setObjectName(QString::fromUtf8("label"));
        QSizePolicy sizePolicy6(QSizePolicy::Minimum, QSizePolicy::Preferred);
        sizePolicy6.setHorizontalStretch(0);
        sizePolicy6.setVerticalStretch(0);
        sizePolicy6.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy6);

        horizontalLayout_6->addWidget(label);


        verticalLayout_2->addWidget(frameChart_2);


        horizontalLayout_2->addWidget(widgetMiddle);

        frame = new QFrame(frameBottom);
        frame->setObjectName(QString::fromUtf8("frame"));
        sizePolicy.setHeightForWidth(frame->sizePolicy().hasHeightForWidth());
        frame->setSizePolicy(sizePolicy);
        frame->setMaximumSize(QSize(1000, 16777215));
        frame->setFrameShape(QFrame::NoFrame);
        verticalLayout_3 = new QVBoxLayout(frame);
        verticalLayout_3->setSpacing(15);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_3->setContentsMargins(20, 20, 20, 20);
        widget = new QWidget(frame);
        widget->setObjectName(QString::fromUtf8("widget"));
        sizePolicy1.setHeightForWidth(widget->sizePolicy().hasHeightForWidth());
        widget->setSizePolicy(sizePolicy1);
        widget->setMinimumSize(QSize(0, 100));
        widget->setMaximumSize(QSize(1000, 120));
        horizontalLayout_7 = new QHBoxLayout(widget);
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        bed_2 = new QLabel(widget);
        bed_2->setObjectName(QString::fromUtf8("bed_2"));

        horizontalLayout_7->addWidget(bed_2);

        good_2 = new QLabel(widget);
        good_2->setObjectName(QString::fromUtf8("good_2"));

        horizontalLayout_7->addWidget(good_2);

        lbltotal = new QLabel(widget);
        lbltotal->setObjectName(QString::fromUtf8("lbltotal"));

        horizontalLayout_7->addWidget(lbltotal);


        verticalLayout_3->addWidget(widget);

        textEdit = new QTextEdit(frame);
        textEdit->setObjectName(QString::fromUtf8("textEdit"));
        QSizePolicy sizePolicy7(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy7.setHorizontalStretch(0);
        sizePolicy7.setVerticalStretch(0);
        sizePolicy7.setHeightForWidth(textEdit->sizePolicy().hasHeightForWidth());
        textEdit->setSizePolicy(sizePolicy7);
        textEdit->setMaximumSize(QSize(1000, 60));

        verticalLayout_3->addWidget(textEdit);

        sessionDetails = new QWidget(frame);
        sessionDetails->setObjectName(QString::fromUtf8("sessionDetails"));
        sizePolicy6.setHeightForWidth(sessionDetails->sizePolicy().hasHeightForWidth());
        sessionDetails->setSizePolicy(sizePolicy6);
        verticalLayout_5 = new QVBoxLayout(sessionDetails);
        verticalLayout_5->setSpacing(10);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        startTime = new QLabel(sessionDetails);
        startTime->setObjectName(QString::fromUtf8("startTime"));
        sizePolicy1.setHeightForWidth(startTime->sizePolicy().hasHeightForWidth());
        startTime->setSizePolicy(sizePolicy1);

        verticalLayout_5->addWidget(startTime);

        endTime = new QLabel(sessionDetails);
        endTime->setObjectName(QString::fromUtf8("endTime"));

        verticalLayout_5->addWidget(endTime);

        totalTime = new QLabel(sessionDetails);
        totalTime->setObjectName(QString::fromUtf8("totalTime"));

        verticalLayout_5->addWidget(totalTime);

        actualTime = new QLabel(sessionDetails);
        actualTime->setObjectName(QString::fromUtf8("actualTime"));

        verticalLayout_5->addWidget(actualTime);


        verticalLayout_3->addWidget(sessionDetails);

        lblTemperature = new QLabel(frame);
        lblTemperature->setObjectName(QString::fromUtf8("lblTemperature"));

        verticalLayout_3->addWidget(lblTemperature);

        btnExport = new QPushButton(frame);
        btnExport->setObjectName(QString::fromUtf8("btnExport"));
        sizePolicy2.setHeightForWidth(btnExport->sizePolicy().hasHeightForWidth());
        btnExport->setSizePolicy(sizePolicy2);
        btnExport->setMinimumSize(QSize(110, 110));
        btnExport->setMaximumSize(QSize(110, 110));
        btnExport->setCursor(QCursor(Qt::PointingHandCursor));

        verticalLayout_3->addWidget(btnExport);


        horizontalLayout_2->addWidget(frame);


        verticalLayout->addWidget(frameBottom);

        Footer = new QFrame(Report);
        Footer->setObjectName(QString::fromUtf8("Footer"));
        sizePolicy.setHeightForWidth(Footer->sizePolicy().hasHeightForWidth());
        Footer->setSizePolicy(sizePolicy);
        Footer->setMinimumSize(QSize(0, 60));
        Footer->setMaximumSize(QSize(16777215, 70));
        Footer->setFrameShape(QFrame::NoFrame);
        Footer->setFrameShadow(QFrame::Raised);
        horizontalLayout_8 = new QHBoxLayout(Footer);
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        footerLeft = new QLabel(Footer);
        footerLeft->setObjectName(QString::fromUtf8("footerLeft"));

        horizontalLayout_8->addWidget(footerLeft);

        horizontalSpacer_footer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer_footer);

        lblDateTime = new QLabel(Footer);
        lblDateTime->setObjectName(QString::fromUtf8("lblDateTime"));
        sizePolicy.setHeightForWidth(lblDateTime->sizePolicy().hasHeightForWidth());
        lblDateTime->setSizePolicy(sizePolicy);

        horizontalLayout_8->addWidget(lblDateTime);

        horizontalSpacer = new QSpacerItem(258, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_8->addItem(horizontalSpacer);

        footerRight = new QLabel(Footer);
        footerRight->setObjectName(QString::fromUtf8("footerRight"));

        horizontalLayout_8->addWidget(footerRight);


        verticalLayout->addWidget(Footer);


        retranslateUi(Report);

        QMetaObject::connectSlotsByName(Report);
    } // setupUi

    void retranslateUi(QWidget *Report)
    {
        Report->setWindowTitle(QApplication::translate("Report", "Analytics Dashboard", nullptr));
#ifndef QT_NO_TOOLTIP
        btnClose->setToolTip(QApplication::translate("Report", "Close", nullptr));
#endif // QT_NO_TOOLTIP
        btnClose->setText(QString());
#ifndef QT_NO_TOOLTIP
        btnBack->setToolTip(QApplication::translate("Report", "Close", nullptr));
#endif // QT_NO_TOOLTIP
        btnBack->setText(QString());
        label_6->setText(QString());
#ifndef QT_NO_TOOLTIP
        backButton->setToolTip(QApplication::translate("Report", "Home", nullptr));
#endif // QT_NO_TOOLTIP
        backButton->setText(QString());
        lblFoodName->setText(QApplication::translate("Report", "\360\237\215\216 Food: --", nullptr));
        lblCategory->setText(QApplication::translate("Report", "\360\237\223\202 Category: --", nullptr));
        lblGoodPercent->setText(QApplication::translate("Report", "\360\237\223\212 Good Rate: --", nullptr));
        lblConfGood->setText(QApplication::translate("Report", "\342\234\205 Avg Conf Good: --", nullptr));
        lblConfBad->setText(QApplication::translate("Report", "\342\235\214 Avg Conf Bad: --", nullptr));
        label->setText(QApplication::translate("Report", "\360\237\223\210 Data Visualization", nullptr));
        bed_2->setText(QApplication::translate("Report", "\342\235\214 Bad: 0", nullptr));
        good_2->setText(QApplication::translate("Report", "\342\234\205 Good: 0", nullptr));
        lbltotal->setText(QApplication::translate("Report", "Total :", nullptr));
        textEdit->setHtml(QApplication::translate("Report", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"</style></head><body style=\" font-family:'Ubuntu'; font-size:11pt; font-weight:400; font-style:normal;\">\n"
"<p align=\"center\" style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:18pt; font-weight:696;\">\360\237\225\231 Session Timing Details</span></p></body></html>", nullptr));
        startTime->setText(QApplication::translate("Report", "<html><head/><body><p>\360\237\225\220 <span style=\" font-weight:600;\">Session Start Time:</span> --:--:--</p></body></html>", nullptr));
        endTime->setText(QApplication::translate("Report", "<html><head/><body><p>\360\237\225\220 <span style=\" font-weight:600;\">Session End Time:</span> --:--:--</p></body></html>", nullptr));
        totalTime->setText(QApplication::translate("Report", "<html><head/><body><p>\342\217\261\357\270\217 <span style=\" font-weight:600;\">Session Total Time:</span> --:--:--</p></body></html>", nullptr));
        actualTime->setText(QApplication::translate("Report", "<html><head/><body><p>\342\214\232 <span style=\" font-weight:600;\">Session Actual Time:</span> --:--:--</p></body></html>", nullptr));
        lblTemperature->setText(QApplication::translate("Report", "<html><head/><body><p>\360\237\214\241\357\270\217 <span style=\" font-size:15pt; font-weight:600;\">Temperature:</span> --\302\260C</p></body></html>", nullptr));
#ifndef QT_NO_TOOLTIP
        btnExport->setToolTip(QApplication::translate("Report", "Export to PDF", nullptr));
#endif // QT_NO_TOOLTIP
        btnExport->setText(QString());
        footerLeft->setText(QApplication::translate("Report", "\302\251 2026 Food Inspection AI System", nullptr));
        lblDateTime->setText(QString());
        footerRight->setText(QApplication::translate("Report", "\360\237\244\226 Powered by IRS - Ishitva Robotic Systems", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Report: public Ui_Report {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_REPORT_H
