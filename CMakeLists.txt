cmake_minimum_required(VERSION 3.16)

project(Mediaplayer VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Multimedia core)
# find_package(Qt6 REQUIRED COMPONENTS Core)
# find_package(Qt6 REQUIRED COMPONENTS Core)
# find_package(Qt6 REQUIRED COMPONENTS Core)

#specify taglib paths (for mingw)
set(TAGLIB_INCLUDE_DIR "C:/Program Files (x86)/taglib/include" )
set(TAGLIB_LIBRARY "C:/Program Files (x86)/taglib/lib/libtag.a")

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appMediaplayer
    resource.qrc
    main.cpp

)

qt_add_qml_module(appMediaplayer
    URI Mediaplayer
    VERSION 1.0

    QML_FILES
        Main.qml
        PlayerControl.qml
        MediaData.qml

    RESOURCES
        resource.qrc

    SOURCES
        mediacontroller.h mediacontroller.cpp
        metadataManagement.h metadataManagement.cpp
        Playlistmanager.h Playlistmanager.cpp
        playlistmodel.h playlistmodel.cpp
)


#add include directory
include_directories(${TAGLIB_INCLUDE_DIR})

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appMediaplayer PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appMediaplayer
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appMediaplayer
    PRIVATE Qt6::Quick
    PRIVATE Qt6::Multimedia
    PRIVATE Qt6::Core
    ${TAGLIB_LIBRARY}
)


add_definitions(-DTAGLIB_STATIC)
include(GNUInstallDirs)
install(TARGETS appMediaplayer
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
