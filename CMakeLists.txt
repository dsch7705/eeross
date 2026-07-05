cmake_minimum_required(VERSION 3.22)
project(eero-client)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

set(ASAN OFF)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network)
find_package(Qt6Keychain REQUIRED)
add_subdirectory(src)