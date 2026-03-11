#include "yolo_detector.h"
#include "config.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <array>
#include <cmath>
#include <onnxruntime_cxx_api.h>

YoloDetector::YoloDetector(const std::string& cfg,
                           const std::string& weights,
                           const std::string& names)
{
    try {
        // Load YOLO network
        net = cv::dnn::readNetFromDarknet(cfg, weights);
        net.setPreferableBackend(cv::dnn::DNN_BACKEND_OPENCV);
        net.setPreferableTarget(cv::dnn::DNN_TARGET_CPU);

        // Load class names
        std::ifstream ifs(names);
        std::string line;
        while (std::getline(ifs, line))
            classNames.push_back(line);

        if (classNames.empty())
            throw std::runtime_error("Class names file is empty");

    } catch (const cv::Exception& e) {
        std::cerr << "YOLO Load Error: " << e.what() << std::endl;
        throw;
    } catch (const std::exception& e) {
        std::cerr << "YOLO Load Error: " << e.what() << std::endl;
        throw;
    }
}

std::vector<float> YoloDetector::preprocessImage(const std::string& imagePath)
{
    cv::Mat img = cv::imread(imagePath);

    if(img.empty())
    {
        std::cerr<<"Error loading image"<<std::endl;
        return std::vector<float>(3*224*224,0);
    }

    cv::resize(img, img, cv::Size(224,224));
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

int YoloDetector::runInference(const std::string& modelPath,
                               const std::string& imagePath,
                               float &prob_good,
                               float &prob_bad)
{
    Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "FoodClassifier");

    Ort::SessionOptions session_options;
    session_options.SetIntraOpNumThreads(1);

    Ort::Session session(env, modelPath.c_str(), session_options);

    std::vector<float> input_tensor_values = preprocessImage(imagePath);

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

    auto output_tensors = session.Run(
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

    return (output[0] > output[1]) ? 0 : 1;
}

std::vector<Detection> YoloDetector::detect(const cv::Mat& frame)
{
    std::vector<Detection> detections;

    try {
        cv::Mat blob;
        cv::dnn::blobFromImage(frame, blob, 1/255.0,
                               cv::Size(416, 416),
                               cv::Scalar(), true, false);

        net.setInput(blob);

        std::vector<cv::Mat> outputs;
        net.forward(outputs, net.getUnconnectedOutLayersNames());

        std::vector<int> classIds;
        std::vector<float> confidences;
        std::vector<cv::Rect> boxes;

        // Parse network outputs
        for (auto& output : outputs) {
            for (int i = 0; i < output.rows; ++i) {
                float* data = (float*)output.ptr(i);
                float confidence = data[4];

                if (confidence >= CONF_THRESHOLD) {
                    float* scores = data + 5;
                    cv::Mat scoresMat(1, classNames.size(), CV_32FC1, scores);

                    cv::Point classIdPoint;
                    double maxScore;
                    cv::minMaxLoc(scoresMat, 0, &maxScore, 0, &classIdPoint);

                    if (maxScore > CONF_THRESHOLD) {
                        int centerX = (int)(data[0] * frame.cols);
                        int centerY = (int)(data[1] * frame.rows);
                        int width = (int)(data[2] * frame.cols);
                        int height = (int)(data[3] * frame.rows);
                        int left = centerX - width/2;
                        int top = centerY - height/2;

                        boxes.emplace_back(left, top, width, height);
                        classIds.push_back(classIdPoint.x);
                        confidences.push_back((float)maxScore);
                    }
                }
            }
        }

        // Non-maximum suppression
        std::vector<int> indices;
        cv::dnn::NMSBoxes(boxes, confidences,
                          CONF_THRESHOLD,
                          NMS_THRESHOLD,
                          indices);

        // Build final detection list (food-only)
        for (int idx : indices) {
            std::string label = classNames[classIds[idx]];

            // Skip non-food objects
            if (foodClasses.find(label) == foodClasses.end())
                continue;

            Detection det;
            det.box = boxes[idx];
            det.label = label;
            det.confidence = confidences[idx];
            detections.push_back(det);
        }

    } catch (const cv::Exception& e) {
        std::cerr << "Detection Error: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Detection Error: " << e.what() << std::endl;
    }

    return detections;
}
