#include "PhysicsInterpreter.h"
#include <cmath>

double PhysicsInterpreter::calculateVelocityIndex(double averageMotion) {
    return averageMotion;
}

double PhysicsInterpreter::calculateAccelerationIndex(double currentMotion,
                                                      double previousMotion) {
    return currentMotion - previousMotion;
}

double PhysicsInterpreter::calculateFlowDisturbanceIndex(double averageMotion,
                                                         double accelerationIndex) {
    return std::abs(accelerationIndex) * 0.6 + averageMotion * 0.4;
}

std::string PhysicsInterpreter::interpretPhysicalState(double velocityIndex,
                                                       double accelerationIndex,
                                                       double disturbanceIndex) {
    if (disturbanceIndex < 1.5) {
        return "LOW FLOW DISTURBANCE";
    } else if (disturbanceIndex < 3.0) {
        return "MODERATE FLOW DISTURBANCE";
    } else {
        return "HIGH FLOW DISTURBANCE";
    }
}