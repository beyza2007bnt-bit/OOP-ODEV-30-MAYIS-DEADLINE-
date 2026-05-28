#ifndef MOTION_ANALYZER_H
#define MOTION_ANALYZER_H

#include <opencv2/opencv.hpp>

class MotionAnalyzer {
public:
    double calculateAverageMotion(const cv::Mat& previousGrayFrame,
                                  const cv::Mat& currentGrayFrame);
};

#endif