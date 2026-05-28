cmake_minimum_required(VERSION 3.30)
project(FlightAnomalyEngine)

set(CMAKE_CXX_STANDARD 17)

set(OpenCV_DIR "C:/msys64/mingw64/lib/cmake/opencv4")

find_package(OpenCV REQUIRED)

add_executable(
        FlightAnomalyEngine
        main.cpp
        MotionAnalyzer.cpp
        AnalysisEngine.cpp
        PhysicsInterpreter.cpp
)

target_link_libraries(FlightAnomalyEngine ${OpenCV_LIBS})