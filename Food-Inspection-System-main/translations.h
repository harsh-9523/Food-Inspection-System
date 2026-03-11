#ifndef TRANSLATIONS_H
#define TRANSLATIONS_H

#include <QString>
#include "languagemanager.h"

// Macro for easy translation access
#define TR(key) LanguageManager::instance()->getTranslation(key)

// Translation key constants
namespace TranslationKeys {
    // Login
    const char* LOGIN_TITLE = "LOGIN_TITLE";
    const char* USERNAME = "USERNAME";
    const char* PASSWORD = "PASSWORD";
    const char* LOGIN_BUTTON = "LOGIN_BUTTON";
    const char* INVALID_CREDENTIALS = "INVALID_CREDENTIALS";
    
    // Dashboard
    const char* DASHBOARD = "DASHBOARD";
    const char* HOME = "HOME";
    const char* CAMERA = "CAMERA";
    const char* REPORTS = "REPORTS";
    const char* LOGS = "LOGS";
    const char* SETTINGS = "SETTINGS";
    const char* HARDWARE = "HARDWARE";
    const char* LOGOUT = "LOGOUT";
    
    // Home/Inspection
    const char* START = "START";
    const char* STOP = "STOP";
    const char* FOOD_NAME = "FOOD_NAME";
    const char* STATUS = "STATUS";
    const char* CONFIDENCE = "CONFIDENCE";
    const char* TOTAL = "TOTAL";
    const char* GOOD = "GOOD";
    const char* BAD = "BAD";
    
    // Reports & Logs
    const char* SESSION_DATE = "SESSION_DATE";
    const char* START_TIME = "START_TIME";
    const char* END_TIME = "END_TIME";
    const char* FILTER = "FILTER";
    const char* APPLY_FILTER = "APPLY_FILTER";
    const char* RESET_FILTER = "RESET_FILTER";
    
    // Settings
    const char* LANGUAGE = "LANGUAGE";
    const char* SELECT_LANGUAGE = "SELECT_LANGUAGE";
    const char* COMING_SOON = "COMING_SOON";
    
    // Common
    const char* OK = "OK";
    const char* CANCEL = "CANCEL";
}

#endif // TRANSLATIONS_H
