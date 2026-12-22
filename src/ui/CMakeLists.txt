# UI module - Buster Launcher

add_library(buster_ui STATIC
    MainWindow.cpp
    SidebarWidget.cpp
    TopBarWidget.cpp
    ThemeManager.cpp
)

target_include_directories(buster_ui PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(buster_ui PUBLIC
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    buster_core
)
