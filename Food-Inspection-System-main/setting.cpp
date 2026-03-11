#include "setting.h"
#include "ui_setting.h"
#include <QFile>
#include <QMessageBox>
#include <QDebug>
#include <QTimer>
#include <QDateTime>
#include <QKeySequence>
#include <QShortcut>

// ─────────────────────────────────────────────
//  Constructor / Destructor
// ─────────────────────────────────────────────
Setting::Setting(ApplicationManager *appManager, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Setting)
    , currentTheme("Light")
    , currentLanguage("English")
{
    Q_UNUSED(appManager)
    ui->setupUi(this);

    appSettings = new QSettings("IRS", "FoodInspectionAI", this);

    setupTranslations();
    setupUI();
    loadSettings();

    // ── Navigation ──────────────────────────────
    connect(ui->btnClose,   &QPushButton::clicked, this, &Setting::on_btnClose_clicked);
    connect(ui->btnBack,    &QPushButton::clicked, this, &Setting::on_btnBack_clicked);
    connect(ui->backButton, &QPushButton::clicked, this, &Setting::on_backButton_clicked);

    // ── Tab bar ──────────────────────────────────
    connect(ui->tabAppearance, &QPushButton::clicked, this, &Setting::showTabAppearance);
    connect(ui->tabGeneral,    &QPushButton::clicked, this, &Setting::showTabGeneral);
    connect(ui->tabHelp,       &QPushButton::clicked, this, &Setting::showTabHelp);

    // ── Appearance page ──────────────────────────
    connect(ui->btnLightTheme, &QPushButton::clicked, this, &Setting::onLightThemeClicked);
    connect(ui->btnDarkTheme,  &QPushButton::clicked, this, &Setting::onDarkThemeClicked);
    connect(ui->languageCombo,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &Setting::onLanguageChanged);
    connect(ui->btnApply, &QPushButton::clicked, this, &Setting::onApplyClicked);
    connect(ui->btnReset, &QPushButton::clicked, this, &Setting::onResetClicked);

    // ── General page (mirror buttons) ───────────
    connect(ui->btnApplyGen, &QPushButton::clicked, this, &Setting::onApplyClicked);
    connect(ui->btnResetGen, &QPushButton::clicked, this, &Setting::onResetClicked);

    // ── Keyboard shortcuts ────────────────────────
    auto *scApply = new QShortcut(QKeySequence("Ctrl+S"), this);
    connect(scApply, &QShortcut::activated, this, &Setting::onApplyClicked);
    auto *scReset = new QShortcut(QKeySequence("Ctrl+R"), this);
    connect(scReset, &QShortcut::activated, this, &Setting::onResetClicked);
    auto *scHelp  = new QShortcut(QKeySequence("F1"), this);
    connect(scHelp,  &QShortcut::activated, this, &Setting::showTabHelp);

    // ── Date-time ticker ─────────────────────────
    dateTimeTimer = new QTimer(this);
    connect(dateTimeTimer, &QTimer::timeout, this, &Setting::updateDateTime);
    dateTimeTimer->start(1000);
    updateDateTime();
}

Setting::~Setting()
{
    delete ui;
}

// ─────────────────────────────────────────────
//  Nav slots
// ─────────────────────────────────────────────
void Setting::on_backButton_clicked() { emit goBackHome(); }
void Setting::on_btnClose_clicked()   { emit close();      }
void Setting::on_btnBack_clicked()    { emit back();        }

// ─────────────────────────────────────────────
//  Tab navigation
// ─────────────────────────────────────────────
void Setting::showTabAppearance()
{
    ui->stackedPages->setCurrentIndex(0);
    setTabActive(0);
}

void Setting::showTabGeneral()
{
    ui->stackedPages->setCurrentIndex(1);
    setTabActive(1);
}

void Setting::showTabHelp()
{
    ui->stackedPages->setCurrentIndex(2);
    setTabActive(2);
}

void Setting::setTabActive(int index)
{
    ui->tabAppearance->setChecked(index == 0);
    ui->tabGeneral->setChecked(index == 1);
    ui->tabHelp->setChecked(index == 2);
}

// ─────────────────────────────────────────────
//  Date-time
// ─────────────────────────────────────────────
void Setting::updateDateTime()
{
    ui->lblDateTime_4->setText(
        QDateTime::currentDateTime().toString("dddd, dd MMMM yyyy | hh:mm:ss AP"));
}

