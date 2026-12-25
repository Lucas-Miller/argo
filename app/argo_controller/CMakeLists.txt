cmake_minimum_required(VERSION 3.20.0)

list(APPEND ZEPHYR_EXTRA_MODULES ${CMAKE_CURRENT_SOURCE_DIR}/../../lib/argo_core)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(argo_controller)

target_sources(app PRIVATE
    src/main.c
)
