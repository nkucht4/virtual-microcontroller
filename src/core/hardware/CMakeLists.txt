file(GLOB HARDWARE_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

add_library(vmcu_hardware STATIC
    ${HARDWARE_SOURCES}
)

target_include_directories(vmcu_hardware PUBLIC ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(vmcu_hardware PUBLIC Boost::headers)