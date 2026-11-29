cmake_minimum_required(VERSION 3.20)

project(greenhouse CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(TARGET_NAME greenhouse)
add_executable(${TARGET_NAME} src/greenhouse_controller.cpp)
target_include_directories(${TARGET_NAME} PRIVATE include)
target_sources(${TARGET_NAME} PRIVATE src/motor.cpp src/sensor.cpp)

install(TARGETS greenhouse RUNTIME DESTINATION bin)