#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>

#include "MotionAnalyzer.h"
#include "AnalysisEngine.h"
#include "PhysicsInterpreter.h"

int main() {
    std::cout << "Flight Anomaly Engine Started" << std::endl;

    cv::VideoCapture cap("C:/Users/NITRO5/CLionProjects/Flight Anomaly Engine/flight_video.mp4");

    if (!cap.isOpened()) {
        std::cout << "Video could not be opened!" << std::endl;
        return -1;
    }

    MotionAnalyzer motionAnalyzer;
    AnalysisEngine analysisEngine;
    PhysicsInterpreter physicsInterpreter;

    std::ofstream csvFile("analysis_report.csv");
    std::ofstream summaryFile("summary_report.txt");

    csvFile << "Frame,AverageMotion,VelocityIndex,AccelerationIndex,FlowDisturbanceIndex,PhysicalInterpretation,Status,RiskScore\n";
    csvFile.flush();
    cv::Mat prevFrame, currFrame;
    cv::Mat prevGray, currGray;

    cap >> prevFrame;

    if (prevFrame.empty()) {
        std::cout << "First frame could not be read!" << std::endl;
        return -1;
    }

    cv::cvtColor(prevFrame, prevGray, cv::COLOR_BGR2GRAY);

    int frameNumber = 1;
    int stableCount = 0;
    int moderateCount = 0;
    int highRiskCount = 0;
    int totalRiskScore = 0;

    double previousMotion = 0.0;

    while (true) {
        cap >> currFrame;

        if (currFrame.empty()) {
            break;
        }

        cv::cvtColor(currFrame, currGray, cv::COLOR_BGR2GRAY);

        double averageMotion =
            motionAnalyzer.calculateAverageMotion(prevGray, currGray);

        std::string status =
            analysisEngine.classifyMotion(averageMotion);

        int riskScore =
            analysisEngine.calculateRiskScore(averageMotion);

        double velocityIndex =
            physicsInterpreter.calculateVelocityIndex(averageMotion);

        double accelerationIndex =
            physicsInterpreter.calculateAccelerationIndex(
                averageMotion,
                previousMotion
            );

        double flowDisturbanceIndex =
            physicsInterpreter.calculateFlowDisturbanceIndex(
                averageMotion,
                accelerationIndex
            );

        std::string physicalInterpretation =
            physicsInterpreter.interpretPhysicalState(
                velocityIndex,
                accelerationIndex,
                flowDisturbanceIndex
            );

        if (status == "STABLE") {
            stableCount++;
        } else if (status == "MODERATE MOTION") {
            moderateCount++;
        } else {
            highRiskCount++;
        }

        totalRiskScore += riskScore;

        std::cout
            << "Frame: " << frameNumber
            << " | AvgMotion: " << averageMotion
            << " | VelocityIdx: " << velocityIndex
            << " | AccelerationIdx: " << accelerationIndex
            << " | DisturbanceIdx: " << flowDisturbanceIndex
            << " | PhysicalState: " << physicalInterpretation
            << " | Status: " << status
            << " | Risk Score: " << riskScore
            << std::endl;

        csvFile
            << frameNumber << ","
            << averageMotion << ","
            << velocityIndex << ","
            << accelerationIndex << ","
            << flowDisturbanceIndex << ","
            << physicalInterpretation << ","
            << status << ","
            << riskScore << "\n";

        previousMotion = averageMotion;
        prevGray = currGray.clone();
        frameNumber++;
    }

    int totalFrames = frameNumber - 1;
    double averageRiskScore = 0.0;

    if (totalFrames > 0) {
        averageRiskScore =
            static_cast<double>(totalRiskScore) / totalFrames;
    }

    summaryFile << "FINAL ANALYSIS REPORT\n";
    summaryFile << "Total Frames Analysed: " << totalFrames << "\n";
    summaryFile << "Stable Frames: " << stableCount << "\n";
    summaryFile << "Moderate Motion Frames: " << moderateCount << "\n";
    summaryFile << "High Risk Frames: " << highRiskCount << "\n";
    summaryFile << "Average Risk Score: " << averageRiskScore << "\n";

    std::cout << "\nFINAL ANALYSIS REPORT" << std::endl;
    std::cout << "Total Frames Analysed: " << totalFrames << std::endl;
    std::cout << "Stable Frames: " << stableCount << std::endl;
    std::cout << "Moderate Motion Frames: " << moderateCount << std::endl;
    std::cout << "High Risk Frames: " << highRiskCount << std::endl;
    std::cout << "Average Risk Score: " << averageRiskScore << std::endl;

    csvFile.close();
    summaryFile.close();

    std::cout << "\nReports generated:" << std::endl;
    std::cout << "- analysis_report.csv" << std::endl;
    std::cout << "- summary_report.txt" << std::endl;

    return 0;
}