#ifndef SETTING_H
#define SETTING_H

#include <QWidget>
#include <QSettings>
#include <QButtonGroup>
#include <QTimer>
#include <QMap>
#include <QObject>
#include <QApplication>

class ApplicationManager;

namespace Ui {
class Setting;
}

// ─────────────────────────────────────────────────────────────────
//  ThemeManager  ─  singleton that owns the global stylesheet
// ─────────────────────────────────────────────────────────────────
class ThemeManager : public QObject
{
    Q_OBJECT
public:
    static ThemeManager *instance()
    {
        static ThemeManager inst;
        return &inst;
    }

    QString currentTheme() const { return m_theme; }

    void loadSavedTheme()
    {
        QSettings s("IRS", "FoodInspectionAI");
        applyTheme(s.value("Appearance/Theme", "Light").toString());
    }

    void applyTheme(const QString &theme)
    {
        m_theme = theme;
        qApp->setStyleSheet(buildGlobalStyleSheet(theme));
        emit themeChanged(theme);
    }

signals:
    void themeChanged(const QString &theme);

private:
    ThemeManager() {}
    QString m_theme = "Light";

    static QString buildGlobalStyleSheet(const QString &theme)
    {
        const QString accent   = "#ff6b35";
        const QString accent2  = "#ffa348";
        const QString header   = "qlineargradient(x1:0,y1:0,x2:1,y2:0,"
                                 "stop:0 #ff6b35,stop:0.5 #ffa348,stop:1 #ffb85f)";

        if (theme == "Dark") {
            return QString(R"(
/* ══ DARK GLOBAL ══ */
QWidget {
    background-color: #1a1a2e;
    color: #e0e0e0;
    font-family: 'Segoe UI', Arial, sans-serif;
}
QMainWindow, QDialog { background-color: #1a1a2e; }

QFrame[objectName^="frameHeader"] {
    background: %1;
    border-radius: 16px;
}
QFrame[objectName^="frameHeader"] QPushButton {
    background-color: rgba(255,255,255,0.25);
    border: 2px solid rgba(255,255,255,0.4);
    border-radius: 32px;
}
QFrame[objectName^="frameHeader"] QPushButton:hover {
    background-color: rgba(255,255,255,0.4);
}

/* ── Tab bar buttons ── */
QPushButton#tabAppearance, QPushButton#tabGeneral, QPushButton#tabHelp {
    background-color: rgba(40,40,65,0.85);
    color: #aaa;
    border: 2px solid rgba(255,255,255,0.08);
    border-radius: 10px;
    padding: 8px 20px;
    font-size: 14px;
    font-weight: 600;
}
QPushButton#tabAppearance:hover, QPushButton#tabGeneral:hover, QPushButton#tabHelp:hover {
    border: 2px solid %2;
    color: #e0e0e0;
}
QPushButton#tabAppearance:checked, QPushButton#tabGeneral:checked, QPushButton#tabHelp:checked {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 %2,stop:1 %3);
    color: white;
    border: 2px solid %2;
}

/* ── Footer ── */
QFrame#Footer {
    background-color: rgba(20,20,38,0.9);
    border-radius: 14px;
    border: 1px solid rgba(255,255,255,0.1);
}
QLabel#footerLeft_4, QLabel#footerRight_4 { color:#9e9e9e; font-size:13px; padding:10px; }
QLabel#lblDateTime_4 {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
        stop:0 #ff512f,stop:0.3 #f09819,stop:0.6 #ff8a00,stop:1 #ffb347);
    color: rgb(10,17,18); font-size:20px; font-weight:bold;
}

/* ── Cards ── */
QFrame#themeCard, QFrame#languageCard, QFrame#actionCard,
QFrame#optionsCard, QFrame#cameraCard, QFrame#generalActionCard,
QFrame#faqCard, QFrame#shortcutsCard, QFrame#aboutCard {
    background-color: rgba(30,30,50,0.95);
    border-radius: 16px;
    border: 1px solid rgba(255,255,255,0.10);
}
QFrame#previewInnerFrame {
    background-color: rgba(20,20,40,0.7);
    border-radius: 12px;
    border: 1px solid rgba(255,255,255,0.08);
}