// ─────────────────────────────────────────────
//  Translation table
// ─────────────────────────────────────────────
void Setting::setupTranslations()
{
    // English
    translations["English"]["lblTheme"]            = "🎨 Appearance Theme";
    translations["English"]["lblThemeDesc"]        = "Choose between light and dark theme";
    translations["English"]["lblLanguage"]         = "🌍 Language";
    translations["English"]["lblLanguageDesc"]     = "Select your preferred language";
    translations["English"]["lblOptions"]          = "🔧 General Options";
    translations["English"]["notificationsCheck"]  = "🔔 Enable Notifications";
    translations["English"]["soundCheck"]          = "🔊 Enable Sound Effects";
    translations["English"]["autoSaveCheck"]       = "💾 Auto-save Results";
    translations["English"]["analyticsCheck"]      = "📊 Send Usage Analytics";
    translations["English"]["lblPreview"]          = "👁️ Settings Preview";
    translations["English"]["btnLightTheme"]       = "☀️ Light Theme";
    translations["English"]["btnDarkTheme"]        = "🌙 Dark Theme";
    translations["English"]["btnApply"]            = "✅ Apply Settings";
    translations["English"]["btnReset"]            = "🔄 Reset to Default";
    translations["English"]["lblActions"]          = "⚡ Quick Actions";
    translations["English"]["lblActionsDesc"]      = "Apply or reset your settings";

    // Spanish
    translations["Spanish"]["lblTheme"]            = "🎨 Tema de Apariencia";
    translations["Spanish"]["lblThemeDesc"]        = "Elige entre tema claro y oscuro";
    translations["Spanish"]["lblLanguage"]         = "🌍 Idioma";
    translations["Spanish"]["lblLanguageDesc"]     = "Selecciona tu idioma preferido";
    translations["Spanish"]["lblOptions"]          = "🔧 Opciones Generales";
    translations["Spanish"]["notificationsCheck"]  = "🔔 Activar Notificaciones";
    translations["Spanish"]["soundCheck"]          = "🔊 Activar Efectos de Sonido";
    translations["Spanish"]["autoSaveCheck"]       = "💾 Guardar Resultados";
    translations["Spanish"]["analyticsCheck"]      = "📊 Enviar Analíticas";
    translations["Spanish"]["lblPreview"]          = "👁️ Vista Previa";
    translations["Spanish"]["btnLightTheme"]       = "☀️ Tema Claro";
    translations["Spanish"]["btnDarkTheme"]        = "🌙 Tema Oscuro";
    translations["Spanish"]["btnApply"]            = "✅ Aplicar Ajustes";
    translations["Spanish"]["btnReset"]            = "🔄 Restablecer";
    translations["Spanish"]["lblActions"]          = "⚡ Acciones Rápidas";
    translations["Spanish"]["lblActionsDesc"]      = "Aplicar o restablecer ajustes";

    // French
    translations["French"]["lblTheme"]             = "🎨 Thème d'Apparence";
    translations["French"]["lblThemeDesc"]         = "Choisir entre thème clair et sombre";
    translations["French"]["lblLanguage"]          = "🌍 Langue";
    translations["French"]["lblLanguageDesc"]      = "Sélectionnez votre langue préférée";
    translations["French"]["lblOptions"]           = "🔧 Options Générales";
    translations["French"]["notificationsCheck"]   = "🔔 Activer les Notifications";
    translations["French"]["soundCheck"]           = "🔊 Activer les Effets Sonores";
    translations["French"]["autoSaveCheck"]        = "💾 Sauvegarde Automatique";
    translations["French"]["analyticsCheck"]       = "📊 Envoyer les Analyses";
    translations["French"]["lblPreview"]           = "👁️ Aperçu des Paramètres";
    translations["French"]["btnLightTheme"]        = "☀️ Thème Clair";
    translations["French"]["btnDarkTheme"]         = "🌙 Thème Sombre";
    translations["French"]["btnApply"]             = "✅ Appliquer";
    translations["French"]["btnReset"]             = "🔄 Réinitialiser";
    translations["French"]["lblActions"]           = "⚡ Actions Rapides";
    translations["French"]["lblActionsDesc"]       = "Appliquer ou réinitialiser";

    // German
    translations["German"]["lblTheme"]             = "🎨 Erscheinungsbild";
    translations["German"]["lblThemeDesc"]         = "Hell oder dunkel wählen";
    translations["German"]["lblLanguage"]          = "🌍 Sprache";
    translations["German"]["lblLanguageDesc"]      = "Bevorzugte Sprache auswählen";
    translations["German"]["lblOptions"]           = "🔧 Allgemeine Optionen";
    translations["German"]["notificationsCheck"]   = "🔔 Benachrichtigungen aktivieren";
    translations["German"]["soundCheck"]           = "🔊 Soundeffekte aktivieren";
    translations["German"]["autoSaveCheck"]        = "💾 Automatisch speichern";
    translations["German"]["analyticsCheck"]       = "📊 Analysen senden";
    translations["German"]["lblPreview"]           = "👁️ Einstellungsvorschau";
    translations["German"]["btnLightTheme"]        = "☀️ Helles Design";
    translations["German"]["btnDarkTheme"]         = "🌙 Dunkles Design";
    translations["German"]["btnApply"]             = "✅ Einstellungen übernehmen";
    translations["German"]["btnReset"]             = "🔄 Zurücksetzen";
    translations["German"]["lblActions"]           = "⚡ Schnellaktionen";
    translations["German"]["lblActionsDesc"]       = "Einstellungen übernehmen oder zurücksetzen";

    // Chinese
    translations["Chinese"]["lblTheme"]            = "🎨 外观主题";
    translations["Chinese"]["lblThemeDesc"]        = "选择浅色或深色主题";
    translations["Chinese"]["lblLanguage"]         = "🌍 语言";
    translations["Chinese"]["lblLanguageDesc"]     = "选择您的首选语言";
    translations["Chinese"]["lblOptions"]          = "🔧 常规选项";
    translations["Chinese"]["notificationsCheck"]  = "🔔 启用通知";
    translations["Chinese"]["soundCheck"]          = "🔊 启用音效";
    translations["Chinese"]["autoSaveCheck"]       = "💾 自动保存结果";
    translations["Chinese"]["analyticsCheck"]      = "📊 发送使用分析";
    translations["Chinese"]["lblPreview"]          = "👁️ 设置预览";
    translations["Chinese"]["btnLightTheme"]       = "☀️ 浅色主题";
    translations["Chinese"]["btnDarkTheme"]        = "🌙 深色主题";
    translations["Chinese"]["btnApply"]            = "✅ 应用设置";
    translations["Chinese"]["btnReset"]            = "🔄 重置默认";
    translations["Chinese"]["lblActions"]          = "⚡ 快速操作";
    translations["Chinese"]["lblActionsDesc"]      = "应用或重置您的设置";

    // Japanese
    translations["Japanese"]["lblTheme"]           = "🎨 外観テーマ";
    translations["Japanese"]["lblThemeDesc"]       = "ライトまたはダークテーマを選択";
    translations["Japanese"]["lblLanguage"]        = "🌍 言語";
    translations["Japanese"]["lblLanguageDesc"]    = "使用する言語を選択";
    translations["Japanese"]["lblOptions"]         = "🔧 一般オプション";
    translations["Japanese"]["notificationsCheck"] = "🔔 通知を有効にする";
    translations["Japanese"]["soundCheck"]         = "🔊 サウンドを有効にする";
    translations["Japanese"]["autoSaveCheck"]      = "💾 結果を自動保存";
    translations["Japanese"]["analyticsCheck"]     = "📊 使用状況を送信";
    translations["Japanese"]["lblPreview"]         = "👁️ 設定プレビュー";
    translations["Japanese"]["btnLightTheme"]      = "☀️ ライトテーマ";
    translations["Japanese"]["btnDarkTheme"]       = "🌙 ダークテーマ";
    translations["Japanese"]["btnApply"]           = "✅ 設定を適用";
    translations["Japanese"]["btnReset"]           = "🔄 デフォルトに戻す";
    translations["Japanese"]["lblActions"]         = "⚡ クイックアクション";
    translations["Japanese"]["lblActionsDesc"]     = "設定を適用またはリセット";

    // Hindi
    translations["Hindi"]["lblTheme"]              = "🎨 थीम चुनें";
    translations["Hindi"]["lblThemeDesc"]          = "लाइट या डार्क थीम चुनें";
    translations["Hindi"]["lblLanguage"]           = "🌍 भाषा";
    translations["Hindi"]["lblLanguageDesc"]       = "अपनी पसंदीदा भाषा चुनें";
    translations["Hindi"]["lblOptions"]            = "🔧 सामान्य विकल्प";
    translations["Hindi"]["notificationsCheck"]    = "🔔 सूचनाएं सक्षम करें";
    translations["Hindi"]["soundCheck"]            = "🔊 ध्वनि प्रभाव सक्षम करें";
    translations["Hindi"]["autoSaveCheck"]         = "💾 परिणाम स्वतः-सहेजें";
    translations["Hindi"]["analyticsCheck"]        = "📊 उपयोग विश्लेषण भेजें";
    translations["Hindi"]["lblPreview"]            = "👁️ सेटिंग पूर्वावलोकन";
    translations["Hindi"]["btnLightTheme"]         = "☀️ लाइट थीम";
    translations["Hindi"]["btnDarkTheme"]          = "🌙 डार्क थीम";
    translations["Hindi"]["btnApply"]              = "✅ सेटिंग्स लागू करें";
    translations["Hindi"]["btnReset"]              = "🔄 डिफ़ॉल्ट पर रीसेट";
    translations["Hindi"]["lblActions"]            = "⚡ त्वरित क्रियाएं";
    translations["Hindi"]["lblActionsDesc"]        = "सेटिंग्स लागू करें या रीसेट करें";

    // Gujarati
    translations["Gujarati"]["lblTheme"]           = "🎨 થીમ પસંદ કરો";
    translations["Gujarati"]["lblThemeDesc"]       = "લાઇટ અથવા ડાર્ક થીમ પસંદ કરો";
    translations["Gujarati"]["lblLanguage"]        = "🌍 ભાષા";
    translations["Gujarati"]["lblLanguageDesc"]    = "તમારી પસંદીદા ભાષા પસંદ કરો";
    translations["Gujarati"]["lblOptions"]         = "🔧 સામાન્ય વિકલ્પો";
    translations["Gujarati"]["notificationsCheck"] = "🔔 સૂચનાઓ સક્ષમ કરો";
    translations["Gujarati"]["soundCheck"]         = "🔊 ધ્વનિ અસરો સક્ષમ કરો";
    translations["Gujarati"]["autoSaveCheck"]      = "💾 પરિણામો સ્વયં-સાચવો";
    translations["Gujarati"]["analyticsCheck"]     = "📊 ઉપયોગ વિશ્લેષણ મોકલો";
    translations["Gujarati"]["lblPreview"]         = "👁️ સેટિંગ પ્રિવ્યૂ";
    translations["Gujarati"]["btnLightTheme"]      = "☀️ લાઇટ થીમ";
    translations["Gujarati"]["btnDarkTheme"]       = "🌙 ડાર્ક થીમ";
    translations["Gujarati"]["btnApply"]           = "✅ સેટિંગ્સ લાગુ કરો";
    translations["Gujarati"]["btnReset"]           = "🔄 ડિફૉલ્ટ પર રીસેટ";
    translations["Gujarati"]["lblActions"]         = "⚡ ઝડપી ક્રિયાઓ";
    translations["Gujarati"]["lblActionsDesc"]     = "સેટિંગ્સ લાગુ કરો અથવા રીસેટ કરો";
}

