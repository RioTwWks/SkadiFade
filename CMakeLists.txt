cmake_minimum_required(VERSION 3.19.1)
project(SkadiFade VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Позже здесь появится find_package(Qt6 ...) и подключение QCefView
add_executable(SkadiFade src/main.cpp)