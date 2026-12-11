cmake_minimum_required(VERSION 3.20)

project(NetWatch VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(NetWatch
    src/main.cpp
    src/NetworkMonitor.cpp
)

target_include_directories(NetWatch PRIVATE src)
if(WIN32)
    target_link_libraries(NetWatch PRIVATE ws2_32)
endif()
