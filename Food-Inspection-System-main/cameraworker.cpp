#include "cameraworker.h"
#include "yolo_detector.h"
#include "config.h"
#include <QDebug>
#include <QImage>
#include <QTimer>
#include <memory>
#include <algorithm>
#include <cmath>
#include <onnxruntime_cxx_api.h>

CameraWorker::CameraWorker(QObject *parent)
    : QObject(parent), m_isCapturing(false), m_detectorReady(false)
{
}

CameraWorker::~CameraWorker()
{
    stopCapture();
    releaseDetector();
    releaseCamera();
    
    // Clean up ResNet session
    if (session != nullptr) {
        delete session;
        session = nullptr;
    }
}

bool CameraWorker::isCameraOpened() const
{
    return m_cap.isOpened();
}

bool CameraWorker::isDetectorReady() const
{
    return m_detectorReady;
}

void CameraWorker::initializeCamera()
{
    if (!m_cap.isOpened()) {
        qDebug() << "CameraWorker: Attempting to open camera device...";
        
        // Try video0 first, then video1 as fallback
        for (int deviceId : {0, 1}) {
            qDebug() << "CameraWorker: Trying /dev/video" << deviceId;
            
            if (m_cap.open(deviceId)) {
                qDebug() << "CameraWorker: Camera device" << deviceId << "opened, configuring...";
                
                // Set camera resolution
                m_cap.set(cv::CAP_PROP_FRAME_WIDTH, 640);
                m_cap.set(cv::CAP_PROP_FRAME_HEIGHT, 480);
                m_cap.set(cv::CAP_PROP_FPS, 30);
                
                // Verify camera settings
                int width = (int)m_cap.get(cv::CAP_PROP_FRAME_WIDTH);
                int height = (int)m_cap.get(cv::CAP_PROP_FRAME_HEIGHT);
                int fps = (int)m_cap.get(cv::CAP_PROP_FPS);
                
                qDebug() << "CameraWorker: Camera configured -" << width << "x" << height << "@" << fps << "FPS";
                qDebug() << "✅ Camera initialized successfully on /dev/video" << deviceId;
                emit cameraInitialized(true);
                return;  // Success - exit the loop
            }
        }
        
        // If we get here, both devices failed
        qDebug() << "❌ CameraWorker: Failed to open any camera device";
        qDebug() << "   Troubleshooting steps:";
        qDebug() << "   1. Check: ls -la /dev/video*";
        qDebug() << "   2. Check permissions: User must be in 'video' group";
        qDebug() << "      Run: sudo usermod -a -G video $(whoami)";
        qDebug() << "      Then log out and log back in";
        qDebug() << "   3. Test with: v4l2-ctl --list-devices";
        
        emit cameraError("Could not open any camera device (/dev/video0 or /dev/video1). \n"
                        "Check permissions: User must be in 'video' group.\n"
                        "Run: sudo usermod -a -G video $(whoami)\n"
                        "Then log out and restart the application.");
        emit cameraInitialized(false);
    }
}

void CameraWorker::initializeDetector(const QString &cfgPath,
                                     const QString &weightsPath,
                                     const QString &namesPath)
{
    try {
        m_detector = std::make_unique<YoloDetector>(
            cfgPath.toStdString(),
            weightsPath.toStdString(),
            namesPath.toStdString());
        
        m_detectorReady = true;
        qDebug() << "CameraWorker: YOLO detector initialized successfully";
        emit detectorInitialized(true);
    } catch (const std::exception &e) {
        m_detectorReady = false;
        qDebug() << "CameraWorker: Failed to initialize detector:" << e.what();
        emit cameraError(QString("Detector init failed: %1").arg(e.what()));
        emit detectorInitialized(false);
    }
}

void CameraWorker::initializeResnet(const QString &modelPath)
{
    try {
        Ort::SessionOptions session_options;
        session_options.SetIntraOpNumThreads(1);

        // Delete previous session if it exists
        if (session != nullptr) {
            delete session;
        }

        session = new Ort::Session(env, modelPath.toStdString().c_str(), session_options);

        qDebug() << "ResNet50 Model Loaded successfully from:" << modelPath;
    } catch (const std::exception &e) {
        qDebug() << "ResNet50 initialization failed:" << e.what();
        emit cameraError(QString("ResNet init failed: %1").arg(e.what()));
    }
}

