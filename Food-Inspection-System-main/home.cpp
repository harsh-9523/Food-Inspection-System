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
#include "config.h"  // ★ NEW: For YOLO paths

Home::Home(ApplicationManager *appManager, QWidget *parent)
    : QWidget(parent),
      ui(new Ui::Home),
      app(appManager),
      m_cameraReady(false)  // ★ Initialize camera ready flag to false
{
    ui->setupUi(this);

    // ───────────────────────────────────────────────────────────────────────
    // ★ NEW: Initialize CameraWorker with YOLO Detection on separate thread
    // ───────────────────────────────────────────────────────────────────────
    m_cameraThread = new QThread(this);
    m_cameraWorker = new CameraWorker();
    m_cameraWorker->moveToThread(m_cameraThread);

    // Connect initialization signals
    connect(m_cameraWorker, &CameraWorker::cameraInitialized,
            this, &Home::onCameraInitialized, Qt::DirectConnection);  // ★ DirectConnection for immediate handling
    connect(m_cameraWorker, &CameraWorker::detectorInitialized,
            this, &Home::onDetectorInitialized);
    connect(m_cameraWorker, &CameraWorker::cameraError,
            this, &Home::onCameraError);

    // ★ CRITICAL: Connect detection result signal (thread-safe)
    connect(m_cameraWorker, &CameraWorker::detectionResult,
            this, &Home::onDetectionResult,
            Qt::QueuedConnection);

    // ★ CRITICAL: Initialize camera in worker thread (via signal → queued connection)
    connect(m_cameraThread, &QThread::started, m_cameraWorker, &CameraWorker::initializeCamera);
    
    // ★ CRITICAL: Initialize detector after camera is ready  
    // Use a custom workaround or make sure detector init only happens after camera ready
    connect(m_cameraThread, &QThread::started, this, [this]() {
        // Delay detector init slightly to ensure camera is ready
        QTimer::singleShot(100, [this]() {
            m_cameraWorker->initializeDetector(
                QString::fromStdString(CFG_PATH),
                QString::fromStdString(WEIGHTS_PATH),
                QString::fromStdString(NAMES_PATH));
            
            // ★ Initialize ResNet classifier after detector
            m_cameraWorker->initializeResnet(
                QString::fromStdString(RESNET_MODEL_PATH));
        });
    }, Qt::QueuedConnection);

    m_cameraThread->start();

    // ★ NOTE: Timer is now managed internally by CameraWorker::startCapture()
    // Do NOT create separate timer here - it causes duplicate frame processing

    liveTimer = new QTimer(this);
    connect(liveTimer, &QTimer::timeout, this, [=]()
    {
        QDateTime now       = QDateTime::currentDateTime();
        qint64    totalSecs = sessionStartTime.secsTo(now);
        QTime t(0, 0);
        t = t.addSecs(totalSecs);
        QString runningTime = t.toString("hh:mm:ss");
        app->report->setSessionData(sessionStartTime, now, runningTime, runningTime);
    });

    QFile file(":/stylesheets/home.qss");
    if (file.open(QFile::ReadOnly | QFile::Text))
    {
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

Home::~Home()
{
    // ★ Cleanup worker thread and YOLO resources
    if (m_cameraThread && m_cameraWorker) {
        // Stop capture and release resources in worker thread
        QMetaObject::invokeMethod(m_cameraWorker, "stopCapture", Qt::BlockingQueuedConnection);
        QMetaObject::invokeMethod(m_cameraWorker, "releaseDetector", Qt::BlockingQueuedConnection);
        QMetaObject::invokeMethod(m_cameraWorker, "releaseCamera", Qt::BlockingQueuedConnection);
        
        // Shutdown worker thread
        m_cameraThread->quit();
        m_cameraThread->wait();
    }

    delete ui;
}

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
    
    // Log successful session creation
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

// ─────────────────────────────────────────────────────────────────────────────
// START - Start detection session
// ─────────────────────────────────────────────────────────────────────────────
void Home::on_btnStart_clicked()
{
    if (app->currentSessionId != -1)
    {
        qDebug() << "Session already running!";
        return;
    }

    // ★ Check if camera is ready before starting
    if (!m_cameraReady) {
        qDebug() << "❌ Camera not ready. Please wait for initialization.";
        qDebug() << "   Camera ready status: " << m_cameraReady;
        QMessageBox::warning(this, "Camera Not Ready", 
            "Camera is still initializing. Please wait a moment and try again.");
        return;
    }

    qDebug() << "✅ Camera ready - Starting capture session...";
    sessionStartTime = QDateTime::currentDateTime();
    sessionEndTime   = QDateTime();
    actualTimer.restart();

    // ★ CRITICAL: Start capture in worker thread (via signal → queued connection)
    // NOTE: Timer is managed internally by CameraWorker::startCapture()
    QMetaObject::invokeMethod(m_cameraWorker, "startCapture", Qt::QueuedConnection);

    double temp = getCpuTemperature();

    // Request session creation in worker thread
    emit createSessionRequested(
        app->currentUserId,
        sessionStartTime.date().toString("yyyy-MM-dd"),
        sessionStartTime.time().toString("hh:mm:ss"),
        temp);
    
    // Log session started
    emit logRequested(app->currentUserId, "SESSION_STARTED", "INFO", 
                     "Inspection session started at " + sessionStartTime.toString("yyyy-MM-dd hh:mm:ss"));

    resetInspectionCounters();
    liveTimer->start(1000);
}

// ─────────────────────────────────────────────────────────────────────────────
// STOP — Stop detection and save session
// ─────────────────────────────────────────────────────────────────────────────
void Home::on_btnStop_clicked()
{
    if (app->currentSessionId == -1)
    {
        qDebug() << "No active session to stop.";
        return;
    }

    liveTimer->stop();
    
    // ★ CRITICAL: Stop capture in worker thread (via signal → queued connection)
    QMetaObject::invokeMethod(m_cameraWorker, "stopCapture", Qt::QueuedConnection);

    ui->cameraLabel->clear();
    ui->cameraLabel->setPixmap(
        QPixmap(":/images/camera.png")
            .scaled(ui->cameraLabel->size(),
                    Qt::KeepAspectRatio,
                    Qt::SmoothTransformation));

    // ── Times ────────────────────────────────────────────────────────────
    sessionEndTime      = QDateTime::currentDateTime();
    qint64 totalSeconds = sessionStartTime.secsTo(sessionEndTime);

    QTime t(0, 0);
    totalSessionTime  = t.addSecs(totalSeconds).toString("hh:mm:ss");
    qint64 actualSecs = actualTimer.elapsed() / 1000;
    actualSessionTime = t.addSecs(actualSecs).toString("hh:mm:ss");

    // Keep local copy before reset
    int savedSessionId = app->currentSessionId;

    // ── Request end session in worker thread ───────────────────────────────
    emit endSessionRequested(
        savedSessionId,
        sessionEndTime.time().toString("hh:mm:ss"),
        totalSeconds);

    // ── Request AI result insert in worker thread ──────────────────────────
    emit insertAIResultRequested(
        savedSessionId,
        lastCategory.isEmpty() ? "General" : lastCategory,
        lastFoodName.isEmpty()  ? "Unknown" : lastFoodName,
        totalDetected,
        goodCount,
        badCount,
        static_cast<double>(getAvgConfGood()),
        static_cast<double>(getAvgConfBad()));
    
    // Log session ended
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

// ─────────────────────────────────────────────────────────────────────────────
// ★ NEW: onDetectionResult - Handle YOLO detection from worker thread
// ─────────────────────────────────────────────────────────────────────────────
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
    } else if (stableTimer.elapsed() > STABLE_TIME_MS && stableLabel.isEmpty() && !newLabel.isEmpty()) {
        // Stable long enough — count it once
        stableLabel = newLabel;
        lastFoodName = result.foodName;
        lastCategory = result.category;
        
        // ★ UPDATED: Add confidence threshold for better predictions
        bool isGoodQuality = false;
        if (result.probGood > RESNET_CONFIDENCE_THRESHOLD) {
            isGoodQuality = true;
            lastItemLabel = "Good ✅";
        } else if (result.probBad > RESNET_CONFIDENCE_THRESHOLD) {
            isGoodQuality = false;
            lastItemLabel = "Bad ❌";
        } else {
            // Low confidence - uncertain result
            lastItemLabel = "Uncertain ⚠️";
            qDebug() << "⚠️ Low confidence prediction (threshold:" << RESNET_CONFIDENCE_THRESHOLD 
                    << ") - ignoring";
        }

        totalDetected++;
        if (isGoodQuality) { 
            goodCount++; 
            sumConfGood += result.probGood; 
        } else { 
            badCount++; 
            sumConfBad += result.probBad; 
        }

        qDebug() << "✅ Counted:" << lastFoodName
                 << "| Good%:" << QString::number(result.probGood * 100, 'f', 1)
                 << "| Bad%:" << QString::number(result.probBad * 100, 'f', 1)
                 << "| Label:" << lastItemLabel
                 << "| total:" << totalDetected;
    } else if (!stableLabel.isEmpty() && newLabel == stableLabel) {
        // Object is still present and already classified — keep previous classification
        // Do not reclassify or change label
        // Optionally, update UI with previous classification
        lastItemLabel = (stableLabel.contains("_GOOD")) ? "Good ✅" : "Bad ❌";
    }

    // ─────────────────────────────────────────────────────────────────────
    // Update UI labels with current detection
    // ─────────────────────────────────────────────────────────────────────
    ui->lblFoodName->setText("Food: " + 
        (result.foodName.isEmpty() ? "--" : result.foodName));
    ui->lblStatus->setText("Status: " + 
        (lastItemLabel.isEmpty() ? "--" : lastItemLabel));
    
    // ★ IMPROVED: Show confidence with quality assessment
    QString confText = QString("Good: %1% | Bad: %2%")
        .arg(QString::number(result.probGood * 100.0f, 'f', 1))
        .arg(QString::number(result.probBad * 100.0f, 'f', 1));
    
    ui->lblConfidence->setText("Confidence: " + confText);
    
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

// ─────────────────────────────────────────────────────────────────────────────
// ★ NEW: Worker Thread Signal Handlers
// ─────────────────────────────────────────────────────────────────────────────
void Home::onCameraInitialized(bool success)
{
    m_cameraReady = success;
    if (success) {
        qDebug() << "✅ Camera initialized successfully - Ready to START";
        ui->lblStatus->setText("Status: Camera Ready ✅");
    } else {
        qDebug() << "❌ Camera initialization failed - device may not be available";
        QMessageBox::warning(this, "Camera Error", 
            "Failed to initialize camera. Check if:\n"
            "- Camera device is connected\n"
            "- /dev/video0 exists\n"
            "- User has camera permissions");
    }
}

void Home::onDetectorInitialized(bool success)
{
    if (success) {
        qDebug() << "✅ YOLO detector initialized successfully";
    } else {
        qDebug() << "❌ YOLO detector initialization failed";
        QMessageBox::warning(this, "YOLO Error", "Failed to initialize YOLO detector. Check model paths in config.h");
    }
}

void Home::onCameraError(const QString &error)
{
    qDebug() << "❌ Camera Error:" << error;
}

void Home::saveCapture(const cv::Mat &roi, const AIResult &result)
{
    QString ts    = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss_zzz");
    QString label = result.isGood ? "good" : "bad";
    QString dir   = createFolder("raw/" + label);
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