/* FAQ sub-items */
QFrame#faqItem1, QFrame#faqItem2, QFrame#faqItem3, QFrame#faqItem4 {
    background-color: rgba(40,40,65,0.8);
    border-radius: 10px;
    border: 1px solid rgba(255,255,255,0.08);
}
QFrame#scRow1, QFrame#scRow2, QFrame#scRow3, QFrame#scRow4, QFrame#scRow5 {
    background-color: rgba(40,40,65,0.8);
    border-radius: 8px;
    border-left: 3px solid %2;
}

/* ── Card headings ── */
QLabel#lblTheme, QLabel#lblLanguage, QLabel#lblActions,
QLabel#lblOptions, QLabel#lblCamera, QLabel#lblGenActions,
QLabel#lblFaq, QLabel#lblShortcuts, QLabel#lblAbout {
    color: #e0e0e0; font-size: 18px; font-weight: 700;
}
QLabel#lblThemeDesc, QLabel#lblLanguageDesc, QLabel#lblActionsDesc,
QLabel#lblOptionsDesc, QLabel#lblCameraDesc, QLabel#lblGenActionsDesc,
QLabel#lblFaqDesc, QLabel#lblShortcutsDesc, QLabel#lblAboutDesc {
    color: #9e9e9e; font-size: 13px;
}

/* ── FAQ labels ── */
QLabel#faq1Q, QLabel#faq2Q, QLabel#faq3Q, QLabel#faq4Q {
    color: %2; font-size: 13px; font-weight: 700;
}
QLabel#faq1A, QLabel#faq2A, QLabel#faq3A, QLabel#faq4A {
    color: #c0c0c0; font-size: 13px;
}

/* ── Shortcut key badges ── */
QLabel#sc1Key, QLabel#sc2Key, QLabel#sc3Key, QLabel#sc4Key, QLabel#sc5Key {
    background-color: rgba(60,60,90,0.9);
    color: %2; font-size: 13px; font-weight: 700;
    border: 1px solid %2; border-radius: 6px;
    padding: 4px 10px;
}
QLabel#sc1Desc, QLabel#sc2Desc, QLabel#sc3Desc, QLabel#sc4Desc, QLabel#sc5Desc {
    color: #c0c0c0; font-size: 13px;
}

/* ── About labels ── */
QLabel#lblAppName { color: %2; font-size: 20px; font-weight: 800; }
QLabel#lblVersion { color: #e0e0e0; font-size: 14px; font-weight: 600; }
QLabel#lblCompany { color: #aaa; font-size: 13px; }
QLabel#lblCopyright { color: #777; font-size: 12px; }
QLabel#lblSupportTitle { color: #e0e0e0; font-size: 14px; font-weight: 700; }
QLabel#lblSupportEmail { color: %2; font-size: 13px; }

/* ── Theme toggle buttons ── */
QPushButton#btnLightTheme, QPushButton#btnDarkTheme {
    background-color: rgba(40,40,65,0.95); color: #e0e0e0;
    border: 2px solid #555; border-radius: 14px;
    font-size: 16px; font-weight: 700;
}
QPushButton#btnLightTheme:hover, QPushButton#btnDarkTheme:hover { border: 2px solid %2; }
QPushButton#btnLightTheme:checked {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #ffc107,stop:1 #ffeb3b);
    color: #1a1a2e; border: 2px solid #ffc107;
}
QPushButton#btnDarkTheme:checked {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #2c2c54,stop:1 #474787);
    color: white; border: 2px solid #474787;
}

/* ── ComboBox ── */
QComboBox#languageCombo {
    background-color: #2a2a3e; color: #e0e0e0;
    border: 2px solid #444; border-radius: 10px;
    padding: 10px 15px; font-size: 14px;
}
QComboBox#languageCombo:hover { border: 2px solid %2; }
QComboBox#languageCombo QAbstractItemView {
    background-color: #2a2a3e; color: #e0e0e0;
    border: 2px solid #555;
    selection-background-color: %2; selection-color: white;
}
QComboBox#languageCombo::down-arrow {
    border-left: 6px solid transparent; border-right: 6px solid transparent;
    border-top: 7px solid #e0e0e0; margin-right: 10px;
}
QComboBox#languageCombo::drop-down { border: none; width: 34px; }