// ─────────────────────────────────────────────
//  setupUI
// ─────────────────────────────────────────────
void Setting::setupUI()
{
    // Theme button group
    themeButtonGroup = new QButtonGroup(this);
    themeButtonGroup->addButton(ui->btnLightTheme, 0);
    themeButtonGroup->addButton(ui->btnDarkTheme,  1);
    themeButtonGroup->setExclusive(true);

    ui->btnLightTheme->setCheckable(true);
    ui->btnDarkTheme->setCheckable(true);

    // Tab button group
    tabButtonGroup = new QButtonGroup(this);
    tabButtonGroup->addButton(ui->tabAppearance, 0);
    tabButtonGroup->addButton(ui->tabGeneral,    1);
    tabButtonGroup->addButton(ui->tabHelp,       2);
    tabButtonGroup->setExclusive(true);

    // Start on Appearance page
    ui->stackedPages->setCurrentIndex(0);
    ui->tabAppearance->setChecked(true);

    // Language combo
    ui->languageCombo->addItem("🇬🇧 English");
    ui->languageCombo->addItem("🇪🇸 Spanish (Español)");
    ui->languageCombo->addItem("🇫🇷 French (Français)");
    ui->languageCombo->addItem("🇩🇪 German (Deutsch)");
    ui->languageCombo->addItem("🇨🇳 Chinese (中文)");
    ui->languageCombo->addItem("🇯🇵 Japanese (日本語)");
    ui->languageCombo->addItem("🇮🇳 Hindi (हिन्दी)");
    ui->languageCombo->addItem("🇮🇳 Gujarati (ગુજરાતી)");

    // Default checkbox states
    ui->notificationsCheck->setChecked(true);
    ui->soundCheck->setChecked(true);
    ui->autoSaveCheck->setChecked(false);
    ui->analyticsCheck->setChecked(false);
    ui->autoCapCheck->setChecked(true);
    ui->mirrorCheck->setChecked(false);
    ui->overlayCheck->setChecked(true);
}