std::vector<float> CameraWorker::preprocessImage(const cv::Mat& imgInput)
{
    cv::Mat img;

    cv::resize(imgInput, img, cv::Size(224,224));
    cv::cvtColor(img, img, cv::COLOR_BGR2RGB);

    img.convertTo(img, CV_32F, 1.0/255);

    float mean[3] = {0.485f,0.456f,0.406f};
    float std[3]  = {0.229f,0.224f,0.225f};

    std::vector<float> input(3*224*224);

    int index = 0;

    for(int c=0;c<3;c++)
        for(int i=0;i<224;i++)
            for(int j=0;j<224;j++)
            {
                float pixel = img.at<cv::Vec3f>(i,j)[c];
                pixel = (pixel - mean[c]) / std[c];
                input[index++] = pixel;
            }

    return input;
}

int CameraWorker::runInference(const cv::Mat& foodImage,
                               float &prob_good,
                               float &prob_bad)
{
    if (session == nullptr) {
        qDebug() << "CameraWorker: ResNet session not initialized";
        prob_good = 0.0f;
        prob_bad = 0.0f;
        return 0;
    }

    std::vector<float> input_tensor_values = preprocessImage(foodImage);

    std::array<int64_t,4> input_shape{1,3,224,224};

    Ort::MemoryInfo memory_info =
        Ort::MemoryInfo::CreateCpu(
            OrtArenaAllocator,
            OrtMemTypeDefault);

    Ort::Value input_tensor =
        Ort::Value::CreateTensor<float>(
            memory_info,
            input_tensor_values.data(),
            input_tensor_values.size(),
            input_shape.data(),
            input_shape.size());

    const char* input_names[] = {"input"};
    const char* output_names[] = {"output"};

    auto output_tensors = session->Run(
        Ort::RunOptions{nullptr},
        input_names,
        &input_tensor,
        1,
        output_names,
        1);

    float* output =
        output_tensors.front().GetTensorMutableData<float>();

    float exp0 = std::exp(output[0]);
    float exp1 = std::exp(output[1]);

    float sum = exp0 + exp1;

    prob_bad  = exp0 / sum;
    prob_good = exp1 / sum;

    // ★ FIX: Use probabilities, not raw logits
    qDebug() << "ResNet Prediction: Good:" << prob_good << "Bad:" << prob_bad;
    return (prob_good > prob_bad) ? 1 : 0;
}

