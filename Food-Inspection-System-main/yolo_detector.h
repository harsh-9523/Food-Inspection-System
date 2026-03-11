#ifndef YOLO_DETECTOR_H
#define YOLO_DETECTOR_H

#include <opencv2/opencv.hpp>
#include <opencv2/dnn.hpp>
#include <set>
#include <string>
#include <vector>
#include <array>
#include <onnxruntime_cxx_api.h>

struct Detection {
    cv::Rect box;
    std::string label;
    float confidence;
};

class YoloDetector {
public:
    YoloDetector(const std::string& cfg,
                 const std::string& weights,
                 const std::string& names);

    // Detect objects in frame, but return only food items
    std::vector<Detection> detect(const cv::Mat& frame);

    // ONNX ResNet50 methods for food classification
    std::vector<float> preprocessImage(const std::string& imagePath);
    
    int runInference(const std::string& modelPath,
                     const std::string& imagePath,
                     float &prob_good,
                     float &prob_bad);

private:
    cv::dnn::Net net;
    std::vector<std::string> classNames;

    // Set of food classes from COCO
    const std::set<std::string> foodClasses = {
        "Apple","Cardamom","Potato",
        "Cabbage",
        "Corn"

    };
};

#endif
