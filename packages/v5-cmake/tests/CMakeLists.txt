cmake_minimum_required(VERSION 4.0)
project(v5-cmake-tests NONE)
find_package(Python3 REQUIRED COMPONENTS Interpreter)
enable_testing()

# CTest schedules independent workflows. Unittest owns assertions and subprocess diagnostics.
foreach(test IN ITEMS test_driver
        test_integration.IntegrationTests.test_argument_errors
        test_integration.IntegrationTests.test_cross_project_and_installed_consumer
        test_integration.IntegrationTests.test_distribution_and_platform_errors
        test_integration.IntegrationTests.test_host_driver_lto_and_independent_library_check
        test_integration.IntegrationTests.test_installed_consumer_reports_missing_requirements
        test_integration.IntegrationTests.test_local_library_and_artifact_rebuilds
        test_integration.IntegrationTests.test_third_party_platform)
    add_test(NAME "${test}" COMMAND "${Python3_EXECUTABLE}" -m unittest -v "${test}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
endforeach()
