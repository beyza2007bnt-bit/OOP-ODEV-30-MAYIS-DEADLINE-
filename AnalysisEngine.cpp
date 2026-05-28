#include "AnalysisEngine.h"

std::string AnalysisEngine::classifyMotion(double averageMotion) {
    if (averageMotion < 2.0) {
        return "STABLE";
    } else if (averageMotion < 3.0) {
        return "MODERATE MOTION";
    } else {
        return "SUDDEN MOVEMENT RISK";
    }
}

int AnalysisEngine::calculateRiskScore(double averageMotion) {

    int score =
            static_cast<int>(averageMotion * 30);

    if (score > 100)
        score = 100;

    return score;
}