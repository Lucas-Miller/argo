cmake_minimum_required(VERSION 3.20.0)

list(APPEND ZEPHYR_EXTRA_MODULES ${CMAKE_CURRENT_SOURCE_DIR}/../../lib/argo_core)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(argo_core_tests)

target_sources(app PRIVATE
    src/test_matrix.c
    src/test_kalman_filter.c
    src/test_pid_controller.c
    src/test_navigation.c
    src/main.c
)
