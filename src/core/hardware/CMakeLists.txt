file(GLOB HARDWARE_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

add_library(vmcu_hardware STATIC
    ${HARDWARE_SOURCES}
)

target_include_directories(vmcu_hardware PUBLIC ${PROJECT_SOURCE_DIR}/src)
file(GLOB BOOST_MODULE_INCLUDE_DIRS CONFIGURE_DEPENDS "${boost_SOURCE_DIR}/libs/*/include")
target_include_directories(vmcu_hardware PUBLIC ${BOOST_MODULE_INCLUDE_DIRS})
target_link_libraries(vmcu_hardware PUBLIC Boost::headers)