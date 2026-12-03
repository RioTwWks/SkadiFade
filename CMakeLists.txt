cmake_minimum_required(VERSION 3.19.1)
project(SkadiFade VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(SKADIFADE_SOURCES
    src/main.cpp
    src/browser/placeholderbrowserwidget.cpp
    src/ui/mainwindow.cpp
)

set(SKADIFADE_HEADERS
    src/core/appinfo.h
    src/browser/browserwidget.h
    src/browser/placeholderbrowserwidget.h
    src/ui/mainwindow.h
)

add_executable(SkadiFade
    ${SKADIFADE_SOURCES}
    ${SKADIFADE_HEADERS}
)

target_include_directories(SkadiFade PRIVATE src)

target_link_libraries(SkadiFade PRIVATE Qt6::Widgets)

if(MSVC)
    target_compile_options(SkadiFade PRIVATE /utf-8)
endif()
