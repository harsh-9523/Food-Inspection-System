#include "languagemanager.h"
#include <QMap>
const QString LanguageManager::ENGLISH_CODE = "en";
const QString LanguageManager::HINDI_CODE = "hi";

LanguageManager *LanguageManager::m_instance = nullptr;

LanguageManager::LanguageManager() : m_currentLanguage(English)
{
    loadTranslations();
}

LanguageManager *LanguageManager::instance()
{
    if (!m_instance) {
        m_instance = new LanguageManager();
    }
    return m_instance;
}

void LanguageManager::setLanguage(Language lang)
{
    if (lang == ComingSoon) {
        m_currentLanguage = English;  // Fallback to English
    } else {
        m_currentLanguage = lang;
    }
}

LanguageManager::Language LanguageManager::currentLanguage() const
{
    return m_currentLanguage;
}

QString LanguageManager::getTranslation(const QString &key)
{
    if (m_translations.contains(key)) {
        QMap<Language, QString> translations = m_translations[key];
        if (translations.contains(m_currentLanguage)) {
            return translations[m_currentLanguage];
        }
    }
    return key;  // Fallback to key if translation not found
}

QString LanguageManager::getLanguageName(Language lang)
{
    switch (lang) {
    case English:
        return "English";
    case Hindi:
        return "हिन्दी (Hindi)";
    case ComingSoon:
        return "Coming Soon";
    default:
        return "Unknown";
    }
}

void LanguageManager::loadTranslations()
{
    initEnglishTranslations();
    initHindiTranslations();
}

void LanguageManager::initEnglishTranslations()
{
    // Login
    m_translations["LOGIN_TITLE"][English] = "Login";
    m_translations["USERNAME"][English] = "Username";
    m_translations["PASSWORD"][English] = "Password";
    m_translations["LOGIN_BUTTON"][English] = "Login";
    m_translations["INVALID_CREDENTIALS"][English] = "Invalid Username or Password!";
    m_translations["LOGIN_REQUIRED"][English] = "Please enter username and password";
    
    // Dashboard
    m_translations["DASHBOARD"][English] = "Dashboard";
    m_translations["HOME"][English] = "Home";
    m_translations["CAMERA"][English] = "Camera";
    m_translations["REPORTS"][English] = "Reports";
    m_translations["LOGS"][English] = "Logs";
    m_translations["SETTINGS"][English] = "Settings";
    m_translations["HARDWARE"][English] = "Hardware";
    m_translations["LOGOUT"][English] = "Logout";
    m_translations["EXIT"][English] = "Exit";
    
    // Home/Inspection
    m_translations["START"][English] = "▶  START";
    m_translations["STOP"][English] = "■  STOP";
    m_translations["FOOD_NAME"][English] = "Food: ";
    m_translations["STATUS"][English] = "Status: ";
    m_translations["CONFIDENCE"][English] = "Confidence: ";
    m_translations["TOTAL"][English] = "Total: ";
    m_translations["GOOD"][English] = "✅ Good: ";
    m_translations["BAD"][English] = "❌ Bad: ";
    m_translations["SESSION_RUNNING"][English] = "Session already running!";
    m_translations["NO_CAMERA"][English] = "Camera could not be opened";
    m_translations["NO_SESSION"][English] = "No active session to stop.";
    
    // Reports
    m_translations["SESSION_DATE"][English] = "Session Date";
    m_translations["START_TIME"][English] = "Start Time";
    m_translations["END_TIME"][English] = "End Time";
    m_translations["TOTAL_ITEMS"][English] = "Total Items";
    m_translations["GOOD_ITEMS"][English] = "Good Items";
    m_translations["BAD_ITEMS"][English] = "Bad Items";
    m_translations["SESSION_DETAILS"][English] = "Session Details";
    m_translations["FILTER"][English] = "Filter";
    m_translations["DATE_FROM"][English] = "From Date";
    m_translations["DATE_TO"][English] = "To Date";
    m_translations["APPLY_FILTER"][English] = "Apply Filter";
    m_translations["RESET_FILTER"][English] = "Reset";
    
    // Logs
    m_translations["LOG_DATE"][English] = "Date";
    m_translations["LOG_TIME"][English] = "Time";
    m_translations["LOG_ACTION"][English] = "Action";
    m_translations["LOG_STATUS"][English] = "Status";
    m_translations["LOG_MESSAGE"][English] = "Message";
    m_translations["SESSION_CREATED"][English] = "Session Created";
    m_translations["SESSION_ENDED"][English] = "Session Ended";
    m_translations["LOGIN_SUCCESS"][English] = "Login Success";
    m_translations["LOGIN_FAILED"][English] = "Login Failed";
    m_translations["LOGOUT_SUCCESS"][English] = "Logout Success";
    
    // Settings
    m_translations["LANGUAGE"][English] = "Language";
    m_translations["SELECT_LANGUAGE"][English] = "Select Language";
    m_translations["APPLY"][English] = "Apply";
    m_translations["COMING_SOON"][English] = "Coming Soon";
    
    // Common
    m_translations["OK"][English] = "OK";
    m_translations["CANCEL"][English] = "Cancel";
    m_translations["BACK"][English] = "Back";
    m_translations["SAVE"][English] = "Save";
    m_translations["DELETE"][English] = "Delete";
    m_translations["CLOSE"][English] = "Close";
}

