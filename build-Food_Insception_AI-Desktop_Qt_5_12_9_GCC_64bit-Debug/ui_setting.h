/********************************************************************************
** Form generated from reading UI file 'setting.ui'
**
** Created by: Qt User Interface Compiler version 5.12.9
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SETTING_H
#define UI_SETTING_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Setting
{
public:
    QVBoxLayout *verticalLayout;
    QFrame *frameHeader_2;
    QHBoxLayout *headerLayout;
    QPushButton *btnClose;
    QPushButton *btnBack;
    QSpacerItem *hSpacer1;
    QLabel *label_6;
    QSpacerItem *hSpacer2;
    QPushButton *backButton;
    QHBoxLayout *tabBarLayout;
    QPushButton *tabAppearance;
    QPushButton *tabGeneral;
    QPushButton *tabHelp;
    QSpacerItem *tabSpacer;
    QStackedWidget *stackedPages;
    QWidget *pageAppearance;
    QHBoxLayout *appearanceRow;
    QFrame *themeCard;
    QVBoxLayout *themeCardLayout;
    QLabel *lblTheme;
    QLabel *lblThemeDesc;
    QPushButton *btnLightTheme;
    QPushButton *btnDarkTheme;
    QSpacerItem *themeSpacer;
    QFrame *languageCard;
    QVBoxLayout *langCardLayout;
    QLabel *lblLanguage;
    QLabel *lblLanguageDesc;
    QComboBox *languageCombo;
    QFrame *previewInnerFrame;
    QVBoxLayout *previewCardLayout;
    QLabel *lblPreview;
    QTextEdit *previewText;
    QSpacerItem *langSpacer;
    QFrame *actionCard;
    QVBoxLayout *actionCardLayout;
    QLabel *lblActions;
    QLabel *lblActionsDesc;
    QPushButton *btnApply;
    QPushButton *btnReset;
    QSpacerItem *actionSpacer;
    QWidget *pageGeneral;
    QHBoxLayout *generalRow;
    QFrame *optionsCard;
    QVBoxLayout *optCardLayout;
    QLabel *lblOptions;
    QLabel *lblOptionsDesc;
    QCheckBox *notificationsCheck;
    QCheckBox *soundCheck;
    QCheckBox *autoSaveCheck;
    QCheckBox *analyticsCheck;
    QSpacerItem *optSpacer;
    QFrame *cameraCard;
    QVBoxLayout *cameraCardLayout;
    QLabel *lblCamera;
    QLabel *lblCameraDesc;
    QCheckBox *autoCapCheck;
    QCheckBox *mirrorCheck;
    QCheckBox *overlayCheck;
    QSpacerItem *camSpacer;
    QFrame *generalActionCard;
    QVBoxLayout *genActionLayout;
    QLabel *lblGenActions;
    QLabel *lblGenActionsDesc;
    QPushButton *btnApplyGen;
    QPushButton *btnResetGen;
    QSpacerItem *genActSpacer;
    QWidget *pageHelp;
    QHBoxLayout *helpRow;
    QFrame *faqCard;
    QVBoxLayout *faqCardLayout;
    QLabel *lblFaq;
    QLabel *lblFaqDesc;
    QScrollArea *faqScroll;
    QWidget *faqScrollContents;
    QVBoxLayout *faqScrollLayout;
    QFrame *faqItem1;
    QVBoxLayout *faq1Layout;
    QLabel *faq1Q;
    QLabel *faq1A;
    QFrame *faqItem2;
    QVBoxLayout *faq2Layout;
    QLabel *faq2Q;
    QLabel *faq2A;
    QFrame *faqItem3;
    QVBoxLayout *faq3Layout;
    QLabel *faq3Q;
    QLabel *faq3A;
    QFrame *faqItem4;
    QVBoxLayout *faq4Layout;
    QLabel *faq4Q;
    QLabel *faq4A;
    QSpacerItem *faqSpacer;
    QFrame *shortcutsCard;
    QVBoxLayout *shortcutsLayout;
    QLabel *lblShortcuts;
    QLabel *lblShortcutsDesc;
    QFrame *scRow1;
    QHBoxLayout *sc1Layout;
    QLabel *sc1Key;
    QSpacerItem *sc1sp;
    QLabel *sc1Desc;
    QFrame *scRow2;
    QHBoxLayout *sc2Layout;
    QLabel *sc2Key;
    QSpacerItem *sc2sp;
    QLabel *sc2Desc;
    QFrame *scRow3;
    QHBoxLayout *sc3Layout;
    QLabel *sc3Key;
    QSpacerItem *sc3sp;
    QLabel *sc3Desc;
    QFrame *scRow4;
    QHBoxLayout *sc4Layout;
    QLabel *sc4Key;
    QSpacerItem *sc4sp;
    QLabel *sc4Desc;
    QFrame *scRow5;
    QHBoxLayout *sc5Layout;
    QLabel *sc5Key;
    QSpacerItem *sc5sp;
    QLabel *sc5Desc;
    QSpacerItem *scSpacer;
    QFrame *aboutCard;
    QVBoxLayout *aboutLayout;
    QLabel *lblAbout;
    QLabel *lblAboutDesc;
    QLabel *lblAppName;
    QLabel *lblVersion;
    QLabel *lblCompany;
    QLabel *lblCopyright;
    QLabel *lblSupportTitle;
    QLabel *lblSupportEmail;
    QSpacerItem *aboutSpacer;
    QFrame *Footer;
    QHBoxLayout *footerLayout;
    QLabel *footerLeft_4;
    QSpacerItem *footerSpacer1;
    QLabel *lblDateTime_4;
    QSpacerItem *footerSpacer2;
    QLabel *footerRight_4;

    void setupUi(QWidget *Setting)
    {
        if (Setting->objectName().isEmpty())
            Setting->setObjectName(QString::fromUtf8("Setting"));
        Setting->resize(1280, 820);
        verticalLayout = new QVBoxLayout(Setting);
        verticalLayout->setSpacing(10);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(14, 14, 14, 12);
        frameHeader_2 = new QFrame(Setting);
        frameHeader_2->setObjectName(QString::fromUtf8("frameHeader_2"));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(frameHeader_2->sizePolicy().hasHeightForWidth());
        frameHeader_2->setSizePolicy(sizePolicy);
        frameHeader_2->setMinimumSize(QSize(0, 100));
        frameHeader_2->setMaximumSize(QSize(16777215, 110));
        frameHeader_2->setFrameShape(QFrame::NoFrame);
        headerLayout = new QHBoxLayout(frameHeader_2);
        headerLayout->setSpacing(10);
        headerLayout->setObjectName(QString::fromUtf8("headerLayout"));
        headerLayout->setContentsMargins(12, -1, 12, -1);
        btnClose = new QPushButton(frameHeader_2);
        btnClose->setObjectName(QString::fromUtf8("btnClose"));
        btnClose->setMinimumSize(QSize(68, 68));
        btnClose->setMaximumSize(QSize(68, 68));
        btnClose->setCursor(QCursor(Qt::PointingHandCursor));
        btnClose->setStyleSheet(QString::fromUtf8("border-image: url(:/images/close.png) 0 0 0 0 stretch stretch;"));

        headerLayout->addWidget(btnClose);

        btnBack = new QPushButton(frameHeader_2);
        btnBack->setObjectName(QString::fromUtf8("btnBack"));
        btnBack->setMinimumSize(QSize(68, 68));
        btnBack->setMaximumSize(QSize(68, 68));
        btnBack->setCursor(QCursor(Qt::PointingHandCursor));
        btnBack->setStyleSheet(QString::fromUtf8("    border-image: url(:/images/back.png) 0 0 0 0 stretch stretch;\n"
""));

        headerLayout->addWidget(btnBack);

        hSpacer1 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        headerLayout->addItem(hSpacer1);

        label_6 = new QLabel(frameHeader_2);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setMinimumSize(QSize(110, 85));
        label_6->setStyleSheet(QString::fromUtf8("border-image: url(:/images/logo.png) 0 0 0 0 stretch stretch;\n"
""));

        headerLayout->addWidget(label_6);

        hSpacer2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        headerLayout->addItem(hSpacer2);

        backButton = new QPushButton(frameHeader_2);
        backButton->setObjectName(QString::fromUtf8("backButton"));
        backButton->setMinimumSize(QSize(68, 68));
        backButton->setMaximumSize(QSize(68, 68));
        backButton->setCursor(QCursor(Qt::PointingHandCursor));
        backButton->setStyleSheet(QString::fromUtf8("    border-image: url(:/images/home.png) 0 0 0 0 stretch stretch;\n"
""));

        headerLayout->addWidget(backButton);


        verticalLayout->addWidget(frameHeader_2);

        tabBarLayout = new QHBoxLayout();
        tabBarLayout->setSpacing(8);
        tabBarLayout->setObjectName(QString::fromUtf8("tabBarLayout"));
        tabBarLayout->setContentsMargins(0, -1, -1, -1);
        tabAppearance = new QPushButton(Setting);
        tabAppearance->setObjectName(QString::fromUtf8("tabAppearance"));
        tabAppearance->setMinimumSize(QSize(180, 42));
        tabAppearance->setCursor(QCursor(Qt::PointingHandCursor));
        tabAppearance->setCheckable(true);
        tabAppearance->setChecked(true);

        tabBarLayout->addWidget(tabAppearance);

        tabGeneral = new QPushButton(Setting);
        tabGeneral->setObjectName(QString::fromUtf8("tabGeneral"));
        tabGeneral->setMinimumSize(QSize(180, 42));
        tabGeneral->setCursor(QCursor(Qt::PointingHandCursor));
        tabGeneral->setCheckable(true);

        tabBarLayout->addWidget(tabGeneral);

        tabHelp = new QPushButton(Setting);
        tabHelp->setObjectName(QString::fromUtf8("tabHelp"));
        tabHelp->setMinimumSize(QSize(180, 42));
        tabHelp->setCursor(QCursor(Qt::PointingHandCursor));
        tabHelp->setCheckable(true);

        tabBarLayout->addWidget(tabHelp);

        tabSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        tabBarLayout->addItem(tabSpacer);


        verticalLayout->addLayout(tabBarLayout);

        stackedPages = new QStackedWidget(Setting);
        stackedPages->setObjectName(QString::fromUtf8("stackedPages"));
        pageAppearance = new QWidget();
        pageAppearance->setObjectName(QString::fromUtf8("pageAppearance"));
        appearanceRow = new QHBoxLayout(pageAppearance);
        appearanceRow->setSpacing(16);
        appearanceRow->setObjectName(QString::fromUtf8("appearanceRow"));
        appearanceRow->setContentsMargins(0, 0, 0, 0);
        themeCard = new QFrame(pageAppearance);
        themeCard->setObjectName(QString::fromUtf8("themeCard"));
        themeCard->setFrameShape(QFrame::NoFrame);
        themeCardLayout = new QVBoxLayout(themeCard);
        themeCardLayout->setSpacing(18);
        themeCardLayout->setObjectName(QString::fromUtf8("themeCardLayout"));
        themeCardLayout->setContentsMargins(28, 28, 28, 28);
        lblTheme = new QLabel(themeCard);
        lblTheme->setObjectName(QString::fromUtf8("lblTheme"));

        themeCardLayout->addWidget(lblTheme);

        lblThemeDesc = new QLabel(themeCard);
        lblThemeDesc->setObjectName(QString::fromUtf8("lblThemeDesc"));

        themeCardLayout->addWidget(lblThemeDesc);

        btnLightTheme = new QPushButton(themeCard);
        btnLightTheme->setObjectName(QString::fromUtf8("btnLightTheme"));
        btnLightTheme->setMinimumSize(QSize(0, 90));
        btnLightTheme->setCursor(QCursor(Qt::PointingHandCursor));

        themeCardLayout->addWidget(btnLightTheme);

        btnDarkTheme = new QPushButton(themeCard);
        btnDarkTheme->setObjectName(QString::fromUtf8("btnDarkTheme"));
        btnDarkTheme->setMinimumSize(QSize(0, 90));
        btnDarkTheme->setCursor(QCursor(Qt::PointingHandCursor));

        themeCardLayout->addWidget(btnDarkTheme);

        themeSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        themeCardLayout->addItem(themeSpacer);


        appearanceRow->addWidget(themeCard);

        languageCard = new QFrame(pageAppearance);
        languageCard->setObjectName(QString::fromUtf8("languageCard"));
        languageCard->setFrameShape(QFrame::NoFrame);
        langCardLayout = new QVBoxLayout(languageCard);
        langCardLayout->setSpacing(18);
        langCardLayout->setObjectName(QString::fromUtf8("langCardLayout"));
        langCardLayout->setContentsMargins(28, 28, 28, 28);
        lblLanguage = new QLabel(languageCard);
        lblLanguage->setObjectName(QString::fromUtf8("lblLanguage"));

        langCardLayout->addWidget(lblLanguage);

        lblLanguageDesc = new QLabel(languageCard);
        lblLanguageDesc->setObjectName(QString::fromUtf8("lblLanguageDesc"));

        langCardLayout->addWidget(lblLanguageDesc);

        languageCombo = new QComboBox(languageCard);
        languageCombo->setObjectName(QString::fromUtf8("languageCombo"));
        languageCombo->setMinimumSize(QSize(0, 50));
        languageCombo->setCursor(QCursor(Qt::PointingHandCursor));

        langCardLayout->addWidget(languageCombo);

        previewInnerFrame = new QFrame(languageCard);
        previewInnerFrame->setObjectName(QString::fromUtf8("previewInnerFrame"));
        previewInnerFrame->setFrameShape(QFrame::NoFrame);
        previewCardLayout = new QVBoxLayout(previewInnerFrame);
        previewCardLayout->setSpacing(10);
        previewCardLayout->setObjectName(QString::fromUtf8("previewCardLayout"));
        previewCardLayout->setContentsMargins(14, 14, 14, 14);
        lblPreview = new QLabel(previewInnerFrame);
        lblPreview->setObjectName(QString::fromUtf8("lblPreview"));

        previewCardLayout->addWidget(lblPreview);

        previewText = new QTextEdit(previewInnerFrame);
        previewText->setObjectName(QString::fromUtf8("previewText"));
        previewText->setMinimumSize(QSize(0, 100));
        previewText->setReadOnly(true);

        previewCardLayout->addWidget(previewText);


        langCardLayout->addWidget(previewInnerFrame);

        langSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        langCardLayout->addItem(langSpacer);


        appearanceRow->addWidget(languageCard);

        actionCard = new QFrame(pageAppearance);
        actionCard->setObjectName(QString::fromUtf8("actionCard"));
        actionCard->setFrameShape(QFrame::NoFrame);
        actionCardLayout = new QVBoxLayout(actionCard);
        actionCardLayout->setSpacing(18);
        actionCardLayout->setObjectName(QString::fromUtf8("actionCardLayout"));
        actionCardLayout->setContentsMargins(28, 28, 28, 28);
        lblActions = new QLabel(actionCard);
        lblActions->setObjectName(QString::fromUtf8("lblActions"));

        actionCardLayout->addWidget(lblActions);

        lblActionsDesc = new QLabel(actionCard);
        lblActionsDesc->setObjectName(QString::fromUtf8("lblActionsDesc"));

        actionCardLayout->addWidget(lblActionsDesc);

        btnApply = new QPushButton(actionCard);
        btnApply->setObjectName(QString::fromUtf8("btnApply"));
        btnApply->setMinimumSize(QSize(0, 60));
        btnApply->setCursor(QCursor(Qt::PointingHandCursor));

        actionCardLayout->addWidget(btnApply);

        btnReset = new QPushButton(actionCard);
        btnReset->setObjectName(QString::fromUtf8("btnReset"));
        btnReset->setMinimumSize(QSize(0, 60));
        btnReset->setCursor(QCursor(Qt::PointingHandCursor));

        actionCardLayout->addWidget(btnReset);

        actionSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        actionCardLayout->addItem(actionSpacer);


        appearanceRow->addWidget(actionCard);

        stackedPages->addWidget(pageAppearance);
        pageGeneral = new QWidget();
        pageGeneral->setObjectName(QString::fromUtf8("pageGeneral"));
        generalRow = new QHBoxLayout(pageGeneral);
        generalRow->setSpacing(16);
        generalRow->setObjectName(QString::fromUtf8("generalRow"));
        generalRow->setContentsMargins(0, 0, 0, 0);
        optionsCard = new QFrame(pageGeneral);
        optionsCard->setObjectName(QString::fromUtf8("optionsCard"));
        optionsCard->setFrameShape(QFrame::NoFrame);
        optCardLayout = new QVBoxLayout(optionsCard);
        optCardLayout->setSpacing(18);
        optCardLayout->setObjectName(QString::fromUtf8("optCardLayout"));
        optCardLayout->setContentsMargins(28, 28, 28, 28);
        lblOptions = new QLabel(optionsCard);
        lblOptions->setObjectName(QString::fromUtf8("lblOptions"));

        optCardLayout->addWidget(lblOptions);

        lblOptionsDesc = new QLabel(optionsCard);
        lblOptionsDesc->setObjectName(QString::fromUtf8("lblOptionsDesc"));

        optCardLayout->addWidget(lblOptionsDesc);

        notificationsCheck = new QCheckBox(optionsCard);
        notificationsCheck->setObjectName(QString::fromUtf8("notificationsCheck"));
        notificationsCheck->setMinimumSize(QSize(0, 44));
        notificationsCheck->setCursor(QCursor(Qt::PointingHandCursor));

        optCardLayout->addWidget(notificationsCheck);

        soundCheck = new QCheckBox(optionsCard);
        soundCheck->setObjectName(QString::fromUtf8("soundCheck"));
        soundCheck->setMinimumSize(QSize(0, 44));
        soundCheck->setCursor(QCursor(Qt::PointingHandCursor));

        optCardLayout->addWidget(soundCheck);

        autoSaveCheck = new QCheckBox(optionsCard);
        autoSaveCheck->setObjectName(QString::fromUtf8("autoSaveCheck"));
        autoSaveCheck->setMinimumSize(QSize(0, 44));
        autoSaveCheck->setCursor(QCursor(Qt::PointingHandCursor));

        optCardLayout->addWidget(autoSaveCheck);

        analyticsCheck = new QCheckBox(optionsCard);
        analyticsCheck->setObjectName(QString::fromUtf8("analyticsCheck"));
        analyticsCheck->setMinimumSize(QSize(0, 44));
        analyticsCheck->setCursor(QCursor(Qt::PointingHandCursor));

        optCardLayout->addWidget(analyticsCheck);

        optSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        optCardLayout->addItem(optSpacer);


        generalRow->addWidget(optionsCard);

        cameraCard = new QFrame(pageGeneral);
        cameraCard->setObjectName(QString::fromUtf8("cameraCard"));
        cameraCard->setFrameShape(QFrame::NoFrame);
        cameraCardLayout = new QVBoxLayout(cameraCard);
        cameraCardLayout->setSpacing(18);
        cameraCardLayout->setObjectName(QString::fromUtf8("cameraCardLayout"));
        cameraCardLayout->setContentsMargins(28, 28, 28, 28);
        lblCamera = new QLabel(cameraCard);
        lblCamera->setObjectName(QString::fromUtf8("lblCamera"));

        cameraCardLayout->addWidget(lblCamera);

        lblCameraDesc = new QLabel(cameraCard);
        lblCameraDesc->setObjectName(QString::fromUtf8("lblCameraDesc"));

        cameraCardLayout->addWidget(lblCameraDesc);

        autoCapCheck = new QCheckBox(cameraCard);
        autoCapCheck->setObjectName(QString::fromUtf8("autoCapCheck"));
        autoCapCheck->setMinimumSize(QSize(0, 44));
        autoCapCheck->setCursor(QCursor(Qt::PointingHandCursor));

        cameraCardLayout->addWidget(autoCapCheck);

        mirrorCheck = new QCheckBox(cameraCard);
        mirrorCheck->setObjectName(QString::fromUtf8("mirrorCheck"));
        mirrorCheck->setMinimumSize(QSize(0, 44));
        mirrorCheck->setCursor(QCursor(Qt::PointingHandCursor));

        cameraCardLayout->addWidget(mirrorCheck);

        overlayCheck = new QCheckBox(cameraCard);
        overlayCheck->setObjectName(QString::fromUtf8("overlayCheck"));
        overlayCheck->setMinimumSize(QSize(0, 44));
        overlayCheck->setCursor(QCursor(Qt::PointingHandCursor));

        cameraCardLayout->addWidget(overlayCheck);

        camSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        cameraCardLayout->addItem(camSpacer);


        generalRow->addWidget(cameraCard);

        generalActionCard = new QFrame(pageGeneral);
        generalActionCard->setObjectName(QString::fromUtf8("generalActionCard"));
        generalActionCard->setFrameShape(QFrame::NoFrame);
        genActionLayout = new QVBoxLayout(generalActionCard);
        genActionLayout->setSpacing(18);
        genActionLayout->setObjectName(QString::fromUtf8("genActionLayout"));
        genActionLayout->setContentsMargins(28, 28, 28, 28);
        lblGenActions = new QLabel(generalActionCard);
        lblGenActions->setObjectName(QString::fromUtf8("lblGenActions"));

        genActionLayout->addWidget(lblGenActions);

        lblGenActionsDesc = new QLabel(generalActionCard);
        lblGenActionsDesc->setObjectName(QString::fromUtf8("lblGenActionsDesc"));

        genActionLayout->addWidget(lblGenActionsDesc);

        btnApplyGen = new QPushButton(generalActionCard);
        btnApplyGen->setObjectName(QString::fromUtf8("btnApplyGen"));
        btnApplyGen->setMinimumSize(QSize(0, 60));
        btnApplyGen->setCursor(QCursor(Qt::PointingHandCursor));

        genActionLayout->addWidget(btnApplyGen);

        btnResetGen = new QPushButton(generalActionCard);
        btnResetGen->setObjectName(QString::fromUtf8("btnResetGen"));
        btnResetGen->setMinimumSize(QSize(0, 60));
        btnResetGen->setCursor(QCursor(Qt::PointingHandCursor));

        genActionLayout->addWidget(btnResetGen);

        genActSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        genActionLayout->addItem(genActSpacer);


        generalRow->addWidget(generalActionCard);

        stackedPages->addWidget(pageGeneral);
        pageHelp = new QWidget();
        pageHelp->setObjectName(QString::fromUtf8("pageHelp"));
        helpRow = new QHBoxLayout(pageHelp);
        helpRow->setSpacing(16);
        helpRow->setObjectName(QString::fromUtf8("helpRow"));
        helpRow->setContentsMargins(0, 0, 0, 0);
        faqCard = new QFrame(pageHelp);
        faqCard->setObjectName(QString::fromUtf8("faqCard"));
        faqCard->setFrameShape(QFrame::NoFrame);
        faqCardLayout = new QVBoxLayout(faqCard);
        faqCardLayout->setSpacing(10);
        faqCardLayout->setObjectName(QString::fromUtf8("faqCardLayout"));
        faqCardLayout->setContentsMargins(28, 28, 28, 28);
        lblFaq = new QLabel(faqCard);
        lblFaq->setObjectName(QString::fromUtf8("lblFaq"));

        faqCardLayout->addWidget(lblFaq);

        lblFaqDesc = new QLabel(faqCard);
        lblFaqDesc->setObjectName(QString::fromUtf8("lblFaqDesc"));

        faqCardLayout->addWidget(lblFaqDesc);

        faqScroll = new QScrollArea(faqCard);
        faqScroll->setObjectName(QString::fromUtf8("faqScroll"));
        faqScroll->setFrameShape(QFrame::NoFrame);
        faqScroll->setWidgetResizable(true);
        faqScrollContents = new QWidget();
        faqScrollContents->setObjectName(QString::fromUtf8("faqScrollContents"));
        faqScrollContents->setGeometry(QRect(0, 0, 369, 525));
        faqScrollLayout = new QVBoxLayout(faqScrollContents);
        faqScrollLayout->setSpacing(12);
        faqScrollLayout->setObjectName(QString::fromUtf8("faqScrollLayout"));
        faqItem1 = new QFrame(faqScrollContents);
        faqItem1->setObjectName(QString::fromUtf8("faqItem1"));
        faqItem1->setFrameShape(QFrame::NoFrame);
        faq1Layout = new QVBoxLayout(faqItem1);
        faq1Layout->setSpacing(4);
        faq1Layout->setObjectName(QString::fromUtf8("faq1Layout"));
        faq1Layout->setContentsMargins(12, 10, 12, 10);
        faq1Q = new QLabel(faqItem1);
        faq1Q->setObjectName(QString::fromUtf8("faq1Q"));

        faq1Layout->addWidget(faq1Q);

        faq1A = new QLabel(faqItem1);
        faq1A->setObjectName(QString::fromUtf8("faq1A"));
        faq1A->setWordWrap(true);

        faq1Layout->addWidget(faq1A);


        faqScrollLayout->addWidget(faqItem1);

        faqItem2 = new QFrame(faqScrollContents);
        faqItem2->setObjectName(QString::fromUtf8("faqItem2"));
        faqItem2->setFrameShape(QFrame::NoFrame);
        faq2Layout = new QVBoxLayout(faqItem2);
        faq2Layout->setSpacing(4);
        faq2Layout->setObjectName(QString::fromUtf8("faq2Layout"));
        faq2Layout->setContentsMargins(12, 10, 12, 10);
        faq2Q = new QLabel(faqItem2);
        faq2Q->setObjectName(QString::fromUtf8("faq2Q"));

        faq2Layout->addWidget(faq2Q);

        faq2A = new QLabel(faqItem2);
        faq2A->setObjectName(QString::fromUtf8("faq2A"));
        faq2A->setWordWrap(true);

        faq2Layout->addWidget(faq2A);


        faqScrollLayout->addWidget(faqItem2);

        faqItem3 = new QFrame(faqScrollContents);
        faqItem3->setObjectName(QString::fromUtf8("faqItem3"));
        faqItem3->setFrameShape(QFrame::NoFrame);
        faq3Layout = new QVBoxLayout(faqItem3);
        faq3Layout->setSpacing(4);
        faq3Layout->setObjectName(QString::fromUtf8("faq3Layout"));
        faq3Layout->setContentsMargins(12, 10, 12, 10);
        faq3Q = new QLabel(faqItem3);
        faq3Q->setObjectName(QString::fromUtf8("faq3Q"));

        faq3Layout->addWidget(faq3Q);

        faq3A = new QLabel(faqItem3);
        faq3A->setObjectName(QString::fromUtf8("faq3A"));
        faq3A->setWordWrap(true);

        faq3Layout->addWidget(faq3A);


        faqScrollLayout->addWidget(faqItem3);

        faqItem4 = new QFrame(faqScrollContents);
        faqItem4->setObjectName(QString::fromUtf8("faqItem4"));
        faqItem4->setFrameShape(QFrame::NoFrame);
        faq4Layout = new QVBoxLayout(faqItem4);
        faq4Layout->setSpacing(4);
        faq4Layout->setObjectName(QString::fromUtf8("faq4Layout"));
        faq4Layout->setContentsMargins(12, 10, 12, 10);
        faq4Q = new QLabel(faqItem4);
        faq4Q->setObjectName(QString::fromUtf8("faq4Q"));

        faq4Layout->addWidget(faq4Q);

        faq4A = new QLabel(faqItem4);
        faq4A->setObjectName(QString::fromUtf8("faq4A"));
        faq4A->setWordWrap(true);

        faq4Layout->addWidget(faq4A);


        faqScrollLayout->addWidget(faqItem4);

        faqSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        faqScrollLayout->addItem(faqSpacer);

        faqScroll->setWidget(faqScrollContents);

        faqCardLayout->addWidget(faqScroll);


        helpRow->addWidget(faqCard);

        shortcutsCard = new QFrame(pageHelp);
        shortcutsCard->setObjectName(QString::fromUtf8("shortcutsCard"));
        shortcutsCard->setFrameShape(QFrame::NoFrame);
        shortcutsLayout = new QVBoxLayout(shortcutsCard);
        shortcutsLayout->setSpacing(12);
        shortcutsLayout->setObjectName(QString::fromUtf8("shortcutsLayout"));
        shortcutsLayout->setContentsMargins(28, 28, 28, 28);
        lblShortcuts = new QLabel(shortcutsCard);
        lblShortcuts->setObjectName(QString::fromUtf8("lblShortcuts"));

        shortcutsLayout->addWidget(lblShortcuts);

        lblShortcutsDesc = new QLabel(shortcutsCard);
        lblShortcutsDesc->setObjectName(QString::fromUtf8("lblShortcutsDesc"));

        shortcutsLayout->addWidget(lblShortcutsDesc);

        scRow1 = new QFrame(shortcutsCard);
        scRow1->setObjectName(QString::fromUtf8("scRow1"));
        scRow1->setFrameShape(QFrame::NoFrame);
        sc1Layout = new QHBoxLayout(scRow1);
        sc1Layout->setObjectName(QString::fromUtf8("sc1Layout"));
        sc1Layout->setContentsMargins(12, 8, 12, 8);
        sc1Key = new QLabel(scRow1);
        sc1Key->setObjectName(QString::fromUtf8("sc1Key"));

        sc1Layout->addWidget(sc1Key);

        sc1sp = new QSpacerItem(20, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        sc1Layout->addItem(sc1sp);

        sc1Desc = new QLabel(scRow1);
        sc1Desc->setObjectName(QString::fromUtf8("sc1Desc"));

        sc1Layout->addWidget(sc1Desc);


        shortcutsLayout->addWidget(scRow1);

        scRow2 = new QFrame(shortcutsCard);
        scRow2->setObjectName(QString::fromUtf8("scRow2"));
        scRow2->setFrameShape(QFrame::NoFrame);
        sc2Layout = new QHBoxLayout(scRow2);
        sc2Layout->setObjectName(QString::fromUtf8("sc2Layout"));
        sc2Layout->setContentsMargins(12, 8, 12, 8);
        sc2Key = new QLabel(scRow2);
        sc2Key->setObjectName(QString::fromUtf8("sc2Key"));

        sc2Layout->addWidget(sc2Key);

        sc2sp = new QSpacerItem(20, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        sc2Layout->addItem(sc2sp);

        sc2Desc = new QLabel(scRow2);
        sc2Desc->setObjectName(QString::fromUtf8("sc2Desc"));

        sc2Layout->addWidget(sc2Desc);


        shortcutsLayout->addWidget(scRow2);

        scRow3 = new QFrame(shortcutsCard);
        scRow3->setObjectName(QString::fromUtf8("scRow3"));
        scRow3->setFrameShape(QFrame::NoFrame);
        sc3Layout = new QHBoxLayout(scRow3);
        sc3Layout->setObjectName(QString::fromUtf8("sc3Layout"));
        sc3Layout->setContentsMargins(12, 8, 12, 8);
        sc3Key = new QLabel(scRow3);
        sc3Key->setObjectName(QString::fromUtf8("sc3Key"));

        sc3Layout->addWidget(sc3Key);

        sc3sp = new QSpacerItem(20, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        sc3Layout->addItem(sc3sp);

        sc3Desc = new QLabel(scRow3);
        sc3Desc->setObjectName(QString::fromUtf8("sc3Desc"));

        sc3Layout->addWidget(sc3Desc);


        shortcutsLayout->addWidget(scRow3);

        scRow4 = new QFrame(shortcutsCard);
        scRow4->setObjectName(QString::fromUtf8("scRow4"));
        scRow4->setFrameShape(QFrame::NoFrame);
        sc4Layout = new QHBoxLayout(scRow4);
        sc4Layout->setObjectName(QString::fromUtf8("sc4Layout"));
        sc4Layout->setContentsMargins(12, 8, 12, 8);
        sc4Key = new QLabel(scRow4);
        sc4Key->setObjectName(QString::fromUtf8("sc4Key"));

        sc4Layout->addWidget(sc4Key);

        sc4sp = new QSpacerItem(20, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        sc4Layout->addItem(sc4sp);

        sc4Desc = new QLabel(scRow4);
        sc4Desc->setObjectName(QString::fromUtf8("sc4Desc"));

        sc4Layout->addWidget(sc4Desc);


        shortcutsLayout->addWidget(scRow4);

        scRow5 = new QFrame(shortcutsCard);
        scRow5->setObjectName(QString::fromUtf8("scRow5"));
        scRow5->setFrameShape(QFrame::NoFrame);
        sc5Layout = new QHBoxLayout(scRow5);
        sc5Layout->setObjectName(QString::fromUtf8("sc5Layout"));
        sc5Layout->setContentsMargins(12, 8, 12, 8);
        sc5Key = new QLabel(scRow5);
        sc5Key->setObjectName(QString::fromUtf8("sc5Key"));

        sc5Layout->addWidget(sc5Key);

        sc5sp = new QSpacerItem(20, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        sc5Layout->addItem(sc5sp);

        sc5Desc = new QLabel(scRow5);
        sc5Desc->setObjectName(QString::fromUtf8("sc5Desc"));

        sc5Layout->addWidget(sc5Desc);


        shortcutsLayout->addWidget(scRow5);

        scSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        shortcutsLayout->addItem(scSpacer);


        helpRow->addWidget(shortcutsCard);

        aboutCard = new QFrame(pageHelp);
        aboutCard->setObjectName(QString::fromUtf8("aboutCard"));
        aboutCard->setFrameShape(QFrame::NoFrame);
        aboutLayout = new QVBoxLayout(aboutCard);
        aboutLayout->setSpacing(14);
        aboutLayout->setObjectName(QString::fromUtf8("aboutLayout"));
        aboutLayout->setContentsMargins(28, 28, 28, 28);
        lblAbout = new QLabel(aboutCard);
        lblAbout->setObjectName(QString::fromUtf8("lblAbout"));

        aboutLayout->addWidget(lblAbout);

        lblAboutDesc = new QLabel(aboutCard);
        lblAboutDesc->setObjectName(QString::fromUtf8("lblAboutDesc"));

        aboutLayout->addWidget(lblAboutDesc);

        lblAppName = new QLabel(aboutCard);
        lblAppName->setObjectName(QString::fromUtf8("lblAppName"));
        lblAppName->setAlignment(Qt::AlignCenter);

        aboutLayout->addWidget(lblAppName);

        lblVersion = new QLabel(aboutCard);
        lblVersion->setObjectName(QString::fromUtf8("lblVersion"));
        lblVersion->setAlignment(Qt::AlignCenter);

        aboutLayout->addWidget(lblVersion);

        lblCompany = new QLabel(aboutCard);
        lblCompany->setObjectName(QString::fromUtf8("lblCompany"));
        lblCompany->setAlignment(Qt::AlignCenter);

        aboutLayout->addWidget(lblCompany);

        lblCopyright = new QLabel(aboutCard);
        lblCopyright->setObjectName(QString::fromUtf8("lblCopyright"));
        lblCopyright->setAlignment(Qt::AlignCenter);

        aboutLayout->addWidget(lblCopyright);

        lblSupportTitle = new QLabel(aboutCard);
        lblSupportTitle->setObjectName(QString::fromUtf8("lblSupportTitle"));

        aboutLayout->addWidget(lblSupportTitle);

        lblSupportEmail = new QLabel(aboutCard);
        lblSupportEmail->setObjectName(QString::fromUtf8("lblSupportEmail"));
        lblSupportEmail->setAlignment(Qt::AlignCenter);

        aboutLayout->addWidget(lblSupportEmail);

        aboutSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        aboutLayout->addItem(aboutSpacer);


        helpRow->addWidget(aboutCard);

        stackedPages->addWidget(pageHelp);

        verticalLayout->addWidget(stackedPages);

        Footer = new QFrame(Setting);
        Footer->setObjectName(QString::fromUtf8("Footer"));
        sizePolicy.setHeightForWidth(Footer->sizePolicy().hasHeightForWidth());
        Footer->setSizePolicy(sizePolicy);
        Footer->setMinimumSize(QSize(0, 60));
        Footer->setMaximumSize(QSize(16777215, 70));
        Footer->setFrameShape(QFrame::NoFrame);
        footerLayout = new QHBoxLayout(Footer);
        footerLayout->setObjectName(QString::fromUtf8("footerLayout"));
        footerLeft_4 = new QLabel(Footer);
        footerLeft_4->setObjectName(QString::fromUtf8("footerLeft_4"));

        footerLayout->addWidget(footerLeft_4);

        footerSpacer1 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        footerLayout->addItem(footerSpacer1);

        lblDateTime_4 = new QLabel(Footer);
        lblDateTime_4->setObjectName(QString::fromUtf8("lblDateTime_4"));

        footerLayout->addWidget(lblDateTime_4);

        footerSpacer2 = new QSpacerItem(258, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        footerLayout->addItem(footerSpacer2);

        footerRight_4 = new QLabel(Footer);
        footerRight_4->setObjectName(QString::fromUtf8("footerRight_4"));

        footerLayout->addWidget(footerRight_4);


        verticalLayout->addWidget(Footer);


        retranslateUi(Setting);

        QMetaObject::connectSlotsByName(Setting);
    } // setupUi

    void retranslateUi(QWidget *Setting)
    {
        Setting->setWindowTitle(QApplication::translate("Setting", "Settings", nullptr));
#ifndef QT_NO_TOOLTIP
        btnClose->setToolTip(QApplication::translate("Setting", "Close", nullptr));
#endif // QT_NO_TOOLTIP
        btnClose->setText(QString());
#ifndef QT_NO_TOOLTIP
        btnBack->setToolTip(QApplication::translate("Setting", "Back", nullptr));
#endif // QT_NO_TOOLTIP
        btnBack->setText(QString());
        label_6->setText(QString());
#ifndef QT_NO_TOOLTIP
        backButton->setToolTip(QApplication::translate("Setting", "Home", nullptr));
#endif // QT_NO_TOOLTIP
        backButton->setText(QString());
        tabAppearance->setText(QApplication::translate("Setting", "\360\237\216\250  Appearance", nullptr));
        tabGeneral->setText(QApplication::translate("Setting", "\342\232\231\357\270\217  General", nullptr));
        tabHelp->setText(QApplication::translate("Setting", "\342\235\223  Help & About", nullptr));
        lblTheme->setText(QApplication::translate("Setting", "\360\237\216\250 Appearance Theme", nullptr));
        lblThemeDesc->setText(QApplication::translate("Setting", "Choose between light and dark theme", nullptr));
        btnLightTheme->setText(QApplication::translate("Setting", "\342\230\200\357\270\217 Light Theme", nullptr));
        btnDarkTheme->setText(QApplication::translate("Setting", "\360\237\214\231 Dark Theme", nullptr));
        lblLanguage->setText(QApplication::translate("Setting", "\360\237\214\215 Language", nullptr));
        lblLanguageDesc->setText(QApplication::translate("Setting", "Select your preferred language", nullptr));
        lblPreview->setText(QApplication::translate("Setting", "\360\237\221\201\357\270\217 Settings Preview", nullptr));
        previewText->setPlaceholderText(QApplication::translate("Setting", "Your settings preview will appear here...", nullptr));
        lblActions->setText(QApplication::translate("Setting", "\342\232\241 Quick Actions", nullptr));
        lblActionsDesc->setText(QApplication::translate("Setting", "Apply or reset your settings", nullptr));
        btnApply->setText(QApplication::translate("Setting", "\342\234\205  Apply Settings", nullptr));
        btnReset->setText(QApplication::translate("Setting", "\360\237\224\204  Reset to Default", nullptr));
        lblOptions->setText(QApplication::translate("Setting", "\360\237\224\247 General Options", nullptr));
        lblOptionsDesc->setText(QApplication::translate("Setting", "Configure app-wide behaviour", nullptr));
        notificationsCheck->setText(QApplication::translate("Setting", "\360\237\224\224 Enable Notifications", nullptr));
        soundCheck->setText(QApplication::translate("Setting", "\360\237\224\212 Enable Sound Effects", nullptr));
        autoSaveCheck->setText(QApplication::translate("Setting", "\360\237\222\276 Auto-save Results", nullptr));
        analyticsCheck->setText(QApplication::translate("Setting", "\360\237\223\212 Send Usage Analytics", nullptr));
        lblCamera->setText(QApplication::translate("Setting", "\360\237\223\267 Camera & Capture", nullptr));
        lblCameraDesc->setText(QApplication::translate("Setting", "Adjust camera and capture preferences", nullptr));
        autoCapCheck->setText(QApplication::translate("Setting", "\360\237\216\245 Enable Auto-Capture", nullptr));
        mirrorCheck->setText(QApplication::translate("Setting", "\360\237\224\201 Mirror Camera Feed", nullptr));
        overlayCheck->setText(QApplication::translate("Setting", "\360\237\224\262 Show Detection Overlay", nullptr));
        lblGenActions->setText(QApplication::translate("Setting", "\342\232\241 Quick Actions", nullptr));
        lblGenActionsDesc->setText(QApplication::translate("Setting", "Apply or reset your settings", nullptr));
        btnApplyGen->setText(QApplication::translate("Setting", "\342\234\205  Apply Settings", nullptr));
        btnResetGen->setText(QApplication::translate("Setting", "\360\237\224\204  Reset to Default", nullptr));
        lblFaq->setText(QApplication::translate("Setting", "\342\235\223 Frequently Asked Questions", nullptr));
        lblFaqDesc->setText(QApplication::translate("Setting", "Common questions and answers", nullptr));
        faq1Q->setText(QApplication::translate("Setting", "Q: How does the food inspection work?", nullptr));
        faq1A->setText(QApplication::translate("Setting", "A: The AI camera analyses food items in real-time using deep learning models trained on thousands of food samples to detect quality and safety issues.", nullptr));
        faq2Q->setText(QApplication::translate("Setting", "Q: How do I switch themes?", nullptr));
        faq2A->setText(QApplication::translate("Setting", "A: Go to the Appearance tab, select Light or Dark theme, then press Apply Settings. The change applies instantly to all windows.", nullptr));
        faq3Q->setText(QApplication::translate("Setting", "Q: My camera feed is not showing. What do I do?", nullptr));
        faq3A->setText(QApplication::translate("Setting", "A: Ensure the camera is connected and not in use by another application. Check the General tab to verify Auto-Capture is enabled. Restart the app if needed.", nullptr));
        faq4Q->setText(QApplication::translate("Setting", "Q: How do I export inspection results?", nullptr));
        faq4A->setText(QApplication::translate("Setting", "A: From the main inspection screen, use the Export button to save results as CSV or PDF. Enable Auto-save in General settings for automatic export.", nullptr));
        lblShortcuts->setText(QApplication::translate("Setting", "\342\214\250\357\270\217 Keyboard Shortcuts", nullptr));
        lblShortcutsDesc->setText(QApplication::translate("Setting", "Quick reference for keyboard shortcuts", nullptr));
        sc1Key->setText(QApplication::translate("Setting", "Ctrl + S", nullptr));
        sc1Desc->setText(QApplication::translate("Setting", "Save / Apply Settings", nullptr));
        sc2Key->setText(QApplication::translate("Setting", "Ctrl + R", nullptr));
        sc2Desc->setText(QApplication::translate("Setting", "Reset to Defaults", nullptr));
        sc3Key->setText(QApplication::translate("Setting", "Alt + Left", nullptr));
        sc3Desc->setText(QApplication::translate("Setting", "Go Back / Home", nullptr));
        sc4Key->setText(QApplication::translate("Setting", "F1", nullptr));
        sc4Desc->setText(QApplication::translate("Setting", "Open Help", nullptr));
        sc5Key->setText(QApplication::translate("Setting", "Ctrl + Q", nullptr));
        sc5Desc->setText(QApplication::translate("Setting", "Quit Application", nullptr));
        lblAbout->setText(QApplication::translate("Setting", "\342\204\271\357\270\217 About", nullptr));
        lblAboutDesc->setText(QApplication::translate("Setting", "Application information and version", nullptr));
        lblAppName->setText(QApplication::translate("Setting", "\360\237\244\226 Food Inspection AI", nullptr));
        lblVersion->setText(QApplication::translate("Setting", "Version 2.0.0", nullptr));
        lblCompany->setText(QApplication::translate("Setting", "Ishitva Robotic Systems (IRS)", nullptr));
        lblCopyright->setText(QApplication::translate("Setting", "\302\251 2026 All rights reserved.", nullptr));
        lblSupportTitle->setText(QApplication::translate("Setting", "\360\237\223\247 Support", nullptr));
        lblSupportEmail->setText(QApplication::translate("Setting", "support@ishitvarobotics.com", nullptr));
        footerLeft_4->setText(QApplication::translate("Setting", "\302\251 2026 Food Inspection AI System", nullptr));
        lblDateTime_4->setText(QString());
        footerRight_4->setText(QApplication::translate("Setting", "\360\237\244\226 Powered by IRS - Ishitva Robotic Systems", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Setting: public Ui_Setting {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SETTING_H