/* ── Checkboxes ── */
QCheckBox { color: #e0e0e0; font-size: 14px; font-weight: 600; spacing: 12px; }
QCheckBox::indicator {
    width: 24px; height: 24px;
    background-color: #2a2a3e; border: 2px solid #555; border-radius: 7px;
}
QCheckBox::indicator:hover { border: 2px solid %2; }
QCheckBox::indicator:checked {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 %2,stop:1 %3);
    border: 2px solid %2;
}

/* ── Preview text ── */
QTextEdit#previewText {
    background-color: rgba(20,20,38,0.9); color: #e0e0e0;
    border: 1px solid #444; border-radius: 8px;
    padding: 12px; font-family: 'Courier New', monospace; font-size: 13px;
}

/* ── Action buttons ── */
QPushButton#btnApply, QPushButton#btnApplyGen {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #56ab2f,stop:1 #a8e063);
    color: white; border: none; border-radius: 12px;
    font-size: 15px; font-weight: 700;
}
QPushButton#btnApply:hover, QPushButton#btnApplyGen:hover {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #a8e063,stop:1 #56ab2f);
}
QPushButton#btnReset, QPushButton#btnResetGen {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #eb3349,stop:1 #f45c43);
    color: white; border: none; border-radius: 12px;
    font-size: 15px; font-weight: 700;
}
QPushButton#btnReset:hover, QPushButton#btnResetGen:hover {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #f45c43,stop:1 #eb3349);
}

/* ── Scroll area ── */
QScrollArea { border: none; background: transparent; }
QScrollArea > QWidget > QWidget { background: transparent; }

/* ── Scrollbar ── */
QScrollBar:vertical { background-color: #2a2a3e; width: 10px; border: none; border-radius: 5px; }
QScrollBar::handle:vertical {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 %2,stop:1 %3);
    border-radius: 5px; min-height: 30px;
}
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }
QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: none; }
)").arg(header).arg(accent).arg(accent2);

        } else {
            // ── LIGHT ──
            return QString(R"(
/* ══ LIGHT GLOBAL ══ */
QWidget {
    background-color: #f5f7fa;
    color: #2c3e50;
    font-family: 'Segoe UI', Arial, sans-serif;
}
QMainWindow, QDialog {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:1,
        stop:0 #f5f7fa,stop:0.5 #c3cfe2,stop:1 #e0e7ef);
}

QFrame[objectName^="frameHeader"] {
    background: %1;
    border-radius: 16px;
}
QFrame[objectName^="frameHeader"] QPushButton {
    background-color: rgba(255,255,255,0.25);
    border: 2px solid rgba(255,255,255,0.4);
    border-radius: 32px;
}
QFrame[objectName^="frameHeader"] QPushButton:hover {
    background-color: rgba(255,255,255,0.4);
}

/* ── Tab bar buttons ── */
QPushButton#tabAppearance, QPushButton#tabGeneral, QPushButton#tabHelp {
    background-color: rgba(255,255,255,0.85);
    color: #7f8c8d;
    border: 2px solid #dce0e6;
    border-radius: 10px;
    padding: 8px 20px;
    font-size: 14px;
    font-weight: 600;
}
QPushButton#tabAppearance:hover, QPushButton#tabGeneral:hover, QPushButton#tabHelp:hover {
    border: 2px solid %2;
    color: #2c3e50;
}
QPushButton#tabAppearance:checked, QPushButton#tabGeneral:checked, QPushButton#tabHelp:checked {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 %2,stop:1 %3);
    color: white;
    border: 2px solid %2;
}

/* ── Footer ── */
QFrame#Footer {
    background-color: rgba(255,255,255,0.9);
    border-radius: 14px;
    border: 1px solid rgba(0,0,0,0.08);
}
QLabel#footerLeft_4, QLabel#footerRight_4 { color:#7f8c8d; font-size:13px; padding:10px; }
QLabel#lblDateTime_4 {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
        stop:0 #ff512f,stop:0.3 #f09819,stop:0.6 #ff8a00,stop:1 #ffb347);
    color: rgb(10,17,18); font-size:20px; font-weight:bold;
}

