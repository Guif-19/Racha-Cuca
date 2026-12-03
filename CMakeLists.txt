cmake_minimum_required(VERSION 3.16)
project(RachaCuca LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED COMPONENTS core imgproc imgcodecs highgui)

add_executable(RachaCuca
    src/main.cpp
    src/Board.cpp
    src/History.cpp
    src/Solver.cpp
)

target_include_directories(RachaCuca PRIVATE include ${OpenCV_INCLUDE_DIRS})
target_link_libraries(RachaCuca PRIVATE ${OpenCV_LIBS})

include(CTest)
if(BUILD_TESTING)
    add_executable(core_test tests/core.cpp src/Board.cpp src/History.cpp src/Solver.cpp)
    target_include_directories(core_test PRIVATE include ${OpenCV_INCLUDE_DIRS})
    target_link_libraries(core_test PRIVATE ${OpenCV_LIBS})
    add_test(NAME core_test COMMAND core_test)
endif()
