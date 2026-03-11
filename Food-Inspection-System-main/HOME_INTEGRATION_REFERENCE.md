// ═══════════════════════════════════════════════════════════════════════════
// HOME.H - Updated Integration Points for YOLO CameraWorker
// ═══════════════════════════════════════════════════════════════════════════

#ifndef HOME_H
#define HOME_H

#include <QWidget>
#include <QTimer>
#include <QThread>
#include <opencv2/opencv.hpp>
#include <QDateTime>
#include <QElapsedTimer>

#include "ui_home.h"
#include "ui_dashboard.h"
#include "ui_login.h"
#include "ui_report.h"
#include "report.h"
#include "dashboard.h"
#include "databasemanager.h"
#include "login.h"
#include "cameraworker.h"  // ★ NEW: Include CameraWorker with YOLO

namespace Ui {
class Home;
}

class ApplicationManager;
class DatabaseWorker;
class CameraWorker;  // ★ NEW: Forward declaration

// ─────────────────────────────────────────────────────────────────────────────
// Struct to hold one AI inference result for a single detected item
// ─────────────────────────────────────────────────────────────────────────────
struct AIResult {
    QString foodName;       // e.g. "Apple", "Banana", "Bread"
    QString category;       // e.g. "Fruit", "Vegetable", "Bakery"
    bool    isGood;         // true = Good, false = Bad
    float   confidence;     // 0.0 – 1.0
};

class Home : public QWidget
{
    Q_OBJECT

public:
    explicit Home(ApplicationManager *appManager, QWidget *parent = nullptr);
    ~Home();

    // ── Accessors used by ApplicationManager / Report ──────────────────────
    int  getTotalCount()    const { return totalDetected; }
    int  getGoodCount()     const { return goodCount; }
    int  getBadCount()      const { return badCount; }
    float getAvgConfGood()  const { return (goodCount > 0) ? (sumConfGood / goodCount)  : 0.0f; }
    float getAvgConfBad()   const { return (badCount  > 0) ? (sumConfBad  / badCount)   : 0.0f; }
    QString getLastFoodName()     const { return lastFoodName; }
    QString getLastCategory()     const { return lastCategory; }

    double getCpuTemperature();
    
    void setDatabaseWorker(DatabaseWorker *worker) { m_dbWorker = worker; }

signals:
    void openReport(QDateTime start, QDateTime end, QString total, QString actual);
    void close();
    void goBackHome();
    
    // Database worker signals
    void createSessionRequested(int userId, const QString &date,
                               const QString &startTime, double temperature);
    void endSessionRequested(int sessionId, const QString &endTime, int totalSeconds);
    void insertAIResultRequested(int sessionId,
                                const QString &category, const QString &foodName,
                                int total, int good, int bad,
                                double confGood, double confBad);
    
    // Logging signals
    void logRequested(int userId, const QString &action, const QString &status, const QString &message);

public slots:
    void handleLogout();
    void on_reportButton_clicked();
    void on_btnClose_clicked();
    void on_btnStart_clicked();
    void on_btnStop_clicked();
    void on_backButton_clicked();
    void updateDateTime();
    
    // ★ NEW: Slots for YOLO CameraWorker
    void onDetectionResult(const QImage &frame, const AIResult &result);
    void onCameraInitialized(bool success);
    void onDetectorInitialized(bool success);
    void onCameraError(const QString &error);
    
    // Database worker slots
    void handleSessionCreated(int sessionId);
    void handleSessionEnded(bool success);
    void handleAIResultInserted(bool success);

public:
    // Session timing – accessed by ApplicationManager
    QTimer      *liveTimer;
    QDateTime    sessionStartTime;
    QDateTime    sessionEndTime;
    QElapsedTimer actualTimer;
    QString      totalSessionTime;
    QString      actualSessionTime;
    bool         sessionRunning = false;

private:
    Ui::Home *ui;
    // ★ OLD: cv::VideoCapture cap;  // REMOVED - now in CameraWorker
    QTimer   *timer;
    QTimer   *dateTimeTimer;
    ApplicationManager *app;
    DatabaseWorker *m_dbWorker = nullptr;

    // ─── Image retention helpers ───
    QString createFolder(const QString &type);
    void    cleanupOldImages(const QString &folderPath, int maxImages);
    static const int MAX_IMAGES = 10;

