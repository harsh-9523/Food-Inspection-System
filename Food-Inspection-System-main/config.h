#ifndef CONFIG_H
#define CONFIG_H

#include <string>

const std::string CFG_PATH = "/home/manish-vala/Downloads/yolov4-mydata.cfg";
const std::string WEIGHTS_PATH = "/home/manish-vala/Downloads/yolov4-mydata_best(3).weights";
const std::string NAMES_PATH = "/home/manish-vala/Downloads/obj.names";

// ResNet Model Path (for food quality classification)
const std::string RESNET_MODEL_PATH = "/home/manish-vala/Downloads/resnet50.onnx";

const float CONF_THRESHOLD = 0.5;   // Confidence threshold
const float NMS_THRESHOLD = 0.4;    // Non-maximum suppression threshold

// ★ NEW: ResNet Quality Classification Threshold
// Predictions below this threshold are marked as "Uncertain"
// Increase this value (e.g., 0.7) for stricter classification
// Decrease this value (e.g., 0.5) for more lenient classification
const float RESNET_CONFIDENCE_THRESHOLD = 0.6f;  // 60% threshold

#endif // CONFIG_H