// ─────────────────────────────────────────────
//  loadSettings
// ─────────────────────────────────────────────
void Setting::loadSettings()
{
    currentTheme    = appSettings->value("Appearance/Theme",   "Light").toString();
    currentLanguage = appSettings->value("General/Language",   "English").toString();

    // Sync theme buttons
    if (currentTheme == "Light")
        ui->btnLightTheme->setChecked(true);
    else
        ui->btnDarkTheme->setChecked(true);

    // Sync language combo
    int idx = 0;
    if      (currentLanguage == "Spanish")  idx = 1;
    else if (currentLanguage == "French")   idx = 2;
    else if (currentLanguage == "German")   idx = 3;
    else if (currentLanguage == "Chinese")  idx = 4;
    else if (currentLanguage == "Japanese") idx = 5;
    else if (currentLanguage == "Hindi")    idx = 6;
    else if (currentLanguage == "Gujarati") idx = 7;

    ui->languageCombo->blockSignals(true);
    ui->languageCombo->setCurrentIndex(idx);
    ui->languageCombo->blockSignals(false);

    // General options
    ui->notificationsCheck->setChecked(
        appSettings->value("General/Notifications", true).toBool());
    ui->soundCheck->setChecked(
        appSettings->value("General/Sound", true).toBool());
    ui->autoSaveCheck->setChecked(
        appSettings->value("General/AutoSave", false).toBool());
    ui->analyticsCheck->setChecked(
        appSettings->value("General/Analytics", false).toBool());

    // Camera options
    ui->autoCapCheck->setChecked(
        appSettings->value("Camera/AutoCapture", true).toBool());
    ui->mirrorCheck->setChecked(
        appSettings->value("Camera/Mirror", false).toBool());
    ui->overlayCheck->setChecked(
        appSettings->value("Camera/Overlay", true).toBool());

    applyLanguageToUI(currentLanguage);
    updatePreview();
}

