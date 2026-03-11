# YOLO Integration - Troubleshooting & Q&A

## FAQ

### Q1: What's the difference between the old and new integration?
**Old (Dummy):**
- Uses brightness-based detection in `runInference()` on GUI thread
- Blocks UI during frame capture
- No actual AI model

**New (YOLO):**
- Uses YOLODetector on separate worker thread
- Non-blocking UI updates via signals/slots
- Full CNN-based object detection
- Thread-safe communication

---

### Q2: How do signals ensure thread safety?
When `onDetectionResult()` is connected with `Qt::QueuedConnection`:
1. Signal emitted from worker thread
2. Qt event loop queues the signal
3. Signal delivered to main thread
4. Slot executes in main thread
5. UI widgets updated safely

```cpp
connect(m_cameraWorker, &CameraWorker::detectionResult,
        this, &Home::onDetectionResult,
        Qt::QueuedConnection);  // ← This guarantees safety
```

---

### Q3: Why use QImage instead of cv::Mat across threads?
- **cv::Mat**: Raw pointer to OpenCV heap memory → **NOT THREAD SAFE**
- **QImage**: Qt-managed memory with reference counting → **THREAD SAFE**

Always convert in worker thread before emitting:
```cpp
cv::Mat rgbFrame;
cv::cvtColor(frame, rgbFrame, cv::COLOR_BGR2RGB);
QImage qimg(...);
QImage qimgCopy = qimg.copy();  // Deep copy
emit detectionResult(qimgCopy, result);  // Safe!
```

---

### Q4: What if YOLO detection is slow?
Detection time depends on:
- Model size (YOLOv4 vs YOLOv3 vs YOLOv7)
- Hardware (CPU/GPU)
- Frame resolution

**Solutions:**
1. Reduce frame resolution in CameraWorker:
```cpp
m_cap.set(cv::CAP_PROP_FRAME_WIDTH, 416);   // Smaller input
m_cap.set(cv::CAP_PROP_FRAME_HEIGHT, 416);
```

2. Use lower confidence threshold in config.h:
```cpp
const float CONF_THRESHOLD = 0.3;  // More detections
```

3. Run on GPU (if available):
```cpp
net.setPreferableBackend(cv::dnn::DNN_BACKEND_CUDA);
net.setPreferableTarget(cv::dnn::DNN_TARGET_CUDA);
```

4. Skip frames:
```cpp
timer->start(66);  // Process every 2nd frame (15 FPS instead of 30)
```

---

## Common Issues & Solutions

### Issue 1: "Cannot open camera device"
**Cause:** Camera not available or already in use

**Solutions:**
```bash
# Check available cameras
ls -la /dev/video*

# Kill any conflicting processes
pkill -f camerad
pkill -f gst-launch

# Check permissions
sudo usermod -a -G video $USER
```

**Code fix:**
```cpp
if (!m_cap.open(0)) {
    m_cap.open("/dev/video0");  // Try explicit path
}
```

---

### Issue 2: "Failed to load YOLO model"
**Cause:** Incorrect file paths in config.h

**Solutions:**
```cpp
const std::string CFG_PATH = "/home/user/models/yolov4.cfg";
const std::string WEIGHTS_PATH = "/home/user/models/yolov4.weights";
const std::string NAMES_PATH = "/home/user/models/coco.names";

// Verify paths exist:
// - Check: ls -la /path/to/file
// - File size: yolov4.weights should be ~200-250MB
// - File size: yolov4.cfg should be ~50-100KB
```

**Compilation fix:**
If paths have spaces, escape them:
```cpp
const std::string CFG_PATH = "/home/my user/models/yolov4.cfg";  // Wrong!
const std::string CFG_PATH = "/home/my\\ user/models/yolov4.cfg"; // Or use raw string
```

---

### Issue 3: "No detections returned"
**Cause:** Confidence threshold too high

**Solutions:**
1. Lower threshold in config.h:
```cpp
const float CONF_THRESHOLD = 0.3;  // Down from 0.5
```

2. Check if food is in training set:
```cpp
// obj.names should contain:
// Apple
// Banana
// Potato
// Cabbage
// Corn
```

3. Test detection standalone:
```cpp
YoloDetector detector(CFG_PATH, WEIGHTS_PATH, NAMES_PATH);
std::vector<Detection> dets = detector.detect(frame);
qDebug() << "Detections:" << dets.size();
for (auto& d : dets)
    qDebug() << QString::fromStdString(d.label) << d.confidence;
```

---

### Issue 4: "Memory leak or crash on Stop"
**Cause:** Worker thread not properly cleaned up

**Solutions:**
1. Ensure destructor properly quits thread:
```cpp
Home::~Home() {
    if (m_cameraWorker) {
        m_cameraWorker->stopCapture();      // Stop timer
        m_cameraWorker->releaseDetector();  // Free YOLO
        m_cameraWorker->releaseCamera();    // Close camera
    }
    if (m_cameraThread) {
        m_cameraThread->quit();  // Queue exit event
        m_cameraThread->wait();  // Wait for thread to finish
    }
}
```

2. Add safety flag:
```cpp
bool m_threadRunning = false;

void startWorker() {
    if (!m_threadRunning) {
        m_threadRunning = true;
        m_cameraThread->start();
    }
}

void stopWorker() {
    if (m_threadRunning) {
        m_cameraThread->quit();
        m_cameraThread->wait();
        m_threadRunning = false;
    }
}
```

---

