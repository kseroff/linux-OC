cmake_minimum_required(VERSION 3.5.0)
project(MyCppProject VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 11)

#include_directories(include)
# Создаем библиотеку daemon_lib
#add_library(laba8h SHARED include/laba8cpp.cpp)

add_executable(laba7 src/laba7/main.cpp)
#target_link_libraries(laba8 laba8h)