/* ── Cards ── */
QFrame#themeCard, QFrame#languageCard, QFrame#actionCard,
QFrame#optionsCard, QFrame#cameraCard, QFrame#generalActionCard,
QFrame#faqCard, QFrame#shortcutsCard, QFrame#aboutCard {
    background-color: rgba(255,255,255,0.97);
    border-radius: 16px;
    border: 1px solid rgba(0,0,0,0.07);
}
QFrame#previewInnerFrame {
    background-color: rgba(240,244,248,0.8);
    border-radius: 12px;
    border: 1px solid rgba(0,0,0,0.06);
}

/* FAQ sub-items */
QFrame#faqItem1, QFrame#faqItem2, QFrame#faqItem3, QFrame#faqItem4 {
    background-color: #f8fafc;
    border-radius: 10px;
    border: 1px solid #e8edf2;
}
QFrame#scRow1, QFrame#scRow2, QFrame#scRow3, QFrame#scRow4, QFrame#scRow5 {
    background-color: #f8fafc;
    border-radius: 8px;
    border-left: 3px solid %2;
}

/* ── Card headings ── */
QLabel#lblTheme, QLabel#lblLanguage, QLabel#lblActions,
QLabel#lblOptions, QLabel#lblCamera, QLabel#lblGenActions,
QLabel#lblFaq, QLabel#lblShortcuts, QLabel#lblAbout {
    color: #2c3e50; font-size: 18px; font-weight: 700;
}
QLabel#lblThemeDesc, QLabel#lblLanguageDesc, QLabel#lblActionsDesc,
QLabel#lblOptionsDesc, QLabel#lblCameraDesc, QLabel#lblGenActionsDesc,
QLabel#lblFaqDesc, QLabel#lblShortcutsDesc, QLabel#lblAboutDesc {
    color: #7f8c8d; font-size: 13px;
}

/* ── FAQ labels ── */
QLabel#faq1Q, QLabel#faq2Q, QLabel#faq3Q, QLabel#faq4Q {
    color: %2; font-size: 13px; font-weight: 700;
}
QLabel#faq1A, QLabel#faq2A, QLabel#faq3A, QLabel#faq4A {
    color: #5d6d7e; font-size: 13px;
}

/* ── Shortcut key badges ── */
QLabel#sc1Key, QLabel#sc2Key, QLabel#sc3Key, QLabel#sc4Key, QLabel#sc5Key {
    background-color: #fff3ed;
    color: %2; font-size: 13px; font-weight: 700;
    border: 1px solid %2; border-radius: 6px;
    padding: 4px 10px;
}
QLabel#sc1Desc, QLabel#sc2Desc, QLabel#sc3Desc, QLabel#sc4Desc, QLabel#sc5Desc {
    color: #5d6d7e; font-size: 13px;
}

/* ── About labels ── */
QLabel#lblAppName { color: %2; font-size: 20px; font-weight: 800; }
QLabel#lblVersion { color: #2c3e50; font-size: 14px; font-weight: 600; }
QLabel#lblCompany { color: #7f8c8d; font-size: 13px; }
QLabel#lblCopyright { color: #aab; font-size: 12px; }
QLabel#lblSupportTitle { color: #2c3e50; font-size: 14px; font-weight: 700; }
QLabel#lblSupportEmail { color: %2; font-size: 13px; }

/* ── Theme toggle buttons ── */
QPushButton#btnLightTheme, QPushButton#btnDarkTheme {
    background-color: rgba(255,255,255,0.97); color: #2c3e50;
    border: 2px solid #dce0e6; border-radius: 14px;
    font-size: 16px; font-weight: 700;
}
QPushButton#btnLightTheme:hover, QPushButton#btnDarkTheme:hover { border: 2px solid %2; }
QPushButton#btnLightTheme:checked {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #ffc107,stop:1 #ffeb3b);
    color: #2c3e50; border: 2px solid #ffc107;
}
QPushButton#btnDarkTheme:checked {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #2c2c54,stop:1 #474787);
    color: white; border: 2px solid #474787;
}

