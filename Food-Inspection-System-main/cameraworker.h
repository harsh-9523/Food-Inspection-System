#ifndef CAMERAWORKER_H
#define CAMERAWORKER_H

#include <QObject>
#include <QImage>
#include <opencv2/opencv.hpp>
#include <memory>
#include <onnxruntime_cxx_api.h>
#include <map>

// ─────────────────────────────────────────────────────────────────────────────
// AI Detection Result (sent via signal to Home UI)
// ─────────────────────────────────────────────────────────────────────────────
struct AIResult {
    QString foodName;       // e.g. "Apple", "Banana", "Potato"
    QString category;       // e.g. "Fruit", "Vegetable", "Bakery"
    bool    isGood;         // true = Good, false = Bad
    float   confidence;     // 0.0 – 1.0 (max confidence)
    float   probGood;       // ResNet probability for GOOD quality (0.0-1.0)
    float   probBad;        // ResNet probability for BAD quality (0.0-1.0)
};

struct FoodStats
{
    int total = 0;
    int good  = 0;
    int bad   = 0;
};

Q_DECLARE_METATYPE(AIResult)

// Forward declarations
class YoloDetector;
struct Detection;

class CameraWorker : public QObject
{
    Q_OBJECT

public:
    explicit CameraWorker(QObject *parent = nullptr);
    ~CameraWorker();

    bool isCameraOpened() const;
    bool isDetectorReady() const;
    void printSessionStatistics();
    Ort::Env env{ORT_LOGGING_LEVEL_WARNING, "FoodClassifier"};
    Ort::Session* session = nullptr;

public slots:
    void initializeCamera();
    void initializeDetector(const QString &cfgPath,
                           const QString &weightsPath,
                           const QString &namesPath);
    void initializeResnet(const QString &modelPath);

    void captureFrame();
    void releaseCamera();
    void releaseDetector();
    void startCapture();
    void stopCapture();

signals:
    void frameCaptured(const QImage &frame);
    void detectionResult(const QImage &frame, const AIResult &result);
    void cameraInitialized(bool success);
    void detectorInitialized(bool success);
    void cameraError(const QString &error);

private:
    cv::VideoCapture m_cap;
    std::unique_ptr<YoloDetector> m_detector;
    bool m_isCapturing;
    bool m_detectorReady;
    std::map<QString, FoodStats> sessionStats;
    
    // ── Detection helper ────────────────────────────────────────────────────
    AIResult convertDetectionToAIResult(const cv::Mat &frame,
                                       const class Detection &det);
    // ── ResNet helper ────────────────────────────────────────────
        std::vector<float> preprocessImage(const cv::Mat& img);
        int runInference(const cv::Mat& foodImage,
                         float &prob_good,
                         float &prob_bad);
};

#endif // CAMERAWORKER_H
