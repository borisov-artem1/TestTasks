cmake_minimum_required(VERSION 3.30)
project(TestTask)

set(CMAKE_CXX_STANDARD 20)

find_package(GTest REQUIRED)
include_directories(${GTEST_INCLUDE_DIRS})

add_executable(TestTask src/main.cpp
        lib_xml/pugixml.cpp
        lib_xml/pugixml.hpp
        src/task1/task1.cpp
        src/include/task1.h
        src/task2/task2.cpp
        src/task3/task3.cpp
        src/include/utils.h
)

add_executable(Gtests src/tests/Gtests.cpp
        lib_xml/pugixml.cpp
        lib_xml/pugixml.hpp
        src/task1/task1.cpp
        src/include/task1.h
        src/task2/task2.cpp
        src/task3/task3.cpp
        src/include/utils.h
)

target_link_libraries(Gtests
        ${GTEST_LIBRARIES}
        pthread
)
