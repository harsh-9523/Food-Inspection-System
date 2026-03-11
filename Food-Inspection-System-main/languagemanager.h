#ifndef LANGUAGEMANAGER_H
#define LANGUAGEMANAGER_H

#include <QString>
#include <QMap>

class LanguageManager
{
public:
    enum Language {
        English = 0,
        Hindi = 1,
        ComingSoon = 2
    };

    static LanguageManager* instance();
    
    void setLanguage(Language lang);
    Language currentLanguage() const;
    
    QString getTranslation(const QString &key);
    QString getLanguageName(Language lang);
    
    // Language codes
    static const QString ENGLISH_CODE;
    static const QString HINDI_CODE;

private:
    LanguageManager();
    ~LanguageManager();
    
    static LanguageManager *m_instance;
    Language m_currentLanguage;
    QMap<QString, QMap<Language, QString>> m_translations;
    
    void loadTranslations();
    void initEnglishTranslations();
    void initHindiTranslations();
};

#endif // LANGUAGEMANAGER_H
