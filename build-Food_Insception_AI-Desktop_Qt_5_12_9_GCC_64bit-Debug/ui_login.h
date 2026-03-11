/********************************************************************************
** Form generated from reading UI file 'login.ui'
**
** Created by: Qt User Interface Compiler version 5.12.9
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGIN_H
#define UI_LOGIN_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Login
{
public:
    QHBoxLayout *horizontalLayout_2;
    QFrame *brandingSection;
    QVBoxLayout *verticalLayout_3;
    QSpacerItem *verticalSpacer_logoTop;
    QHBoxLayout *horizontalLayout_logo;
    QSpacerItem *horizontalSpacer_logoLeft;
    QLabel *brandLogo;
    QSpacerItem *horizontalSpacer_logoRight;
    QLabel *brandTitle;
    QLabel *brandSubtitle;
    QSpacerItem *verticalSpacer;
    QFrame *featuresFrame;
    QVBoxLayout *verticalLayout_4;
    QLabel *feature1;
    QLabel *feature2;
    QLabel *feature3;
    QLabel *feature4;
    QSpacerItem *verticalSpacer_2;
    QFrame *loginSection;
    QVBoxLayout *verticalLayout_5;
    QSpacerItem *verticalSpacer_3;
    QFrame *loginCard;
    QVBoxLayout *verticalLayout_2;
    QLabel *titleLabel;
    QLabel *subtitleLabel;
    QSpacerItem *verticalSpacer_4;
    QFrame *Login_cred;
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QLineEdit *usernameLineEdit;
    QLabel *label_2;
    QLineEdit *passwordLineEdit;
    QSpacerItem *verticalSpacer_5;
    QPushButton *loginButton;
    QSpacerItem *verticalSpacer_6;
    QLabel *infoLabel;

    void setupUi(QWidget *Login)
    {
        if (Login->objectName().isEmpty())
            Login->setObjectName(QString::fromUtf8("Login"));
        Login->resize(1218, 703);
        horizontalLayout_2 = new QHBoxLayout(Login);
        horizontalLayout_2->setSpacing(0);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        brandingSection = new QFrame(Login);
        brandingSection->setObjectName(QString::fromUtf8("brandingSection"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(brandingSection->sizePolicy().hasHeightForWidth());
        brandingSection->setSizePolicy(sizePolicy);
        brandingSection->setMinimumSize(QSize(500, 0));
        brandingSection->setFrameShape(QFrame::NoFrame);
        brandingSection->setFrameShadow(QFrame::Raised);
        verticalLayout_3 = new QVBoxLayout(brandingSection);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalSpacer_logoTop = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_3->addItem(verticalSpacer_logoTop);

        horizontalLayout_logo = new QHBoxLayout();
        horizontalLayout_logo->setSpacing(0);
        horizontalLayout_logo->setObjectName(QString::fromUtf8("horizontalLayout_logo"));
        horizontalLayout_logo->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalSpacer_logoLeft = new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_logo->addItem(horizontalSpacer_logoLeft);

        brandLogo = new QLabel(brandingSection);
        brandLogo->setObjectName(QString::fromUtf8("brandLogo"));
        brandLogo->setEnabled(true);
        QSizePolicy sizePolicy1(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(brandLogo->sizePolicy().hasHeightForWidth());
        brandLogo->setSizePolicy(sizePolicy1);
        brandLogo->setMinimumSize(QSize(400, 300));
        brandLogo->setMaximumSize(QSize(400, 300));
        brandLogo->setAlignment(Qt::AlignCenter);

        horizontalLayout_logo->addWidget(brandLogo);

        horizontalSpacer_logoRight = new QSpacerItem(20, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_logo->addItem(horizontalSpacer_logoRight);


        verticalLayout_3->addLayout(horizontalLayout_logo);

        brandTitle = new QLabel(brandingSection);
        brandTitle->setObjectName(QString::fromUtf8("brandTitle"));
        brandTitle->setAlignment(Qt::AlignCenter);

        verticalLayout_3->addWidget(brandTitle);

        brandSubtitle = new QLabel(brandingSection);
        brandSubtitle->setObjectName(QString::fromUtf8("brandSubtitle"));
        brandSubtitle->setAlignment(Qt::AlignCenter);
        brandSubtitle->setWordWrap(true);

        verticalLayout_3->addWidget(brandSubtitle);

        verticalSpacer = new QSpacerItem(20, 30, QSizePolicy::Minimum, QSizePolicy::Fixed);

        verticalLayout_3->addItem(verticalSpacer);

        featuresFrame = new QFrame(brandingSection);
        featuresFrame->setObjectName(QString::fromUtf8("featuresFrame"));
        featuresFrame->setFrameShape(QFrame::NoFrame);
        featuresFrame->setFrameShadow(QFrame::Raised);
        verticalLayout_4 = new QVBoxLayout(featuresFrame);
        verticalLayout_4->setSpacing(15);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        verticalLayout_4->setContentsMargins(25, 20, 25, 20);
        feature1 = new QLabel(featuresFrame);
        feature1->setObjectName(QString::fromUtf8("feature1"));

        verticalLayout_4->addWidget(feature1);

        feature2 = new QLabel(featuresFrame);
        feature2->setObjectName(QString::fromUtf8("feature2"));

        verticalLayout_4->addWidget(feature2);

        feature3 = new QLabel(featuresFrame);
        feature3->setObjectName(QString::fromUtf8("feature3"));

        verticalLayout_4->addWidget(feature3);

        feature4 = new QLabel(featuresFrame);
        feature4->setObjectName(QString::fromUtf8("feature4"));

        verticalLayout_4->addWidget(feature4);


        verticalLayout_3->addWidget(featuresFrame);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_3->addItem(verticalSpacer_2);


        horizontalLayout_2->addWidget(brandingSection);

        loginSection = new QFrame(Login);
        loginSection->setObjectName(QString::fromUtf8("loginSection"));
        QSizePolicy sizePolicy2(QSizePolicy::Preferred, QSizePolicy::Expanding);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(loginSection->sizePolicy().hasHeightForWidth());
        loginSection->setSizePolicy(sizePolicy2);
        loginSection->setMinimumSize(QSize(500, 0));
        loginSection->setMaximumSize(QSize(600, 16777215));
        loginSection->setFrameShape(QFrame::NoFrame);
        loginSection->setFrameShadow(QFrame::Raised);
        verticalLayout_5 = new QVBoxLayout(loginSection);
        verticalLayout_5->setSpacing(0);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        verticalLayout_5->setContentsMargins(0, 0, 0, 0);
        verticalSpacer_3 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_5->addItem(verticalSpacer_3);

        loginCard = new QFrame(loginSection);
        loginCard->setObjectName(QString::fromUtf8("loginCard"));
        QSizePolicy sizePolicy3(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(loginCard->sizePolicy().hasHeightForWidth());
        loginCard->setSizePolicy(sizePolicy3);
        loginCard->setMinimumSize(QSize(0, 450));
        loginCard->setMaximumSize(QSize(16777215, 500));
        loginCard->setFrameShape(QFrame::NoFrame);
        loginCard->setFrameShadow(QFrame::Raised);
        verticalLayout_2 = new QVBoxLayout(loginCard);
        verticalLayout_2->setSpacing(25);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(60, 40, 60, 40);
        titleLabel = new QLabel(loginCard);
        titleLabel->setObjectName(QString::fromUtf8("titleLabel"));
        titleLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(titleLabel);

        subtitleLabel = new QLabel(loginCard);
        subtitleLabel->setObjectName(QString::fromUtf8("subtitleLabel"));
        subtitleLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(subtitleLabel);

        verticalSpacer_4 = new QSpacerItem(20, 20, QSizePolicy::Minimum, QSizePolicy::Fixed);

        verticalLayout_2->addItem(verticalSpacer_4);

        Login_cred = new QFrame(loginCard);
        Login_cred->setObjectName(QString::fromUtf8("Login_cred"));
        Login_cred->setFrameShape(QFrame::NoFrame);
        Login_cred->setFrameShadow(QFrame::Raised);
        verticalLayout = new QVBoxLayout(Login_cred);
        verticalLayout->setSpacing(20);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(Login_cred);
        label->setObjectName(QString::fromUtf8("label"));

        verticalLayout->addWidget(label);

        usernameLineEdit = new QLineEdit(Login_cred);
        usernameLineEdit->setObjectName(QString::fromUtf8("usernameLineEdit"));
        usernameLineEdit->setMinimumSize(QSize(0, 48));

        verticalLayout->addWidget(usernameLineEdit);

        label_2 = new QLabel(Login_cred);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        verticalLayout->addWidget(label_2);

        passwordLineEdit = new QLineEdit(Login_cred);
        passwordLineEdit->setObjectName(QString::fromUtf8("passwordLineEdit"));
        passwordLineEdit->setMinimumSize(QSize(0, 48));
        passwordLineEdit->setEchoMode(QLineEdit::Password);

        verticalLayout->addWidget(passwordLineEdit);

        verticalSpacer_5 = new QSpacerItem(20, 15, QSizePolicy::Minimum, QSizePolicy::Fixed);

        verticalLayout->addItem(verticalSpacer_5);

        loginButton = new QPushButton(Login_cred);
        loginButton->setObjectName(QString::fromUtf8("loginButton"));
        loginButton->setMinimumSize(QSize(0, 52));
        loginButton->setCursor(QCursor(Qt::PointingHandCursor));

        verticalLayout->addWidget(loginButton);


        verticalLayout_2->addWidget(Login_cred);


        verticalLayout_5->addWidget(loginCard);

        verticalSpacer_6 = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_5->addItem(verticalSpacer_6);

        infoLabel = new QLabel(loginSection);
        infoLabel->setObjectName(QString::fromUtf8("infoLabel"));
        infoLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_5->addWidget(infoLabel);


        horizontalLayout_2->addWidget(loginSection);


        retranslateUi(Login);

        QMetaObject::connectSlotsByName(Login);
    } // setupUi

    void retranslateUi(QWidget *Login)
    {
        Login->setWindowTitle(QApplication::translate("Login", "Food Inspection AI - Login", nullptr));
        brandLogo->setText(QString());
        brandTitle->setText(QApplication::translate("Login", "Food Inspection AI", nullptr));
        brandSubtitle->setText(QApplication::translate("Login", "Intelligent Vision System for Quality Control & Safety Compliance", nullptr));
        feature1->setText(QApplication::translate("Login", "\342\234\223  Real-time Color Detection", nullptr));
        feature2->setText(QApplication::translate("Login", "\342\234\223  AI-Powered Quality Analysis", nullptr));
        feature3->setText(QApplication::translate("Login", "\342\234\223  Comprehensive Reporting", nullptr));
        feature4->setText(QApplication::translate("Login", "\342\234\223  24/7 Automated Monitoring", nullptr));
        titleLabel->setText(QApplication::translate("Login", "Welcome Back", nullptr));
        subtitleLabel->setText(QApplication::translate("Login", "Sign in to access your dashboard", nullptr));
        label->setText(QApplication::translate("Login", "User ID", nullptr));
        usernameLineEdit->setPlaceholderText(QApplication::translate("Login", "Enter your user ID", nullptr));
        label_2->setText(QApplication::translate("Login", "Password", nullptr));
        passwordLineEdit->setPlaceholderText(QApplication::translate("Login", "Enter your password", nullptr));
        loginButton->setText(QApplication::translate("Login", "Sign In", nullptr));
        infoLabel->setText(QApplication::translate("Login", "\302\251 2026 Food Inspection AI System. All rights reserved.", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Login: public Ui_Login {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGIN_H
