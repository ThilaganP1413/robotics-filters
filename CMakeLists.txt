cmake_minimum_required(VERSION 3.16)
project(robotics_filters CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()
add_compile_options(-Wall -Wextra -Wpedantic -Wno-unused-parameter)

find_package(Eigen3 3.3 REQUIRED NO_MODULE)

# Every .cpp in a chapter folder becomes its own executable.
#   00_math/day01_dice.cpp  ->  ./build/00_math_day01_dice
file(GLOB CHAPTERS RELATIVE ${CMAKE_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/[0-9][0-9]_*)
foreach(chapter ${CHAPTERS})
  file(GLOB SOURCES ${CMAKE_SOURCE_DIR}/${chapter}/*.cpp)
  foreach(src ${SOURCES})
    get_filename_component(stem ${src} NAME_WE)
    set(target ${chapter}_${stem})
    add_executable(${target} ${src})
    target_include_directories(${target} PRIVATE ${CMAKE_SOURCE_DIR})
    target_link_libraries(${target} PRIVATE Eigen3::Eigen)
  endforeach()
endforeach()
