cmake_minimum_required(VERSION 3.21)

project(BusterLauncher
    VERSION 0.1.0
    DESCRIPTION "Buster Launcher - Modern game library and launcher"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    Sql
    Network
    Concurrent
    Svg
)

# Qt settings
qt_standard_project_setup()
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/src)
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/generated)
include_directories(${CMAKE_BINARY_DIR}/generated)

# Add subdirectories
add_subdirectory(src/core)
add_subdirectory(src/ui)
add_subdirectory(src/modules)

# Main executable
qt_add_executable(BusterLauncher
    src/main.cpp
)

target_link_libraries(BusterLauncher PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
    Qt6::Network
    Qt6::Concurrent
    buster_core
    buster_ui
    buster_modules
)

# Install settings for Windows
if(WIN32)
    set_target_properties(BusterLauncher PROPERTIES
        WIN32_EXECUTABLE TRUE
        MACOSX_BUNDLE FALSE
    )

    install(TARGETS BusterLauncher
        RUNTIME DESTINATION bin
    )

    # Copy Qt DLLs
    install(CODE "\
        include(BundleUtilities)\n
        fixup_bundle(\"${CMAKE_INSTALL_PREFIX}/bin/BusterLauncher.exe\" \"\" \"\")\n
    ")
endif()

# Testing
enable_testing()
add_subdirectory(tests)

# Version info
string(TIMESTAMP BUILD_TIMESTAMP "%Y-%m-%d %H:%M:%S")
configure_file(
    ${CMAKE_SOURCE_DIR}/src/core/Version.h.in
    ${CMAKE_BINARY_DIR}/generated/Version.h
    @ONLY
)
