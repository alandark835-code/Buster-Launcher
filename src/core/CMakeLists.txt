# Core module - Buster Launcher

add_library(buster_core STATIC
    ModuleRegistry.cpp
    ConfigManager.cpp
    Logger.cpp
    DatabaseManager.cpp
    TaskManager.cpp
    Version.cpp
)

target_include_directories(buster_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_BINARY_DIR}/generated
)

target_link_libraries(buster_core PUBLIC
    Qt6::Core
    Qt6::Sql
    Qt6::Concurrent
)
