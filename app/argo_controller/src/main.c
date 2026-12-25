#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(argo_controller, LOG_LEVEL_INF);

int main(void)
{
    LOG_INF("Argo Controller starting...");

    while (1) {
        k_sleep(K_MSEC(1000));
    }

    return 0;
}
