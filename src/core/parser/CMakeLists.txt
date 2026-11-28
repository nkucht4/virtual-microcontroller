add_library(vmcu_parser STATIC
    command.cpp
    parser.cpp
)
target_include_directories(vmcu_parser PUBLIC ${PROJECT_SOURCE_DIR}/src)
target_link_libraries(vmcu_parser PUBLIC vmcu_hardware)
