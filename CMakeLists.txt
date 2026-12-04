cmake_minimum_required(VERSION 3.21)
project(SkadiFade VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network Test)

# QCefView (Chromium Embedded Framework wrapper), added as a git submodule
# pinned to a release tag. It downloads the CEF SDK at configure time.
set(BUILD_DEMO OFF CACHE BOOL "" FORCE)
add_subdirectory(third_party/QCefView)

set(SKADIFADE_SOURCES
    src/main.cpp
    src/browser/cefbrowserwidget.cpp
    src/core/assistant.cpp
    src/core/datastore.cpp
    src/core/settings.cpp
    src/ui/assistantpanel.cpp
    src/ui/mainwindow.cpp
    src/ui/settingsdialog.cpp
)

set(SKADIFADE_HEADERS
    src/core/appinfo.h
    src/core/assistant.h
    src/core/datastore.h
    src/core/settings.h
    src/browser/browserwidget.h
    src/browser/cefbrowserwidget.h
    src/ui/assistantpanel.h
    src/ui/mainwindow.h
    src/ui/settingsdialog.h
)

add_executable(SkadiFade
    ${SKADIFADE_SOURCES}
    ${SKADIFADE_HEADERS}
)

target_include_directories(SkadiFade PRIVATE src)

target_link_libraries(SkadiFade PRIVATE Qt6::Widgets Qt6::Network QCefView)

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

# ---------------------------------------------------------------------------
# Unit tests (Qt Test)
# ---------------------------------------------------------------------------
enable_testing()

add_executable(test_datastore tests/tst_datastore.cpp src/core/datastore.cpp)
target_include_directories(test_datastore PRIVATE src)
target_link_libraries(test_datastore PRIVATE Qt6::Test Qt6::Core)
add_test(NAME datastore COMMAND test_datastore)

add_executable(test_settings tests/tst_settings.cpp src/core/settings.cpp)
target_include_directories(test_settings PRIVATE src)
target_link_libraries(test_settings PRIVATE Qt6::Test Qt6::Core)
add_test(NAME settings COMMAND test_settings)

add_executable(test_assistant tests/tst_assistant.cpp src/core/assistant.cpp src/core/settings.cpp)
target_include_directories(test_assistant PRIVATE src)
target_link_libraries(test_assistant PRIVATE Qt6::Test Qt6::Core Qt6::Network)
add_test(NAME assistant COMMAND test_assistant)
