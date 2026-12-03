cmake_minimum_required(VERSION 3.21)
project(SkadiFade VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

# QCefView (Chromium Embedded Framework wrapper), added as a git submodule
# pinned to a release tag. It downloads the CEF SDK at configure time.
set(BUILD_DEMO OFF CACHE BOOL "" FORCE)
add_subdirectory(third_party/QCefView)

set(SKADIFADE_SOURCES
    src/main.cpp
    src/browser/cefbrowserwidget.cpp
    src/core/datastore.cpp
    src/core/settings.cpp
    src/ui/mainwindow.cpp
    src/ui/settingsdialog.cpp
)

set(SKADIFADE_HEADERS
    src/core/appinfo.h
    src/core/datastore.h
    src/core/settings.h
    src/browser/browserwidget.h
    src/browser/cefbrowserwidget.h
    src/ui/mainwindow.h
    src/ui/settingsdialog.h
)

add_executable(SkadiFade
    ${SKADIFADE_SOURCES}
    ${SKADIFADE_HEADERS}
)

target_include_directories(SkadiFade PRIVATE src)

target_link_libraries(SkadiFade PRIVATE Qt6::Widgets QCefView)

if(MSVC)
    target_compile_options(SkadiFade PRIVATE /utf-8)
endif()

# Copy the QCefView output (QCefView.dll + the CefView/ CEF runtime directory)
# next to the app binary so libcef.dll and the CEF subprocess resolve at runtime.
add_custom_command(TARGET SkadiFade POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        $<TARGET_FILE_DIR:QCefView>
        $<TARGET_FILE_DIR:SkadiFade>
    VERBATIM
)
