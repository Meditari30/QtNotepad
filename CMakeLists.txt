cmake_minimum_required(VERSION 3.16)
project(QtNotepad VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Core Gui)

set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/notemanager.cpp
    src/noteeditor.cpp
    src/calendarwidget.cpp
    src/autosaver.cpp
)

set(HEADERS
    src/mainwindow.h
    src/notemanager.h
    src/noteeditor.h
    src/calendarwidget.h
    src/autosaver.h
)

add_executable(QtNotepad ${SOURCES} ${HEADERS})

target_link_libraries(QtNotepad PRIVATE Qt6::Widgets Qt6::Core Qt6::Gui)

if(APPLE)
    set_target_properties(QtNotepad PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.qtnotepad.app"
        MACOSX_BUNDLE_BUNDLE_NAME "QtNotepad"
        MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    )
endif()

if(WIN32)
    set_target_properties(QtNotepad PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()