    // ─── AI Inspection counters ───
    int   totalDetected = 0;
    int   goodCount     = 0;
    int   badCount      = 0;
    float sumConfGood   = 0.0f;
    float sumConfBad    = 0.0f;

    QString lastFoodName  = "--";
    QString lastCategory  = "--";
    QString lastItemLabel = "--";

    // Stable-detection state (prevents double-counting same item)
    QString       lastRawLabel   = "";
    QString       stableLabel    = "";
    QElapsedTimer stableTimer;
    const int     STABLE_TIME_MS = 600;

    // ─── Reset helper ───
    void resetInspectionCounters();

    // ─── Save captured frame ───
    void saveCapture(const cv::Mat &roi, const AIResult &result);

    // ★ NEW: YOLO CameraWorker members
    CameraWorker *m_cameraWorker = nullptr;
    QThread *m_cameraThread = nullptr;
};

#endif // HOME_H


// ═══════════════════════════════════════════════════════════════════════════
// HOME.CPP - Updated Constructor and Key Methods
// ═══════════════════════════════════════════════════════════════════════════

#include <QTimer>
#include <QDebug>
#include <QDir>
#include <QDate>
#include <QDateTime>
#include <QStandardPaths>
#include <QMessageBox>

#include "home.h"
#include "ui_home.h"
#include "ui_dashboard.h"
#include "ui_login.h"
#include "ui_report.h"
#include "report.h"
#include "dashboard.h"
#include "databasemanager.h"
#include "login.h"
#include "applicationmanager.h"
#include "config.h"  // ★ NEW: Include for YOLO paths

// ═════════════════════════════════════════════════════════════════════════════
// Constructor - Initialize YOLO CameraWorker
// ═════════════════════════════════════════════════════════════════════════════
Home::Home(ApplicationManager *appManager, QWidget *parent)
    : QWidget(parent),
      ui(new Ui::Home),
      app(appManager)
{
    ui->setupUi(this);

    // ───────────────────────────────────────────────────────────────────────
    // ★ NEW: Initialize CameraWorker with YOLO Detection on separate thread
    // ───────────────────────────────────────────────────────────────────────
    m_cameraThread = new QThread(this);
    m_cameraWorker = new CameraWorker();
    m_cameraWorker->moveToThread(m_cameraThread);

    // Connect worker initialization signals
    connect(m_cameraWorker, &CameraWorker::cameraInitialized,
            this, &Home::onCameraInitialized);
    connect(m_cameraWorker, &CameraWorker::detectorInitialized,
            this, &Home::onDetectorInitialized);
    connect(m_cameraWorker, &CameraWorker::cameraError,
            this, &Home::onCameraError);

    // ★ CRITICAL: Connect detection result signal (emitted from worker thread)
    // Use Qt::QueuedConnection for thread-safe communication
    connect(m_cameraWorker, &CameraWorker::detectionResult,
            this, &Home::onDetectionResult,
            Qt::QueuedConnection);

    // Connect worker cleanup on thread finished
    connect(m_cameraThread, &QThread::finished, 
            m_cameraWorker, &QObject::deleteLater);

    // When thread starts, initialize camera and detector
    connect(m_cameraThread, &QThread::started, this, [this]() {
        m_cameraWorker->initializeCamera();
        
        // ★ NEW: Load YOLO detector with paths from config.h
        m_cameraWorker->initializeDetector(
            QString::fromStdString(CFG_PATH),
            QString::fromStdString(WEIGHTS_PATH),
            QString::fromStdString(NAMES_PATH));
    });

    // Start the worker thread
    m_cameraThread->start();

    // ───────────────────────────────────────────────────────────────────────
    // Main timer for frame capture
    // ───────────────────────────────────────────────────────────────────────
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, m_cameraWorker, &CameraWorker::captureFrame);
    timer->start(33);  // ~30 FPS

    liveTimer = new QTimer(this);
    connect(liveTimer, &QTimer::timeout, this, [=]() {
        QDateTime now = QDateTime::currentDateTime();
        qint64 totalSecs = sessionStartTime.secsTo(now);
        QTime t(0, 0);
        t = t.addSecs(totalSecs);
        QString runningTime = t.toString("hh:mm:ss");
        app->report->setSessionData(sessionStartTime, now, runningTime, runningTime);
    });

    QFile file(":/stylesheets/home.qss");
    if (file.open(QFile::ReadOnly | QFile::Text)) {
        QTextStream stream(&file);
        this->setStyleSheet(stream.readAll());
        file.close();
    }

    dateTimeTimer = new QTimer(this);
    connect(dateTimeTimer, &QTimer::timeout, this, &Home::updateDateTime);
    dateTimeTimer->start(1000);
    updateDateTime();

    ui->btnStart->setText("▶  START");
    ui->btnStop->setText("■  STOP");
}

