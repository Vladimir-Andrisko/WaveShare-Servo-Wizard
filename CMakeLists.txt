cmake_minimum_required(VERSION 3.16)
project(waveshare_wizard LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SDK_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/waveshare_driver")
set(SDK_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/waveshare_driver")

find_path(GPIOD_INCLUDE_DIR gpiod.h)
find_library(GPIOD_LIBRARY NAMES gpiod)

if(NOT GPIOD_INCLUDE_DIR OR NOT GPIOD_LIBRARY)
    message(FATAL_ERROR "libgpiod development files not found")
endif()

add_executable(waveshare_wizard
    src/main.cpp
    src/servo_control.cpp
    src/user_interface.cpp
    ${SDK_SOURCE_DIR}/SCS.cpp
    ${SDK_SOURCE_DIR}/SCSerial.cpp
    ${SDK_SOURCE_DIR}/SMS_STS.cpp
)

target_include_directories(waveshare_wizard PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${SDK_INCLUDE_DIR}
    ${GPIOD_INCLUDE_DIR}
)

target_link_libraries(waveshare_wizard PRIVATE
    ${GPIOD_LIBRARY}
)