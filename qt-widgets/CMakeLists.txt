cmake_minimum_required(VERSION 3.19)
project(MotorSimulatorQt LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools)

qt_standard_project_setup()

qt_add_executable(MotorSimulatorQt
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

qt_add_translations(
    TARGETS MotorSimulatorQt
    TS_FILES MotorSimulatorQt_zh_CN.ts
)

target_link_libraries(MotorSimulatorQt
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS MotorSimulatorQt
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET MotorSimulatorQt
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

option(MOTOR_SIMULATOR_BUILD_TESTS "Build the Qt Widgets acceptance tests" OFF)
if(MOTOR_SIMULATOR_BUILD_TESTS)
    enable_testing()
    find_package(Qt6 6.5 REQUIRED COMPONENTS Test)
    qt_add_executable(MotorSimulatorQtAcceptance
        tests/acceptance.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
    )
    target_include_directories(MotorSimulatorQtAcceptance PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_link_libraries(MotorSimulatorQtAcceptance PRIVATE Qt::Widgets Qt::Test)
    add_test(NAME MotorSimulatorQtAcceptance COMMAND MotorSimulatorQtAcceptance)
    set_tests_properties(MotorSimulatorQtAcceptance PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()