// ═════════════════════════════════════════════════════════════════════════════
// Destructor - Clean up worker thread
// ═════════════════════════════════════════════════════════════════════════════
Home::~Home()
{
    // ★ NEW: Stop capture and cleanup YOLO worker thread
    if (m_cameraWorker) {
        m_cameraWorker->stopCapture();
        m_cameraWorker->releaseDetector();
        m_cameraWorker->releaseCamera();
    }

    if (m_cameraThread) {
        m_cameraThread->quit();
        m_cameraThread->wait();
    }

    // ★ OLD: Removed direct camera access
    // if (cap.isOpened()) cap.release();

    delete ui;
}

// ═════════════════════════════════════════════════════════════════════════════
// on_btnStart_clicked - Start detection session
// ═════════════════════════════════════════════════════════════════════════════
void Home::on_btnStart_clicked()
{
    if (app->currentSessionId != -1) {
        qDebug() << "Session already running!";
        return;
    }

    sessionStartTime = QDateTime::currentDateTime();
    sessionEndTime = QDateTime();
    actualTimer.restart();

    // ★ NEW: Start frame capture from CameraWorker
    timer->start(33);  // ~30 FPS
    m_cameraWorker->startCapture();

    double temp = getCpuTemperature();

    emit createSessionRequested(
        app->currentUserId,
        sessionStartTime.date().toString("yyyy-MM-dd"),
        sessionStartTime.time().toString("hh:mm:ss"),
        temp);
    
    emit logRequested(app->currentUserId, "SESSION_STARTED", "INFO", 
                     "Inspection session started at " + sessionStartTime.toString("yyyy-MM-dd hh:mm:ss"));

    resetInspectionCounters();
    liveTimer->start(1000);
}

// ═════════════════════════════════════════════════════════════════════════════
// on_btnStop_clicked - Stop detection session
// ═════════════════════════════════════════════════════════════════════════════
void Home::on_btnStop_clicked()
{
    if (app->currentSessionId == -1) {
        qDebug() << "No active session to stop.";
        return;
    }

    liveTimer->stop();
    timer->stop();

    // ★ NEW: Stop worker capture
    m_cameraWorker->stopCapture();

    ui->cameraLabel->clear();
    ui->cameraLabel->setPixmap(
        QPixmap(":/images/camera.png")
            .scaled(ui->cameraLabel->size(),
                    Qt::KeepAspectRatio,
                    Qt::SmoothTransformation));

    sessionEndTime = QDateTime::currentDateTime();
    qint64 totalSeconds = sessionStartTime.secsTo(sessionEndTime);

    QTime t(0, 0);
    totalSessionTime = t.addSecs(totalSeconds).toString("hh:mm:ss");
    qint64 actualSecs = actualTimer.elapsed() / 1000;
    actualSessionTime = t.addSecs(actualSecs).toString("hh:mm:ss");

    int savedSessionId = app->currentSessionId;

    emit endSessionRequested(
        savedSessionId,
        sessionEndTime.time().toString("hh:mm:ss"),
        totalSeconds);

    emit insertAIResultRequested(
        savedSessionId,
        lastCategory.isEmpty() ? "General" : lastCategory,
        lastFoodName.isEmpty()  ? "Unknown" : lastFoodName,
        totalDetected,
        goodCount,
        badCount,
        static_cast<double>(getAvgConfGood()),
        static_cast<double>(getAvgConfBad()));
    
    emit logRequested(app->currentUserId, "SESSION_ENDED", "INFO",
                     "Inspection session ended at " + sessionEndTime.toString("yyyy-MM-dd hh:mm:ss") +
                     " | Total: " + QString::number(totalDetected) +
                     " | Good: " + QString::number(goodCount) +
                     " | Bad: " + QString::number(badCount));

    qDebug() << "AI summary save requested"
             << "| total:" << totalDetected
             << "| good:"  << goodCount
             << "| bad:"   << badCount;

    app->report->setSessionData(
        sessionStartTime, sessionEndTime,
        totalSessionTime, actualSessionTime);

    app->currentSessionId = -1;
}

