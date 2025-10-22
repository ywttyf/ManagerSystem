cmake_minimum_required(VERSION 3.19)
project(ManagerSystem LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


find_package(Qt6 REQUIRED COMPONENTS Core Widgets Sql Charts)

#find_package(Qt6${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Sql Charts)


qt_standard_project_setup()

qt_add_executable(ManagerSystem
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    res.qrc
    tabledelegates.h
    databasemanager.h databasemanager.cpp
    studentinfowidget.h studentinfowidget.cpp studentinfowidget.ui
    schedulewidget.h schedulewidget.cpp schedulewidget.ui
    financialwidget.h financialwidget.cpp financialwidget.ui
)

target_link_libraries(ManagerSystem
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt6::Sql
        Qt6::Charts
        
)
#target_link_libraries(ManagerSystem PRIVATE Qt6::Core)

include(GNUInstallDirs)

install(TARGETS ManagerSystem
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET ManagerSystem
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

INCLUDE_DIRECTORIES(
    ${PROJECT_SOURCE_DIR}
)
