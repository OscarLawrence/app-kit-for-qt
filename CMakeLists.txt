cmake_minimum_required(VERSION 3.25)
project(NativeAppKit VERSION 0.1.0 LANGUAGES CXX)

find_package(Qt6 6.8 REQUIRED COMPONENTS Quick QuickControls2)
qt_standard_project_setup(REQUIRES 6.8)

include(CTest)
include(GNUInstallDirs)

add_subdirectory(examples/counter)
