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
#include "cameraworker.h"

namespace Ui {
class Home;
}

class ApplicationManager;
class DatabaseWorker;
class CameraWorker;

// ─────────────────────────────────────────────────────────────────────────────
// Struct to hold one AI inference result for a single detected item
// ─────────────────────────────────────────────────────────────────────────────
//struct AIResult {
//    QString foodName;       // e.g. "Apple", "Banana", "Bread"
//    QString category;       // e.g. "Fruit", "Vegetable", "Bakery"
//    bool    isGood;         // true = Good, false = Bad
//    float   confidence;     // 0.0 – 1.0
//};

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
    
    // ★ NEW: YOLO CameraWorker slots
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
    // ★ REMOVED: Timer now managed by CameraWorker internally
    // QTimer   *timer;
    QTimer   *dateTimeTimer;
    ApplicationManager *app;
    DatabaseWorker *m_dbWorker = nullptr;

    // ★ NEW: YOLO CameraWorker (replaces cv::VideoCapture cap)
    CameraWorker *m_cameraWorker = nullptr;
    QThread *m_cameraThread = nullptr;
    bool m_cameraReady = false;  // Track if camera initialized successfully

    // ── Image retention helpers ─────────────────────────────────────────────
    QString createFolder(const QString &type);
    void    cleanupOldImages(const QString &folderPath, int maxImages);
    static const int MAX_IMAGES = 10;

    // ── AI Inspection counters ──────────────────────────────────────────────
    int   totalDetected = 0;
    int   goodCount     = 0;
    int   badCount      = 0;
    float sumConfGood   = 0.0f;
    float sumConfBad    = 0.0f;

    QString lastFoodName  = "--";
    QString lastCategory  = "--";
    QString lastItemLabel = "--";   // "Good" / "Bad"

    // Stable-detection state (prevents double-counting same item)
    QString       lastRawLabel   = "";   // label from last frame
    QString       stableLabel    = "";   // confirmed stable label
    QElapsedTimer stableTimer;
    const int     STABLE_TIME_MS = 600; // ms before counting

    // ── Reset helper ────────────────────────────────────────────────────────
    void resetInspectionCounters();

    // ── Save captured frame ─────────────────────────────────────────────────
    void saveCapture(const cv::Mat &roi, const AIResult &result);
};

#endif // HOME_H