void LanguageManager::initHindiTranslations()
{
    // Login
    m_translations["LOGIN_TITLE"][Hindi] = "लॉगिन";
    m_translations["USERNAME"][Hindi] = "उपयोगकर्ता नाम";
    m_translations["PASSWORD"][Hindi] = "पासवर्ड";
    m_translations["LOGIN_BUTTON"][Hindi] = "लॉगिन करें";
    m_translations["INVALID_CREDENTIALS"][Hindi] = "अमान्य उपयोगकर्ता नाम या पासवर्ड!";
    m_translations["LOGIN_REQUIRED"][Hindi] = "कृपया उपयोगकर्ता नाम और पासवर्ड दर्ज करें";
    
    // Dashboard
    m_translations["DASHBOARD"][Hindi] = "डैशबोर्ड";
    m_translations["HOME"][Hindi] = "होम";
    m_translations["CAMERA"][Hindi] = "कैमरा";
    m_translations["REPORTS"][Hindi] = "रिपोर्ट";
    m_translations["LOGS"][Hindi] = "लॉग";
    m_translations["SETTINGS"][Hindi] = "सेटिंग्स";
    m_translations["HARDWARE"][Hindi] = "हार्डवेयर";
    m_translations["LOGOUT"][Hindi] = "लॉगआउट";
    m_translations["EXIT"][Hindi] = "बाहर निकलें";
    
    // Home/Inspection
    m_translations["START"][Hindi] = "▶  शुरू करें";
    m_translations["STOP"][Hindi] = "■  रोकें";
    m_translations["FOOD_NAME"][Hindi] = "भोजन: ";
    m_translations["STATUS"][Hindi] = "स्थिति: ";
    m_translations["CONFIDENCE"][Hindi] = "आत्मविश्वास: ";
    m_translations["TOTAL"][Hindi] = "कुल: ";
    m_translations["GOOD"][Hindi] = "✅ अच्छा: ";
    m_translations["BAD"][Hindi] = "❌ बुरा: ";
    m_translations["SESSION_RUNNING"][Hindi] = "सत्र पहले से चल रहा है!";
    m_translations["NO_CAMERA"][Hindi] = "कैमरा खोला नहीं जा सका";
    m_translations["NO_SESSION"][Hindi] = "रोकने के लिए कोई सक्रिय सत्र नहीं है।";
    
    // Reports
    m_translations["SESSION_DATE"][Hindi] = "सत्र तारीख";
    m_translations["START_TIME"][Hindi] = "शुरूआत समय";
    m_translations["END_TIME"][Hindi] = "समाप्ति समय";
    m_translations["TOTAL_ITEMS"][Hindi] = "कुल आइटम";
    m_translations["GOOD_ITEMS"][Hindi] = "अच्छे आइटम";
    m_translations["BAD_ITEMS"][Hindi] = "खराब आइटम";
    m_translations["SESSION_DETAILS"][Hindi] = "सत्र विवरण";
    m_translations["FILTER"][Hindi] = "फ़िल्टर";
    m_translations["DATE_FROM"][Hindi] = "तारीख से";
    m_translations["DATE_TO"][Hindi] = "तारीख तक";
    m_translations["APPLY_FILTER"][Hindi] = "फ़िल्टर लागू करें";
    m_translations["RESET_FILTER"][Hindi] = "रीसेट करें";
    
    // Logs
    m_translations["LOG_DATE"][Hindi] = "तारीख";
    m_translations["LOG_TIME"][Hindi] = "समय";
    m_translations["LOG_ACTION"][Hindi] = "कार्यवाही";
    m_translations["LOG_STATUS"][Hindi] = "स्थिति";
    m_translations["LOG_MESSAGE"][Hindi] = "संदेश";
    m_translations["SESSION_CREATED"][Hindi] = "सत्र बनाया गया";
    m_translations["SESSION_ENDED"][Hindi] = "सत्र समाप्त";
    m_translations["LOGIN_SUCCESS"][Hindi] = "लॉगिन सफल";
    m_translations["LOGIN_FAILED"][Hindi] = "लॉगिन विफल";
    m_translations["LOGOUT_SUCCESS"][Hindi] = "लॉगआउट सफल";
    
    // Settings
    m_translations["LANGUAGE"][Hindi] = "भाषा";
    m_translations["SELECT_LANGUAGE"][Hindi] = "भाषा चुनें";
    m_translations["APPLY"][Hindi] = "लागू करें";
    m_translations["COMING_SOON"][Hindi] = "जल्द आ रहा है";
    
    // Common
    m_translations["OK"][Hindi] = "ठीक है";
    m_translations["CANCEL"][Hindi] = "रद्द करें";
    m_translations["BACK"][Hindi] = "वापस";
    m_translations["SAVE"][Hindi] = "सहेजें";
    m_translations["DELETE"][Hindi] = "हटाएं";
    m_translations["CLOSE"][Hindi] = "बंद करें";
}
