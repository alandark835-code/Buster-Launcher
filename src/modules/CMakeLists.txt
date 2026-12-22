# Modules - Buster Launcher

# Product modules will be added here progressively
# Each module should be independent and loadable on demand

add_library(buster_modules STATIC
    ModuleInterface.cpp
)

target_include_directories(buster_modules PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(buster_modules PUBLIC
    Qt6::Core
    buster_core
)
