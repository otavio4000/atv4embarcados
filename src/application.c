#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include "time_msg.h"

LOG_MODULE_REGISTER(app_mod, LOG_LEVEL_INF);

extern struct zbus_observer app_sub;

static int64_t last_event_epoch_ms = -1;

static void application_thread(void *a, void *b, void *c) {
    for (;;) {
        zbus_sub_wait(&app_sub, K_FOREVER);
        struct time_msg msg;
        zbus_chan_read(&time_channel, &msg, K_NO_WAIT);
        if (!msg.valid) continue;

        if (last_event_epoch_ms < 0) {
            last_event_epoch_ms = msg.epoch_ms;
            LOG_INF("App sincronizado: t0=%lld", last_event_epoch_ms);
            continue;
        }

        int64_t dt = msg.epoch_ms - last_event_epoch_ms;
        /* Exemplo de uso: intervalo desde último evento */
        LOG_INF("Δt=%lld ms desde último evento", dt);
        last_event_epoch_ms = msg.epoch_ms;
    }
}

K_THREAD_STACK_DEFINE(app_stack, 1536);
static struct k_thread app_tid;

void application_start(void) {
    k_thread_create(&app_tid, app_stack, K_THREAD_STACK_SIZEOF(app_stack),
                    application_thread, NULL, NULL, NULL,
                    K_PRIO_COOP(9), 0, K_NO_WAIT);
    k_thread_name_set(&app_tid, "application");
}
