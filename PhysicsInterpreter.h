#ifndef PHYSICS_INTERPRETER_H
#define PHYSICS_INTERPRETER_H

#include <string>

class PhysicsInterpreter {
public:
    double calculateVelocityIndex(double averageMotion);

    double calculateAccelerationIndex(double currentMotion,
                                      double previousMotion);

    double calculateFlowDisturbanceIndex(double averageMotion,
                                         double accelerationIndex);

    std::string interpretPhysicalState(double velocityIndex,
                                       double accelerationIndex,
                                       double disturbanceIndex);
};

#endif