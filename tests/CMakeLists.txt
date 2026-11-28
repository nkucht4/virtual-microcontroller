include(Catch)

file(GLOB TEST_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/test_*.cpp"
)

add_executable(vmcu_tests ${TEST_SOURCES})

target_link_libraries(vmcu_tests PRIVATE
    vmcu_parser
    vmcu_controllers
    Catch2::Catch2WithMain
)

catch_discover_tests(vmcu_tests)