# Tests - Buster Launcher

find_package(Qt6 REQUIRED COMPONENTS Test)

add_executable(buster_core_tests
    TestConfigManager.cpp
    TestDatabaseManager.cpp
    TestLogger.cpp
    TestModuleRegistry.cpp
)

target_link_libraries(buster_core_tests PRIVATE
    Qt6::Core
    Qt6::Sql
    Qt6::Test
    buster_core
)

add_test(NAME buster_core_tests COMMAND buster_core_tests)
