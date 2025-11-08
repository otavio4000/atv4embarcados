#pragma once
#include <zephyr/kernel.h>
#include <zephyr/zbus/zbus.h>
#include <time.h>
#include <stdbool.h>
#include <stdint.h>

struct time_msg {
    int64_t epoch_ms;
    struct tm tm_val;   /* UTC */
    bool valid;
};

ZBUS_CHAN_DECLARE(time_channel);

/* Subscribers exportados */
extern struct zbus_observer logger_sub;
extern struct zbus_observer app_sub;
