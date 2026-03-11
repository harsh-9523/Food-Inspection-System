# YOLO Integration Guide for CameraWorker

## Overview
This guide explains how to integrate YOLO detection into your Food Inspection System using the enhanced CameraWorker with thread-safe signals and slots.

---

## Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                    Home UI (Main Thread)                    │
│  - Displays frames and detection results                    │
│  - Updates counters and labels                              │
│  - Manages stable detection timing                          │
└────────────┬────────────────────────────────────────────────┘
             │ connect slots to signals
             │
┌────────────▼────────────────────────────────────────────────┐
│              CameraWorker (Worker Thread)                   │
│  - Captures frames from camera                              │
│  - Runs YOLO detection                                      │
│  - Converts Detection → AIResult                            │
│  - Emits signals: detectionResult(QImage, AIResult)         │
└─────────────────────────────────────────────────────────────┘
```

---

## Step 1: Update .pro File

Make sure your `.pro` file includes:

```qmake
QT += core gui concurrent

CONFIG += c++17

# YOLO & OpenCV
INCLUDEPATH += /usr/local/include/opencv4 \
               /opt/opencv/opencv/include

LIBS += -L/usr/local/lib \
        -lopencv_core \
        -lopencv_imgproc \
        -lopencv_highgui \
        -lopencv_imgcodecs \
        -lopencv_dnn \
        -lopencv_videoio

# Or use pkg-config
CONFIG += link_pkgconfig
PKGCONFIG += opencv4

HEADERS += \
    cameraworker.h \
    yolo_detector.h \
    config.h \
    image_saver.h \
    ...

SOURCES += \
    cameraworker.cpp \
    yolo_detector.cpp \
    image_saver.cpp \
    ...
```

---

## Step 2: Update Home.h

Add CameraWorker integration to Home class:

```cpp
#ifndef HOME_H
#define HOME_H

#include <QWidget>
#include <QThread>
#include "cameraworker.h"  // ADD THIS

// ... existing includes ...

class Home : public QWidget
{
    Q_OBJECT

public:
    explicit Home(ApplicationManager *appManager, QWidget *parent = nullptr);
    ~Home();

private:
    // ... existing members ...
    
    // ──── YOLO Detection (NEW) ────
    CameraWorker *m_cameraWorker = nullptr;
    QThread *m_cameraThread = nullptr;

private slots:
    // ──── Camera Worker Slots (NEW) ────
    void onDetectionResult(const QImage &frame, const AIResult &result);
    void onCameraError(const QString &error);
    void onCameraInitialized(bool success);
    void onDetectorInitialized(bool success);
};

