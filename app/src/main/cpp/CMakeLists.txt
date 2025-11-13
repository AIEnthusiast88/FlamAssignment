cmake_minimum_required(VERSION 3.10.2)
project("opencv_processing")

add_library(opencv_processing SHARED
    native-lib.cpp
    opencv_processing.cpp)

find_library(log-lib log)

target_link_libraries(opencv_processing
    ${log-lib}
    opencv_java4)
