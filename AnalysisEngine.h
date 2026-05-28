#ifndef ANALYSIS_ENGINE_H
#define ANALYSIS_ENGINE_H

#include <string>

class AnalysisEngine {
public:
    std::string classifyMotion(double averageMotion);

    int calculateRiskScore(double averageMotion);
};

#endif