#endif // HOME_H
```

---

## Step 3: Update Home.cpp Constructor

Initialize CameraWorker with YOLO detector:

```cpp
Home::Home(ApplicationManager *appManager, QWidget *parent)
    : QWidget(parent),
      ui(new Ui::Home),
      app(appManager)
{
    ui->setupUi(this);

    // ... existing UI setup ...

    // ──── Initialize YOLO Detection (NEW) ────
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
    connect(m_cameraWorker, &CameraWorker::detectionResult,
            this, &Home::onDetectionResult,
            Qt::QueuedConnection);  // Queued = thread-safe

    // Connect timer to worker
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, m_cameraWorker, &CameraWorker::captureFrame);

    // Start worker thread
    connect(m_cameraThread, &QThread::started, this, [this]() {
        m_cameraWorker->initializeCamera();
        
        // Load YOLO detector with paths from config.h
        m_cameraWorker->initializeDetector(
            QString::fromStdString(CFG_PATH),
            QString::fromStdString(WEIGHTS_PATH),
            QString::fromStdString(NAMES_PATH));
    });

    m_cameraThread->start();

    // ... rest of existing setup ...
}
```

---

## Step 4: Update Home.cpp Destructor

```cpp
Home::~Home()
{
    // Stop capture and cleanup YOLO worker
    if (m_cameraWorker) {
        m_cameraWorker->stopCapture();
        m_cameraWorker->releaseDetector();
        m_cameraWorker->releaseCamera();
    }

    if (m_cameraThread) {
        m_cameraThread->quit();
        m_cameraThread->wait();
    }

    // Remove direct camera access
    // if (cap.isOpened()) cap.release();

    delete ui;
}
```

---

## Step 5: Update on_btnStart_clicked()

```cpp
void Home::on_btnStart_clicked()
{
    if (app->currentSessionId != -1) {
        qDebug() << "Session already running!";
        return;
    }

    sessionStartTime = QDateTime::currentDateTime();
    sessionEndTime = QDateTime();
    actualTimer.restart();

    // Start frame capture from worker thread
    timer->start(33);  // ~30 FPS
    m_cameraWorker->startCapture();  // ADD THIS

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
```

---

## Step 6: Update on_btnStop_clicked()

```cpp
void Home::on_btnStop_clicked()
{
    if (app->currentSessionId == -1) {
        qDebug() << "No active session to stop.";
        return;
    }

    liveTimer->stop();
    timer->stop();
    
    // Stop worker capture (NEW)
    m_cameraWorker->stopCapture();

    ui->cameraLabel->clear();
    ui->cameraLabel->setPixmap(
        QPixmap(":/images/camera.png")
            .scaled(ui->cameraLabel->size(),
                    Qt::KeepAspectRatio,
                    Qt::SmoothTransformation));

    // ... rest of existing stop logic ...
}
```

---

## Step 7: New Slot - onDetectionResult()

Replace the old `updateFrame()` with this new slot connected to CameraWorker:

```cpp
void Home::onDetectionResult(const QImage &frame, const AIResult &result)
{
    if (frame.isNull()) return;

    // ─────────────────────────────────────────────────────────
    // Stable-detection: count each item once per continuous presence
    // ─────────────────────────────────────────────────────────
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
                 << "| total:" << totalDetected;
    }

    // ─────────────────────────────────────────────────────────
    // Update UI labels with current detection
    // ─────────────────────────────────────────────────────────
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
```

---

## Step 8: Additional Slots (NEW)

```cpp
void Home::onCameraInitialized(bool success)
{
    if (success) {
        qDebug() << "Camera initialized successfully in Home";
    } else {
        qDebug() << "Camera initialization failed in Home";
        QMessageBox::critical(this, "Error", "Failed to initialize camera");
    }
}

void Home::onDetectorInitialized(bool success)
{
    if (success) {
        qDebug() << "YOLO detector initialized successfully in Home";
    } else {
        qDebug() << "YOLO detector initialization failed in Home";
        QMessageBox::critical(this, "Error", "Failed to initialize YOLO detector");
    }
}

void Home::onCameraError(const QString &error)
{
    qDebug() << "Camera Worker Error:" << error;
    QMessageBox::warning(this, "Camera Error", error);
}
```

---

## Step 9: Remove/Replace Old Code

Remove the old direct camera access code from Home:

**DELETE OR COMMENT OUT in Home.h:**
```cpp
// cv::VideoCapture cap;  // ← REMOVE (now in CameraWorker)
```

**DELETE from Home.cpp:**
```cpp
// AIResult Home::runInference(const cv::Mat &roiFrame)  ← REMOVE
// This logic is now in CameraWorker::convertDetectionToAIResult()
```

**DELETE or modify updateFrame():**
```cpp
// void Home::updateFrame()  ← REPLACE with onDetectionResult()
```

---

## Step 10: Thread Safety Checklist

✅ **Signal Emission** (CameraWorker thread → Main thread):
```cpp
emit detectionResult(qimgCopy, result);  // Qt::QueuedConnection
```

✅ **Slot Connection** (Main thread receives):
```cpp
connect(m_cameraWorker, &CameraWorker::detectionResult,
        this, &Home::onDetectionResult,
        Qt::QueuedConnection);  // Explicit queue for clarity
```

✅ **No Direct QImage Usage** (QImage copied in worker thread):
```cpp
QImage qimgCopy = qimg.copy();  // Deep copy, safe across threads
```

✅ **No Direct cv::Mat Across Threads**:
```cpp
// Convert to QImage in worker thread before emitting
```

---

## Step 11: Compile and Test

1. **Update .pro file** with YOLO paths
2. **Build project:**
   ```bash
   qmake
   make clean && make
   ```

3. **Test camera initialization:**
   - Check that CameraWorker thread starts
   - Verify YOLO detector loads without errors

4. **Test detection:**
   - Click START to begin capture
   - Verify frames display on UI
   - Check console for detection logs
   - Verify counters increment

---

## Troubleshooting

### Issue: "YOLO detector not initialized"
**Solution:** Ensure config.h paths are correct:
```cpp
const std::string CFG_PATH = "/path/to/yolov4-mydata.cfg";
const std::string WEIGHTS_PATH = "/path/to/yolov4-mydata_best(3).weights";
const std::string NAMES_PATH = "/path/to/obj.names";
```

### Issue: "Camera not opened"
**Solution:** Ensure camera device is available:
```bash
ls -la /dev/video*
```

### Issue: "Signals not received in Home"
**Solution:** Verify connection uses `Qt::QueuedConnection`:
```cpp
connect(m_cameraWorker, &CameraWorker::detectionResult,
        this, &Home::onDetectionResult,
        Qt::QueuedConnection);
```

### Issue: Memory crashes after Stop
**Solution:** Ensure proper thread cleanup in destructor.

---

## Example Full Integration (Minimal Change)

If you want minimal changes to existing code:

1. Keep old camera in Home for now
2. Add CameraWorker as optional parallel detector:
```cpp
// Optional: use CameraWorker for detection only
if (m_detectorReady) {
    // Use CameraWorker results
} else {
    // Fallback to old brightness-based runInference()
}
```

---

## API Reference

### CameraWorker Signals
- `detectionResult(QImage frame, AIResult result)` - New detection
- `frameCaptured(QImage frame)` - Raw frame only
- `cameraInitialized(bool)` - Camera ready
- `detectorInitialized(bool)` - YOLO ready
- `cameraError(QString)` - Error occurred

### CameraWorker Slots
- `initializeCamera()` - Open camera device
- `initializeDetector(cfgPath, weightsPath, namesPath)` - Load YOLO
- `captureFrame()` - Capture and detect (call repeatedly)
- `startCapture()` - Start auto-capture timer
- `stopCapture()` - Stop capture timer
- `releaseCamera()` - Close camera
- `releaseDetector()` - Unload YOLO

### AIResult Struct
```cpp
struct AIResult {
    QString foodName;      // e.g., "Apple"
    QString category;      // e.g., "Fruit"
    bool isGood;          // Good vs Bad
    float confidence;     // 0.0-1.0
};
```

---

## Next Steps

1. ✅ Copy this integration guide to your project
2. ✅ Update Home.h and Home.cpp following steps 2-8
3. ✅ Update .pro file (step 1)
4. ✅ Compile and test
5. Optional: Add quality detection logic (currently: confidence > 0.7 = Good)
6. Optional: Enhance category mapping in `convertDetectionToAIResult()`

---

**Status:** Ready for integration
**Last Updated:** 2024
**Contact:** AI Team Integration
