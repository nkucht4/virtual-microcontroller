file(GLOB CONTROLLERS_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

add_library(vmcu_controllers STATIC
    ${CONTROLLERS_SOURCES}
)

target_include_directories(vmcu_controllers PUBLIC ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(vmcu_controllers PUBLIC vmcu_hardware)