cmake_minimum_required(VERSION 3.21)

qt_add_executable(VlinuxThemeManager
    main.cpp

    mainwindow.h
    mainwindow.cpp

    themes.h
    themes.cpp
)

target_link_libraries(VlinuxThemeManager
    PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
)

target_include_directories(VlinuxThemeManager
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

set_target_properties(VlinuxThemeManager PROPERTIES
    WIN32_EXECUTABLE ON
    MACOSX_BUNDLE ON
)