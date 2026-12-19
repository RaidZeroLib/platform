if(DEFINED ENV{CMAKE_TOOLCHAIN_FILE})
    message(FATAL_ERROR "The host subprocess inherited CMAKE_TOOLCHAIN_FILE")
endif()