/* ── ComboBox ── */
QComboBox#languageCombo {
    background-color: white; color: #2c3e50;
    border: 2px solid #dce0e6; border-radius: 10px;
    padding: 10px 15px; font-size: 14px; font-weight: 500;
}
QComboBox#languageCombo:hover { border: 2px solid %2; }
QComboBox#languageCombo QAbstractItemView {
    background-color: white; color: #2c3e50;
    border: 2px solid #e0e0e0; border-radius: 10px;
    selection-background-color: %2; selection-color: white;
}
QComboBox#languageCombo::down-arrow {
    border-left: 6px solid transparent; border-right: 6px solid transparent;
    border-top: 7px solid #2c3e50; margin-right: 10px;
}
QComboBox#languageCombo::drop-down { border: none; width: 34px; }

/* ── Checkboxes ── */
QCheckBox { color: #2c3e50; font-size: 14px; font-weight: 600; spacing: 12px; }
QCheckBox::indicator {
    width: 24px; height: 24px;
    border: 2px solid #dce0e6; border-radius: 7px; background-color: white;
}
QCheckBox::indicator:hover { border: 2px solid %2; }
QCheckBox::indicator:checked {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 %2,stop:1 %3);
    border: 2px solid %2;
}

/* ── Preview text ── */
QTextEdit#previewText {
    background-color: rgba(245,247,250,0.8); color: #2c3e50;
    border: 1px solid #dce0e6; border-radius: 8px;
    padding: 12px; font-family: 'Courier New', monospace; font-size: 13px;
}

/* ── Action buttons ── */
QPushButton#btnApply, QPushButton#btnApplyGen {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #56ab2f,stop:1 #a8e063);
    color: white; border: none; border-radius: 12px;
    font-size: 15px; font-weight: 700;
}
QPushButton#btnApply:hover, QPushButton#btnApplyGen:hover {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #a8e063,stop:1 #56ab2f);
}
QPushButton#btnReset, QPushButton#btnResetGen {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #eb3349,stop:1 #f45c43);
    color: white; border: none; border-radius: 12px;
    font-size: 15px; font-weight: 700;
}
QPushButton#btnReset:hover, QPushButton#btnResetGen:hover {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #f45c43,stop:1 #eb3349);
}

/* ── Scroll area ── */
QScrollArea { border: none; background: transparent; }
QScrollArea > QWidget > QWidget { background: transparent; }

/* ── Scrollbar ── */
QScrollBar:vertical { background-color: #ecf0f1; width: 10px; border: none; border-radius: 5px; }
QScrollBar::handle:vertical {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 %2,stop:1 %3);
    border-radius: 5px; min-height: 30px;
}
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }
QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: none; }
)").arg(header).arg(accent).arg(accent2);
        }
    }
};

// ─────────────────────────────────────────────
class Setting : public QWidget
{
    Q_OBJECT

public:
    explicit Setting(ApplicationManager *appManager, QWidget *parent = nullptr);
    ~Setting();

    QString getCurrentTheme()    const;
    QString getCurrentLanguage() const;

signals:
    void goBackHome();
    void back();
    void themeChanged(const QString &theme);
    void languageChanged(const QString &language);
    void settingsApplied(const QString &theme,
                         const QString &language,
                         bool notifications,
                         bool sound);

private slots:
    void on_backButton_clicked();
    void on_btnClose_clicked();
    void on_btnBack_clicked();

    void onLightThemeClicked();
    void onDarkThemeClicked();
    void onLanguageChanged(int index);
    void onApplyClicked();
    void onResetClicked();
    void updateDateTime();

    // Tab navigation
    void showTabAppearance();
    void showTabGeneral();
    void showTabHelp();

private:
    Ui::Setting  *ui;
    QSettings    *appSettings;
    QButtonGroup *themeButtonGroup;
    QButtonGroup *tabButtonGroup;
    QTimer       *dateTimeTimer;

    QString currentTheme;
    QString currentLanguage;

    QMap<QString, QMap<QString, QString>> translations;

    void setupTranslations();
    void setupUI();
    void loadSettings();
    void saveSettings();
    void applyLanguageToUI(const QString &language);
    void updatePreview();
    void setTabActive(int index);
};

#endif // SETTING_H