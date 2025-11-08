#include <zephyr/zbus/zbus.h>
#include "time_msg.h"

/* Fila dos subscribers */
ZBUS_SUBSCRIBER_DEFINE(logger_sub, 4);
ZBUS_SUBSCRIBER_DEFINE(app_sub, 4);

/* Canal de tempo */
ZBUS_CHAN_DEFINE(time_channel,
    struct time_msg,
    NULL, NULL,
    ZBUS_OBSERVERS(logger_sub, app_sub),
    ZBUS_MSG_INIT()
);