// ═════════════════════════════════════════════════════════════════════════════
// ★ NEW: onDetectionResult - Handle YOLO detection results from worker thread
// ═════════════════════════════════════════════════════════════════════════════
void Home::onDetectionResult(const QImage &frame, const AIResult &result)
{
    if (frame.isNull()) return;

    // ─────────────────────────────────────────────────────────────────────
    // Stable-detection: count each item once per continuous presence
    // ─────────────────────────────────────────────────────────────────────
    QString newLabel = result.foodName.isEmpty() 
        ? "" 
        : (result.foodName + (result.isGood ? "_GOOD" : "_BAD"));

    if (newLabel.isEmpty()) {
        // No detection
        lastRawLabel = "";
        stableLabel = "";
    } else if (newLabel != lastRawLabel) {
        // New item entered ROI — restart stability timer
        lastRawLabel = newLabel;
        stableLabel = "";
        stableTimer.restart();
    } else if (stableTimer.elapsed() > STABLE_TIME_MS && 
               stableLabel.isEmpty() && !newLabel.isEmpty()) {
        // Stable long enough — count it once
        stableLabel = newLabel;
        lastFoodName = result.foodName;
        lastCategory = result.category;
        lastItemLabel = result.isGood ? "Good ✅" : "Bad ❌";

        totalDetected++;
        if (result.isGood) { 
            goodCount++; 
            sumConfGood += result.confidence; 
        } else { 
            badCount++; 
            sumConfBad += result.confidence; 
        }

        qDebug() << "Counted:" << lastFoodName
                 << "| good:" << result.isGood
                 << "| confidence:" << result.confidence
                 << "| total:" << totalDetected;
    }

    // ─────────────────────────────────────────────────────────────────────
    // Update UI labels with current detection
    // ─────────────────────────────────────────────────────────────────────
    ui->lblFoodName->setText("Food: " + 
        (result.foodName.isEmpty() ? "--" : result.foodName));
    ui->lblStatus->setText("Status: " + 
        (lastItemLabel.isEmpty() ? "--" : lastItemLabel));
    ui->lblConfidence->setText(
        QString("Confidence: %1%")
            .arg(QString::number(result.confidence * 100.0f, 'f', 1)));
    
    ui->lbltotal->setText("Total: " + QString::number(totalDetected));
    ui->lblGood->setText("✅ Good: " + QString::number(goodCount));
    ui->lblBad->setText("❌ Bad: " + QString::number(badCount));

    // Display frame on camera label
    ui->cameraLabel->setPixmap(
        QPixmap::fromImage(frame).scaled(
            ui->cameraLabel->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation));
}

// ═════════════════════════════════════════════════════════════════════════════
// ★ NEW: Worker Thread Signal Handlers
// ═════════════════════════════════════════════════════════════════════════════
void Home::onCameraInitialized(bool success)
{
    if (success) {
        qDebug() << "✅ Camera initialized successfully";
    } else {
        qDebug() << "❌ Camera initialization failed";
        QMessageBox::critical(this, "Error", "Failed to initialize camera");
    }
}

void Home::onDetectorInitialized(bool success)
{
    if (success) {
        qDebug() << "✅ YOLO detector initialized successfully";
    } else {
        qDebug() << "❌ YOLO detector initialization failed";
        QMessageBox::critical(this, "Error", "Failed to initialize YOLO detector");
    }
}

void Home::onCameraError(const QString &error)
{
    qDebug() << "❌ Camera Error:" << error;
    // Optionally show warning
    // QMessageBox::warning(this, "Camera Error", error);
}

