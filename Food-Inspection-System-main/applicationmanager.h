#ifndef APPLICATIONMANAGER_H
#define APPLICATIONMANAGER_H

#include <QObject>
#include <QSplashScreen>
#include <QThread>

#include "databasemanager.h"
#include "databaseworker.h"
#include "languagemanager.h"
#include "login.h"
#include "home.h"
#include "report.h"
#include "dashboard.h"
#include "log.h"
#include "setting.h"
#include "hardware.h"
#include "mainwindow.h"

class ApplicationManager : public QObject
{
    Q_OBJECT

public:
    explicit ApplicationManager(QObject *parent = nullptr);
    ~ApplicationManager();
    void start();

    DatabaseManager m_db;
    DatabaseWorker *m_dbWorker = nullptr;
    QThread *m_workerThread = nullptr;
    LanguageManager *m_languageManager = nullptr;
    
    int currentUserId = -1;
    int currentSessionId = -1;

    // Declare pointers to your widget classes here
    Login *login = nullptr;
    Home *home = nullptr;
    Report *report = nullptr;
    Dashboard *dashboard = nullptr;
    Log *log = nullptr;
    Setting *setting = nullptr;
    Hardware *hardware = nullptr;

    MainWindow *mainWindow = nullptr;

private:
    QSplashScreen *splash = nullptr;
    void setupConnections();
    void initializeWorkerThread();
    void initializeLanguageManager();
};

#endif // APPLICATIONMANAGER_H
