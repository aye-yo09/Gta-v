cmake_minimum_required(VERSION 3.22.1)
project(fsr3_probe LANGUAGES CXX)

add_library(fsr3_probe SHARED fsr3_probe.cpp)
target_compile_features(fsr3_probe PRIVATE cxx_std_17)
target_compile_options(fsr3_probe PRIVATE -Wall -Wextra -Wno-unused-parameter)

find_library(vulkan-lib vulkan REQUIRED)
find_library(log-lib log REQUIRED)
find_library(android-lib android REQUIRED)

target_link_libraries(fsr3_probe PRIVATE ${vulkan-lib} ${log-lib} ${android-lib})