// ─────────────────────────────────────────────
//  saveSettings
// ─────────────────────────────────────────────
void Setting::saveSettings()
{
    appSettings->setValue("Appearance/Theme",      currentTheme);
    appSettings->setValue("General/Language",      currentLanguage);
    appSettings->setValue("General/Notifications", ui->notificationsCheck->isChecked());
    appSettings->setValue("General/Sound",         ui->soundCheck->isChecked());
    appSettings->setValue("General/AutoSave",      ui->autoSaveCheck->isChecked());
    appSettings->setValue("General/Analytics",     ui->analyticsCheck->isChecked());
    appSettings->setValue("Camera/AutoCapture",    ui->autoCapCheck->isChecked());
    appSettings->setValue("Camera/Mirror",         ui->mirrorCheck->isChecked());
    appSettings->setValue("Camera/Overlay",        ui->overlayCheck->isChecked());
    appSettings->sync();
}

// ─────────────────────────────────────────────
//  applyLanguageToUI
// ─────────────────────────────────────────────
void Setting::applyLanguageToUI(const QString &language)
{
    QString lang = translations.contains(language) ? language : "English";

    auto t = [&](const QString &key) -> QString {
        return translations[lang].value(key, translations["English"].value(key));
    };

    ui->lblTheme->setText(t("lblTheme"));
    ui->lblThemeDesc->setText(t("lblThemeDesc"));
    ui->lblLanguage->setText(t("lblLanguage"));
    ui->lblLanguageDesc->setText(t("lblLanguageDesc"));
    ui->lblOptions->setText(t("lblOptions"));
    ui->notificationsCheck->setText(t("notificationsCheck"));
    ui->soundCheck->setText(t("soundCheck"));
    ui->autoSaveCheck->setText(t("autoSaveCheck"));
    ui->analyticsCheck->setText(t("analyticsCheck"));
    ui->lblPreview->setText(t("lblPreview"));
    ui->btnLightTheme->setText(t("btnLightTheme"));
    ui->btnDarkTheme->setText(t("btnDarkTheme"));
    ui->btnApply->setText(t("btnApply"));
    ui->btnReset->setText(t("btnReset"));
    ui->btnApplyGen->setText(t("btnApply"));
    ui->btnResetGen->setText(t("btnReset"));
    ui->lblActions->setText(t("lblActions"));
    ui->lblActionsDesc->setText(t("lblActionsDesc"));
    ui->lblGenActions->setText(t("lblActions"));
    ui->lblGenActionsDesc->setText(t("lblActionsDesc"));
}

