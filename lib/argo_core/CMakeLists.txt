zephyr_library_named(argo_core)

zephyr_library_sources(
    src/matrix.c
    src/kalman_filter.c
    src/pid_controller.c
    src/navigation.c
)

zephyr_include_directories(include)
