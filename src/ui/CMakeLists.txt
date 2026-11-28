file(GLOB UI_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

add_library(vmcu_ui STATIC
    ${UI_SOURCES}
)

target_include_directories(vmcu_ui PUBLIC ${PROJECT_SOURCE_DIR}/src)

target_link_libraries(vmcu_ui
    PUBLIC
        vmcu_controllers
    PRIVATE
        vmcu_parser
        ftxui::screen
        ftxui::dom
        ftxui::component
)