void CameraWorker::captureFrame()
{
    if (!m_cap.isOpened()) {
        emit cameraError("Camera is not opened");
        return;
    }

    cv::Mat frame;
    m_cap >> frame;
    
    if (frame.empty()) {
        emit cameraError("Failed to capture frame");
        return;
    }

    // ─────────────────────────────────────────────────────────────────────
    // Run YOLO detection if detector is ready
    // ─────────────────────────────────────────────────────────────────────
    if (m_detectorReady && m_detector) {
        try {
            std::vector<Detection> detections = m_detector->detect(frame);
            
            // ────────────────────────────────────────────────────────────
            // Process detections and emit result
            // ────────────────────────────────────────────────────────────
            if (!detections.empty()) {
                // ★ FIX 4: Find best detection by confidence instead of using first
                auto best = std::max_element(
                    detections.begin(),
                    detections.end(),
                    [](const Detection& a, const Detection& b) {
                        return a.confidence < b.confidence;
                    });
                
                const Detection &det = *best;

                // ★ FIX 1: Validate ROI before cropping
                cv::Rect safeBox = det.box & cv::Rect(0, 0, frame.cols, frame.rows);
                
                if (safeBox.width <= 0 || safeBox.height <= 0) {
                    qDebug() << "CameraWorker: Invalid detection box, skipping";
                    // Emit empty result for invalid detection
                    AIResult emptyResult;
                    emptyResult.foodName = "";
                    emptyResult.category = "";
                    emptyResult.isGood = false;
                    emptyResult.confidence = 0.0f;
                    emptyResult.probGood = 0.0f;
                    emptyResult.probBad = 0.0f;
                    
                    cv::Mat rgbFrame;
                    cv::cvtColor(frame, rgbFrame, cv::COLOR_BGR2RGB);
                    QImage qimg((uchar*)rgbFrame.data, rgbFrame.cols, rgbFrame.rows,
                               rgbFrame.step, QImage::Format_RGB888);
                    emit detectionResult(qimg.copy(), emptyResult);
                } else {
                    // ★ FIX 5: Add padding to detection box for better classification
                    int pad = 10;
                    cv::Rect expandedBox(
                        std::max(0, safeBox.x - pad),
                        std::max(0, safeBox.y - pad),
                        safeBox.width + pad * 2,
                        safeBox.height + pad * 2
                    );
                    expandedBox &= cv::Rect(0, 0, frame.cols, frame.rows);
                    
                    // ★ FIX 1: Use .clone() for safe copy
                    cv::Mat foodCrop = frame(expandedBox).clone();

                    float probGood = 0.0f;
                    float probBad  = 0.0f;

                    int prediction = runInference(foodCrop, probGood, probBad);

                    AIResult result = convertDetectionToAIResult(frame, det);
                    FoodStats &stats = sessionStats[result.foodName];

                    stats.total++;

                    if(result.isGood)
                        stats.good++;
                    else
                        stats.bad++;

                    // ★ FIX 3: Use probabilities for decision
                    result.isGood = (probGood > probBad);
                    
                    // ★ FIX 2: Use max confidence instead of just probGood
                    result.confidence = std::max(probGood, probBad);
                    result.probGood = probGood;
                    result.probBad = probBad;
                    
                    qDebug() << "✅ Detection:" << result.foodName 
                             << "| Good%:" << QString::number(probGood * 100, 'f', 1)
                             << "| Bad%:" << QString::number(probBad * 100, 'f', 1)
                             << "| Result:" << (result.isGood ? "GOOD" : "BAD");
                    
                    // ★ DRAW BOUNDING BOX on frame
                    cv::Mat displayFrame = frame.clone();
                    
                    // Draw green rectangle around detection with padding
                    cv::rectangle(displayFrame, expandedBox, cv::Scalar(0, 255, 0), 2);
                    
                    // Draw label with food name and quality confidence
                    std::string qualityLabel = result.isGood ? "GOOD" : "BAD";
                    std::string label = det.label + " (" + qualityLabel + ": " +
                                      std::to_string(static_cast<int>(result.confidence * 100)) + "%)";
                    
                    int fontFace = cv::FONT_HERSHEY_SIMPLEX;
                    double fontScale = 0.7;
                    int thickness = 2;
                    int baseline = 0;
                    
                    cv::Size textSize = cv::getTextSize(label, fontFace, fontScale, thickness, &baseline);
                    
                    // Draw background for text (green for good, red for bad)
                    cv::Scalar boxColor = result.isGood ? cv::Scalar(0, 255, 0) : cv::Scalar(0, 0, 255);
                    cv::Rect textBg(expandedBox.x, expandedBox.y - textSize.height - 10,
                                   textSize.width + 10, textSize.height + 10);
                    cv::rectangle(displayFrame, textBg, boxColor, -1);
                    
                    // Draw text in black
                    cv::putText(displayFrame, label,
                               cv::Point(expandedBox.x + 5, expandedBox.y - 5),
                               fontFace, fontScale, cv::Scalar(0, 0, 0), thickness);
                    
                    // Convert OpenCV cv::Mat to QImage for UI display
                    cv::Mat rgbFrame;
                    cv::cvtColor(displayFrame, rgbFrame, cv::COLOR_BGR2RGB);
                    
                    QImage qimg((uchar*)rgbFrame.data, rgbFrame.cols, rgbFrame.rows,
                               rgbFrame.step, QImage::Format_RGB888);
                    
                    emit detectionResult(qimg.copy(), result);
                }
            } else {
                                AIResult emptyResult;
                emptyResult.foodName = "";
                emptyResult.category = "";
                emptyResult.isGood = false;
                emptyResult.confidence = 0.0f;
                emptyResult.probGood = 0.0f;
                emptyResult.probBad = 0.0f;
                
                cv::Mat rgbFrame;
                cv::cvtColor(frame, rgbFrame, cv::COLOR_BGR2RGB);
                QImage qimg((uchar*)rgbFrame.data, rgbFrame.cols, rgbFrame.rows,
                           rgbFrame.step, QImage::Format_RGB888);
                QImage qimgCopy = qimg.copy();
                
                emit detectionResult(qimgCopy, emptyResult);
            }
        } catch (const std::exception &e) {
            qDebug() << "CameraWorker: Detection error:" << e.what();
            emit cameraError(QString("Detection error: %1").arg(e.what()));
            
            // Still emit frame without detection
            cv::Mat rgbFrame;
            cv::cvtColor(frame, rgbFrame, cv::COLOR_BGR2RGB);
            QImage qimg((uchar*)rgbFrame.data, rgbFrame.cols, rgbFrame.rows,
                       rgbFrame.step, QImage::Format_RGB888);
            QImage qimgCopy = qimg.copy();
            
            AIResult errorResult;
            errorResult.foodName = "";
            errorResult.category = "";
            errorResult.isGood = false;
            errorResult.confidence = 0.0f;
            errorResult.probGood = 0.0f;
            errorResult.probBad = 0.0f;
            
            emit detectionResult(qimgCopy, errorResult);
        }
    } else {
        // Detector not ready — emit frame without detection
        cv::Mat rgbFrame;
        cv::cvtColor(frame, rgbFrame, cv::COLOR_BGR2RGB);
        
        QImage qimg((uchar*)rgbFrame.data, rgbFrame.cols, rgbFrame.rows,
                   rgbFrame.step, QImage::Format_RGB888);
        QImage qimgCopy = qimg.copy();
        
        AIResult noDetectorResult;
        noDetectorResult.foodName = "";
        noDetectorResult.category = "";
        noDetectorResult.isGood = false;
        noDetectorResult.confidence = 0.0f;
        noDetectorResult.probGood = 0.0f;
        noDetectorResult.probBad = 0.0f;
        
        emit detectionResult(qimgCopy, noDetectorResult);
        emit frameCaptured(qimgCopy);
    }
}

