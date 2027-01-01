include_guard(DIRECTORY)
add_library(v5::profiler INTERFACE IMPORTED)
target_sources(v5::profiler INTERFACE "${CMAKE_CURRENT_LIST_DIR}/../src/pros.cpp")
target_link_options(v5::profiler INTERFACE
    "LINKER:--wrap=FreeRTOS_Tick_Handler"
    "LINKER:--wrap=user_initialize")
