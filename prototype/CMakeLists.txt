cmake_minimum_required(VERSION 3.16)
set(CMAKE_AUTORCC ON)


project(qttestm VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Quick)
find_package(Qt6 REQUIRED COMPONENTS QuickControls2)
# find_package(Qt6 REQUIRED COMPONENTS Core5Compat)


# todo: 6.8???
qt_standard_project_setup(REQUIRES 6.5)

qt_add_executable(appqttestm
    main.cpp
)

qt_add_qml_module(appqttestm
    URI qttestm
    VERSION 1.0
    QML_FILES
        Main.qml
        RESOURCES images.qrc
        RESOURCES main.qml.back.md
        QML_FILES CTButton_A.qml
        SOURCES networker.h networker.cpp
        SOURCES listmodel.h listmodel.cpp
        QML_FILES Mainsoc.qml
        SOURCES sigint.h sigint.cpp
        SOURCES constants.h constants.cpp
        SOURCES stream.h stream.cpp
        SOURCES hello hello
        SOURCES jjlkhioji.h
        SOURCES dsfwret.h dsfwret.cpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appqttestm PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appqttestm
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
    # QT_QMLCACHEGEN_DIRECT_CALLS ON
    # QT_QMLCACHEGEN_ARGUMENTS "--direct-calls"
)

# # @todo: rmdir_
# set_target_properties(appqttestm PROPERTIES
#     QT_QMLCACHEGEN_DIRECT_CALLS ON
# )

target_link_libraries(appqttestm
    PRIVATE Qt6::Quick
)
target_link_libraries(appqttestm PRIVATE Qt6::QuickControls2)
# target_link_libraries(appqttestm PRIVATE Qt6::Core5Compat)

include(GNUInstallDirs)
install(TARGETS appqttestm
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

include_directories(${CMAKE_SOURCE_DIR}/rapidjson/include)

