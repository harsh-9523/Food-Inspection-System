#include "applicationmanager.h"
#include <QPixmap>
#include <QTimer>
#include <QtDebug>
#include <QApplication>
#include "mainwindow.h"
#include "login.h"

ApplicationManager::ApplicationManager(QObject *parent)
    : QObject(parent)
{
    if (!m_db.openDatabase("Food_Insception_System.db"))
        qDebug() << "Database failed to open!";

    // Initialize worker thread
    initializeWorkerThread();

    splash = new QSplashScreen(QPixmap(":/images/ishitva.png"));

    mainWindow = new MainWindow(this, &m_db);  // pass ApplicationManager and DatabaseManager

    // Assign pointers for convenience as pointers
    login = mainWindow->login;
    dashboard = mainWindow->dashboard;
    home = mainWindow->home;
    report = mainWindow->report;
    log = mainWindow->log;
    setting = mainWindow->setting;
    hardware = mainWindow->hardware;

    setupConnections();
}

ApplicationManager::~ApplicationManager()
{
    if (m_workerThread) {
        m_workerThread->quit();
        m_workerThread->wait();
        delete m_workerThread;
    }
}

void ApplicationManager::initializeWorkerThread()
{
    // Create worker thread
    m_workerThread = new QThread(this);
    
    // Create database worker
    m_dbWorker = new DatabaseWorker(&m_db);
    m_dbWorker->moveToThread(m_workerThread);
    
    // Start the worker thread
    m_workerThread->start();
    
    qDebug() << "Worker thread initialized: UI thread and Worker thread running";
}

void ApplicationManager::start()
{
    splash->show();
    splash->showMessage("Loading...",
                        Qt::AlignBottom | Qt::AlignCenter,
                        Qt::white);

    QTimer::singleShot(3000, this, [=]()
    {
        splash->finish(mainWindow);
        mainWindow->showMaximized();
    });
}

void ApplicationManager::setupConnections()
{
    // ======================= WORKER THREAD CONNECTIONS =========================
    // Connect login to database worker
    connect(login, &Login::loginCheckRequested, m_dbWorker, &DatabaseWorker::checkLoginAsync);
    connect(m_dbWorker, &DatabaseWorker::loginCheckResult, login, &Login::handleLoginCheckResult);
    
    // Set database worker for Home
    home->setDatabaseWorker(m_dbWorker);
    
    // Connect Home to database worker
    connect(home, &Home::createSessionRequested, m_dbWorker, &DatabaseWorker::createSessionAsync);
    connect(m_dbWorker, &DatabaseWorker::sessionCreated, home, &Home::handleSessionCreated);
    
    connect(home, &Home::endSessionRequested, m_dbWorker, &DatabaseWorker::endSessionAsync);
    connect(m_dbWorker, &DatabaseWorker::sessionEnded, home, &Home::handleSessionEnded);
    
    connect(home, &Home::insertAIResultRequested, m_dbWorker, &DatabaseWorker::insertAIResultAsync);
    connect(m_dbWorker, &DatabaseWorker::aiResultInserted, home, &Home::handleAIResultInserted);
    
    // ======================= LOGIN =================================================
    connect(login, &Login::loginSuccess, this, [&](int userId) {
        qDebug() << "Login success. User ID:" << userId;
        currentUserId = userId;

        // Switch to dashboard
        mainWindow->stack->setCurrentWidget(dashboard);
    });

    // ======================= DASHBOARD =============================================
    connect(dashboard, &Dashboard::close, this, [&]() {
        home->on_btnStop_clicked();
        QApplication::quit();
    });

    connect(dashboard, &Dashboard::logoutSuccess, this, [&]() {
        home->handleLogout();
        login->clearFields();
        mainWindow->stack->setCurrentWidget(login);
    });

    connect(dashboard, &Dashboard::cameraSuccess, this, [&]() {
        mainWindow->stack->setCurrentWidget(home);
    });

    connect(dashboard, &Dashboard::reportSuccess, this, [&]() {
        mainWindow->stack->setCurrentWidget(report);
    });

    connect(dashboard, &Dashboard::logSuccess, this, [&]() {
        mainWindow->stack->setCurrentWidget(log);
    });

    connect(dashboard, &Dashboard::settingSuccess, this, [&]() {
        mainWindow->stack->setCurrentWidget(setting);
    });

    connect(dashboard, &Dashboard::hardwareSuccess, this, [&]() {
        mainWindow->stack->setCurrentWidget(hardware);
    });

    // ======================= HOME ==================================================
    connect(home, &Home::openReport, this, [&](QDateTime start, QDateTime end, QString total, QString actual) {
        // Pass AI inspection result data to Report
        report->setReportData(
            home->getTotalCount(),
            home->getGoodCount(),
            home->getBadCount(),
            home->getAvgConfGood(),
            home->getAvgConfBad(),
            home->getLastFoodName(),
            home->getLastCategory()
        );

        report->setSessionData(start, end, total, actual);
        mainWindow->stack->setCurrentWidget(report);
    });

    connect(home, &Home::goBackHome, this, [&]() {
        mainWindow->stack->setCurrentWidget(dashboard);
    });

    connect(home, &Home::close, this, [&]() {
        home->on_btnStop_clicked();
        QApplication::quit();
    });

    // ======================= REPORT ================================================
    connect(report, &Report::goBackHome, this, [&]() {
        mainWindow->stack->setCurrentWidget(dashboard);
    });

    connect(report, &Report::back, this, [&]() {
        mainWindow->stack->setCurrentWidget(home);
    });

    connect(report, &Report::close, this, [&]() {
        home->on_btnStop_clicked();
        QApplication::quit();
    });

    // ======================= LOG ===================================================
    connect(log, &Log::goBackHome, this, [&]() {
        mainWindow->stack->setCurrentWidget(dashboard);
    });

    connect(log, &Log::back, this, [&]() {
        mainWindow->stack->setCurrentWidget(dashboard);
    });

    connect(log, &Log::close, this, [&]() {
        home->on_btnStop_clicked();
        QApplication::quit();
    });

    // ======================= SETTING ===============================================
    connect(setting, &Setting::goBackHome, this, [&]() {
        mainWindow->stack->setCurrentWidget(dashboard);
    });

    connect(setting, &Setting::back, this, [&]() {
        mainWindow->stack->setCurrentWidget(dashboard);
    });

    connect(setting, &Setting::close, this, [&]() {
        home->on_btnStop_clicked();
        QApplication::quit();
    });

    // ======================= HARDWARE ==============================================
    connect(hardware, &Hardware::goBackHome, this, [&]() {
        mainWindow->stack->setCurrentWidget(dashboard);
    });

    connect(hardware, &Hardware::back, this, [&]() {
        mainWindow->stack->setCurrentWidget(dashboard);
    });

    connect(hardware, &Hardware::close, this, [&]() {
        home->on_btnStop_clicked();
        QApplication::quit();
    });
}