// ─────────────────────────────────────────────
//  updatePreview
// ─────────────────────────────────────────────
void Setting::updatePreview()
{
    ui->previewText->setPlainText(
        QString("Theme         : %1\n"
                "Language      : %2\n"
                "Notifications : %3\n"
                "Sound Effects : %4\n"
                "Auto-Save     : %5\n"
                "Auto-Capture  : %6\n"
                "Overlay       : %7")
        .arg(currentTheme)
        .arg(currentLanguage)
        .arg(ui->notificationsCheck->isChecked() ? "Enabled" : "Disabled")
        .arg(ui->soundCheck->isChecked()         ? "Enabled" : "Disabled")
        .arg(ui->autoSaveCheck->isChecked()      ? "Enabled" : "Disabled")
        .arg(ui->autoCapCheck->isChecked()       ? "Enabled" : "Disabled")
        .arg(ui->overlayCheck->isChecked()       ? "Enabled" : "Disabled"));
}

// ─────────────────────────────────────────────
//  Theme slots
// ─────────────────────────────────────────────
void Setting::onLightThemeClicked()
{
    currentTheme = "Light";
    updatePreview();
}

void Setting::onDarkThemeClicked()
{
    currentTheme = "Dark";
    updatePreview();
}

// ─────────────────────────────────────────────
//  Language slot
// ─────────────────────────────────────────────
void Setting::onLanguageChanged(int index)
{
    static const QString langs[] = {
        "English","Spanish","French","German",
        "Chinese","Japanese","Hindi","Gujarati"
    };
    if (index >= 0 && index < 8) {
        currentLanguage = langs[index];
        applyLanguageToUI(currentLanguage);
        updatePreview();
    }
}

// ─────────────────────────────────────────────
//  Apply
// ─────────────────────────────────────────────
void Setting::onApplyClicked()
{
    saveSettings();

    // Apply theme GLOBALLY to every open window
    ThemeManager::instance()->applyTheme(currentTheme);

    emit themeChanged(currentTheme);
    emit languageChanged(currentLanguage);
    emit settingsApplied(currentTheme, currentLanguage,
                         ui->notificationsCheck->isChecked(),
                         ui->soundCheck->isChecked());

    QMessageBox::information(this, "Settings Applied",
        QString("Settings saved successfully!\n\nTheme: %1\nLanguage: %2")
        .arg(currentTheme).arg(currentLanguage));
}

// ─────────────────────────────────────────────
//  Reset
// ─────────────────────────────────────────────
void Setting::onResetClicked()
{
    if (QMessageBox::question(this, "Reset Settings",
            "Reset all settings to defaults?",
            QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes)
        return;

    currentTheme    = "Light";
    currentLanguage = "English";

    ui->btnLightTheme->setChecked(true);

    ui->languageCombo->blockSignals(true);
    ui->languageCombo->setCurrentIndex(0);
    ui->languageCombo->blockSignals(false);

    ui->notificationsCheck->setChecked(true);
    ui->soundCheck->setChecked(true);
    ui->autoSaveCheck->setChecked(false);
    ui->analyticsCheck->setChecked(false);
    ui->autoCapCheck->setChecked(true);
    ui->mirrorCheck->setChecked(false);
    ui->overlayCheck->setChecked(true);

    ThemeManager::instance()->applyTheme(currentTheme);

    applyLanguageToUI(currentLanguage);
    saveSettings();
    updatePreview();

    QMessageBox::information(this, "Reset Complete",
        "All settings have been reset to defaults.");
}

// ─────────────────────────────────────────────
//  Accessors
// ─────────────────────────────────────────────
QString Setting::getCurrentTheme()    const { return currentTheme;    }
QString Setting::getCurrentLanguage() const { return currentLanguage; }