void CameraWorker::releaseCamera()
{
    if (m_cap.isOpened()) {
        m_cap.release();
        qDebug() << "CameraWorker: Camera released";
    }
    m_isCapturing = false;
}

void CameraWorker::releaseDetector()
{
    if (m_detector) {
        m_detector.reset();
        m_detectorReady = false;
        qDebug() << "CameraWorker: Detector released";
    }
}

void CameraWorker::startCapture()
{
    m_isCapturing = true;
    qDebug() << "CameraWorker: Capture started";
    
    // Create a timer to continuously capture and detect frames
    QTimer *captureTimer = new QTimer(this);
    connect(captureTimer, &QTimer::timeout, this, &CameraWorker::captureFrame);
    captureTimer->start(33); // ~30 FPS
}

void CameraWorker::stopCapture()
{
    m_isCapturing = false;
    qDebug() << "CameraWorker: Capture stopped";
    
    // Find and kill the timer
    for (QObject *child : children()) {
        QTimer *timer = qobject_cast<QTimer*>(child);
        if (timer && timer->isActive()) {
            timer->stop();
            timer->deleteLater();
        }
    }

    printSessionStatistics();
}

// ─────────────────────────────────────────────────────────────────────────────
// Convert YOLO Detection struct to AIResult (Home UI format)
// ─────────────────────────────────────────────────────────────────────────────
AIResult CameraWorker::convertDetectionToAIResult(const cv::Mat &frame,
                                                  const Detection &det)
{
    AIResult result;
    
    // Extract label and confidence from Detection struct
    result.foodName = QString::fromStdString(det.label);
    result.confidence = det.confidence;
    
    // ──────────────────────────────────────────────────────────────────────
    // Categorize food (map food names to categories)
    // You can expand this based on your food taxonomy
    // ──────────────────────────────────────────────────────────────────────
    std::string foodLower = det.label;
    std::transform(foodLower.begin(), foodLower.end(), 
                  foodLower.begin(), ::tolower);
    
    if (foodLower.find("apple") != std::string::npos ||
        foodLower.find("banana") != std::string::npos ||
        foodLower.find("orange") != std::string::npos) {
        result.category = "Fruit";
    } else if (foodLower.find("apple") != std::string::npos ||
               foodLower.find("carrot") != std::string::npos ||
               foodLower.find("potato") != std::string::npos ||
               foodLower.find("cabbage") != std::string::npos ||
               foodLower.find("corn") != std::string::npos) {
        result.category = "Vegetable";
    } else if (foodLower.find("bread") != std::string::npos ||
               foodLower.find("cake") != std::string::npos) {
        result.category = "Bakery";
    } else {
        result.category = "General";
    }
    
    // ──────────────────────────────────────────────────────────────────────
    // Determine quality (isGood) based on:
    // - Confidence > 0.7 = Good, otherwise = Bad
    // - You can enhance this with actual quality detection logic
    // ──────────────────────────────────────────────────────────────────────
    result.isGood = (det.confidence > 0.7f);
    
    return result;
}

void CameraWorker::printSessionStatistics()
{
    qDebug() << "----- SESSION FOOD REPORT -----";

    for(auto &item : sessionStats)
    {
        QString food = item.first;
        FoodStats stats = item.second;

        if(stats.total == 0) continue;

        float goodPercent = (stats.good * 100.0f) / stats.total;
        float badPercent  = (stats.bad  * 100.0f) / stats.total;

        qDebug() << food
                 << "Total:" << stats.total
                 << "Good:" << stats.good
                 << "Bad:" << stats.bad
                 << "Good%:" << goodPercent
                 << "Bad%:" << badPercent;
    }
}

