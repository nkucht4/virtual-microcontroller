add_subdirectory(core)
add_subdirectory(ui)

add_executable(vmcu main.cpp)
target_link_libraries(vmcu PRIVATE vmcu_ui)