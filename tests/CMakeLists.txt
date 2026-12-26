# Tests for the filters, using the installed OpenCV. No webcam or window needed.
#   cmake -S tests -B build-tests && cmake --build build-tests && ctest --test-dir build-tests
cmake_minimum_required(VERSION 3.14)
project(WebcamFiltersTests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
enable_testing()

find_package(OpenCV REQUIRED COMPONENTS core imgproc highgui videoio)
add_executable(test_filters test_filters.cpp)
target_include_directories(test_filters PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/.. ${OpenCV_INCLUDE_DIRS})
target_link_libraries(test_filters PRIVATE ${OpenCV_LIBS})
add_test(NAME test_filters COMMAND test_filters)
