cmake_minimum_required(VERSION 3.16)

project(mobileEsp VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 🔴 ИСПРАВЛЕНИЕ 1: Добавлен WebSockets в поиск пакетов
find_package(Qt6 REQUIRED COMPONENTS
    Quick
    WebSockets
)

qt_standard_project_setup(REQUIRES 6.10)

qt_add_executable(appmobileEsp
    main.cpp
)

# 🔴 ИСПРАВЛЕНИЕ 2: Исправлен синтаксис qt_add_qml_module (убран дублирующийся SOURCES)
qt_add_qml_module(appmobileEsp
    URI mobileEsp
    VERSION 1.0
    QML_FILES
        Main.qml
    SOURCES
        esp32controller.h
        esp32controller.cpp
)

set_target_properties(appmobileEsp PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

# 🔴 ИСПРАВЛЕНИЕ 3: Добавлен Qt6::WebSockets в линковку
target_link_libraries(appmobileEsp
    PRIVATE Qt6::Quick Qt6::WebSockets
)

install(TARGETS appmobileEsp
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)