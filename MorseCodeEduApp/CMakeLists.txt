cmake_minimum_required(VERSION 3.16)

project(MorseCodeEduApp VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Multimedia)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)

    qt_add_executable(MorseCodeEduApp
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        resourceFiles.qrc
        basicWireFrame.ui


        translator.h translator.cpp translator.ui
        gameselector.h gameselector.cpp gameselector.ui
        homepage.h homepage.cpp homepage.ui
        morsecodemodel.h morsecodemodel.cpp
        learn.h learn.cpp learn.ui
        MORSEENUM.h
        morseplaintextedit.h morseplaintextedit.cpp
        wordsearch.h wordsearch.cpp wordsearch.ui
        wordsearchmodel.h wordsearchmodel.cpp
        learnmodel.h learnmodel.cpp
        eyespy.h eyespy.cpp eyespy.ui
        eyespymodel.h eyespymodel.cpp
        listen.h listen.cpp listen.ui
        listenmodel.h listenmodel.cpp
        playsound.h playsound.cpp
        settingswindow.h settingswindow.cpp settingswindow.ui
        simulator.h simulator.cpp simulator.ui
        styleloader.h styleloader.cpp
        simulatormodel.h simulatormodel.cpp

    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET MorseCodeEduApp APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(MorseCodeEduApp SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(MorseCodeEduApp
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(MorseCodeEduApp PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_link_libraries(MorseCodeEduApp PRIVATE Qt${QT_VERSION_MAJOR}::Core)
target_link_libraries(MorseCodeEduApp PRIVATE Qt${QT_VERSION_MAJOR}::Core)
target_link_libraries(MorseCodeEduApp PRIVATE Qt6::Core)
target_link_libraries(MorseCodeEduApp PRIVATE Qt${QT_VERSION_MAJOR}::Core)
target_link_libraries(MorseCodeEduApp PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_link_libraries(MorseCodeEduApp PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_link_libraries(MorseCodeEduApp PRIVATE Qt${QT_VERSION_MAJOR}::Core)
target_link_libraries(MorseCodeEduApp PRIVATE Qt${QT_VERSION_MAJOR}::Multimedia)
target_link_libraries(MorseCodeEduApp PRIVATE Qt6::Core)

target_include_directories(MorseCodeEduApp PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)


# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.MorseCodeEduApp)
endif()
set_target_properties(MorseCodeEduApp PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS MorseCodeEduApp
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(MorseCodeEduApp)
endif()
