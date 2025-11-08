#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include "time_msg.h"

LOG_MODULE_REGISTER(app_logger, LOG_LEVEL_INF);

extern struct zbus_observer logger_sub;

static void logger_thread(void *a, void *b, void *c) {
    for (;;) {
        zbus_sub_wait(&logger_sub, K_FOREVER);
        struct time_msg msg;
        zbus_chan_read(&time_channel, &msg, K_NO_WAIT);
        if (!msg.valid) continue;

        LOG_INF("Log @ %04d-%02d-%02d %02d:%02d:%02d UTC (epoch_ms=%lld)",
                msg.tm_val.tm_year + 1900, msg.tm_val.tm_mon + 1, msg.tm_val.tm_mday,
                msg.tm_val.tm_hour, msg.tm_val.tm_min, msg.tm_val.tm_sec, msg.epoch_ms);
    }
}

K_THREAD_STACK_DEFINE(logger_stack, 1536);
static struct k_thread logger_tid;

void logger_start(void) {
    k_thread_create(&logger_tid, logger_stack, K_THREAD_STACK_SIZEOF(logger_stack),
                    logger_thread, NULL, NULL, NULL,
                    K_PRIO_COOP(9), 0, K_NO_WAIT);
    k_thread_name_set(&logger_tid, "logger");
}