### Issue 5: "UI Updates freeze/lag"
**Cause:** Heavy processing on main thread

**Solutions:**
1. Verify signal connection type:
```cpp
// Check that ALL connections use QueuedConnection:
connect(m_cameraWorker, &CameraWorker::detectionResult,
        this, &Home::onDetectionResult,
        Qt::QueuedConnection);  // ← MUST use this
```

2. Reduce UI update frequency:
```cpp
// Only update every Nth frame
static int frameCount = 0;
if (++frameCount % 3 == 0) {
    ui->cameraLabel->setPixmap(...);
}
```

3. Compress image display:
```cpp
QPixmap pixmap = QPixmap::fromImage(frame)
    .scaled(ui->cameraLabel->size() * 0.8,  // Smaller size
            Qt::KeepAspectRatio,
            Qt::FastTransformation);  // Faster scaling
ui->cameraLabel->setPixmap(pixmap);
```

---

### Issue 6: "Segmentation fault on exit"
**Cause:** Signals/slots called after object deletion

**Solutions:**
1. Disconnect all signals:
```cpp
Home::~Home() {
    disconnect(m_cameraWorker, nullptr, this, nullptr);  // Disconnect all
    if (m_cameraThread) {
        m_cameraThread->quit();
        m_cameraThread->wait();
    }
}
```

2. Use smart pointers:
```cpp
std::unique_ptr<CameraWorker> m_cameraWorker;  // Auto cleanup

// In destructor - not needed, auto-cleanup
// ~Home() { m_cameraWorker.reset(); }  // Optional
```

3. Check for null pointers:
```cpp
void Home::onDetectionResult(const QImage &frame, const AIResult &result) {
    if (!ui || !ui->cameraLabel) return;  // Guard
    // ... rest of method
}
```

---

## Performance Tuning

### Benchmark Typical Performance
```
Frame Resolution: 640x480
YOLO Model: YOLOv4
Hardware: CPU (Intel i5)

Expected:
- Detection time: 400-600ms per frame
- FPS: 2-3 with full detection
- Memory: 300-500MB

GPU (NVIDIA):
- Detection time: 50-100ms per frame
- FPS: 10-20 with full detection
```

### Optimization Checklist
- [ ] Use GPU acceleration if available
- [ ] Reduce input resolution to 416x416
- [ ] Use YOLOv3-tiny instead of YOLOv4
- [ ] Process alternating frames (skip frames)
- [ ] Reduce confidence threshold
- [ ] Cache YOLO network (don't reload each session)

---

## Debug Mode

### Enable Verbose Logging
```cpp
// In cameraworker.cpp
void CameraWorker::captureFrame() {
    // ... capture code ...
    qDebug() << "Frame:" << m_frameCount
             << "| Detections:" << detections.size()
             << "| Time:" << m_detectionTime << "ms";
}
```

### Performance Profiling
```cpp
#include <QElapsedTimer>

QElapsedTimer timer;
timer.start();

std::vector<Detection> detections = m_detector->detect(frame);

qint64 elapsed = timer.elapsed();
qDebug() << "Detection took" << elapsed << "ms";
```

### Thread Monitoring
```cpp
qDebug() << "CameraWorker thread:" << QThread::currentThread();
qDebug() << "Home thread:" << QThread::currentThread();
// Should be different threads!
```

---

## Validation Checklist

✅ **Pre-Integration:**
- [ ] YOLO files copied (config.h, yolo_detector.h/cpp, image_saver.h/cpp)
- [ ] Paths in config.h verified
- [ ] .pro file updated with YOLO sources/headers
- [ ] OpenCV libs linked

✅ **During Integration:**
- [ ] CameraWorker.h includes YOLO headers
- [ ] AIResult added to CameraWorker
- [ ] convertDetectionToAIResult() implemented
- [ ] Signal-slot connections use Qt::QueuedConnection
- [ ] QImage used instead of cv::Mat in signals

✅ **Before Deployment:**
- [ ] Application compiles without errors
- [ ] Camera initializes on startup
- [ ] YOLO model loads without errors
- [ ] START button begins capture
- [ ] Detections appear in UI
- [ ] Counters increment correctly
- [ ] STOP saves session
- [ ] No memory leaks on exit
- [ ] No UI freezing

✅ **Runtime Testing:**
- [ ] Capture frames without lag
- [ ] Detection results appear
- [ ] Counters stable (no double-counting)
- [ ] Session saved to database
- [ ] Logs show correct timestamps
- [ ] CPU/Memory usage reasonable

---

## Support

### Getting Help
1. Add `qDebug()` statements throughout
2. Check console output for errors
3. Verify file paths exist:
   ```bash
   file /path/to/yolov4.cfg
   file /path/to/yolov4.weights
   file /path/to/obj.names
   ```

4. Test YOLO alone:
   ```cpp
   YoloDetector det(CFG, WEIGHTS, NAMES);
   std::vector<Detection> dets = det.detect(frame);
   ```

5. Create minimal reproduction:
   ```cpp
   // Simplest possible integration
   auto result = m_detector->detect(frame);
   qDebug() << "Detections:" << result.size();
   ```

---

## Next Steps

1. ✅ Apply the integration to Home.h and Home.cpp
2. ✅ Update your .pro file
3. ✅ Compile: `qmake && make clean && make`
4. ✅ Test capture functionality
5. ✅ Verify YOLO detections work
6. ✅ Validate counters and UI updates
7. ✅ Run in production

**Contact AI Team for YOLO model updates or custom training.**