// ═════════════════════════════════════════════════════════════════════════════
// ★ REMOVED: Old updateFrame() method
// ────────────────────────────────────────────────────────────────────────────
// The old updateFrame() that directly accessed VideoCapture has been replaced
// by onDetectionResult() which receives results from CameraWorker thread.
// This eliminates frame capture from the GUI thread.
// ═════════════════════════════════════════════════════════════════════════════

// ═════════════════════════════════════════════════════════════════════════════
// Other methods (unchanged from original)
// ═════════════════════════════════════════════════════════════════════════════

void Home::updateDateTime()
{
    ui->lblDateTime->setText(
        QDateTime::currentDateTime().toString("dddd, dd MMMM yyyy | hh:mm:ss AP"));
}

void Home::handleLogout()
{
    on_btnStop_clicked();
    resetInspectionCounters();
}

void Home::handleSessionCreated(int sessionId)
{
    app->currentSessionId = sessionId;
    qDebug() << "Session created by worker thread, ID:" << sessionId;
    
    if (sessionId > 0) {
        emit logRequested(app->currentUserId, "SESSION_CREATED", "SUCCESS",
                         "Session created with ID: " + QString::number(sessionId));
    }
}

void Home::handleSessionEnded(bool success)
{
    qDebug() << "Session ended by worker thread. Success:" << success;
    
    if (success) {
        emit logRequested(app->currentUserId, "SESSION_SAVE", "SUCCESS",
                         "Session data saved successfully");
    } else {
        emit logRequested(app->currentUserId, "SESSION_SAVE", "ERROR",
                         "Failed to save session data");
    }
}

void Home::handleAIResultInserted(bool success)
{
    qDebug() << "AI result inserted by worker thread. Success:" << success;
    
    if (success) {
        emit logRequested(app->currentUserId, "AI_RESULT_SAVE", "SUCCESS",
                         "AI inspection results saved successfully");
    } else {
        emit logRequested(app->currentUserId, "AI_RESULT_SAVE", "ERROR",
                         "Failed to save AI results");
    }
}

void Home::on_reportButton_clicked()
{
    emit openReport(sessionStartTime, sessionEndTime,
                    totalSessionTime, actualSessionTime);
}

void Home::on_btnClose_clicked()   { emit close(); }
void Home::on_backButton_clicked() { emit goBackHome(); }

void Home::saveCapture(const cv::Mat &roi, const AIResult &result)
{
    QString ts = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss_zzz");
    QString label = result.isGood ? "good" : "bad";
    QString dir = createFolder("raw/" + label);
    cv::imwrite((dir + "/raw_" + ts + ".jpg").toStdString(), roi);
    cleanupOldImages(dir, MAX_IMAGES);
}

QString Home::createFolder(const QString &type)
{
    QString base =
        QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)
        + "/Food_Inspection_Data/" + type + "/"
        + QDate::currentDate().toString("yyyy-MM-dd");
    QDir().mkpath(base);
    return base;
}

void Home::cleanupOldImages(const QString &folderPath, int maxImages)
{
    QDir dir(folderPath);
    if (!dir.exists()) return;
    QFileInfoList files = dir.entryInfoList(
        QStringList() << "*.jpg" << "*.png",
        QDir::Files, QDir::Time | QDir::Reversed);
    int extra = files.size() - maxImages;
    for (int i = 0; i < extra; ++i)
        QFile::remove(files[i].absoluteFilePath());
}

double Home::getCpuTemperature()
{
    QFile file("/sys/class/thermal/thermal_zone0/temp");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) return -1;
    QTextStream in(&file);
    QString line = in.readLine();
    file.close();
    bool ok;
    double temp = line.toDouble(&ok);
    return ok ? temp / 1000.0 : -1;
}

void Home::resetInspectionCounters()
{
    totalDetected = 0;  goodCount = 0;  badCount = 0;
    sumConfGood = 0.0f; sumConfBad = 0.0f;
    lastFoodName = "--"; lastCategory = "--"; lastItemLabel = "--";
    lastRawLabel = "";   stableLabel  = "";

    ui->lbltotal->setText("Total: 0");
    ui->lblGood->setText("✅ Good: 0");
    ui->lblBad->setText("❌ Bad: 0");
    ui->lblFoodName->setText("Food: --");
    ui->lblStatus->setText("Status: --");
    ui->lblConfidence->setText("Confidence: --");
}
