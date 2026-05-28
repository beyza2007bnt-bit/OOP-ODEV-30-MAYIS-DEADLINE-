#include "MotionAnalyzer.h"
#include <cmath>

double MotionAnalyzer::calculateAverageMotion(const cv::Mat& previousGrayFrame,
                                              const cv::Mat& currentGrayFrame) {
    cv::Mat flow;

    cv::calcOpticalFlowFarneback(
        previousGrayFrame,
        currentGrayFrame,
        flow,
        0.5,
        3,
        15,
        3,
        5,
        1.2,
        0
    );

    double totalMotion = 0.0;
    int count = 0;

    for (int y = 0; y < flow.rows; y += 10) {
        for (int x = 0; x < flow.cols; x += 10) {
            cv::Point2f motion = flow.at<cv::Point2f>(y, x);

            double magnitude = std::sqrt(
                motion.x * motion.x +
                motion.y * motion.y
            );

            totalMotion += magnitude;
            count++;
        }
    }

    return totalMotion / count;
}