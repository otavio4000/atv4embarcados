#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/net/socket.h>
#include <zephyr/net/sntp.h>
#include <zephyr/net/net_ip.h>
#include "time_msg.h"

LOG_MODULE_REGISTER(sntp_cli, LOG_LEVEL_INF);

#define SNTP_PORT 123

static void sntp_client_thread(void *a, void *b, void *c) {
    for (;;) {
        struct sockaddr_storage sa = {0};
        socklen_t sa_len = 0;

#if defined(CONFIG_NET_IPV6)
        struct sockaddr_in6 *sin6 = (struct sockaddr_in6 *)&sa;
        sin6->sin6_family = AF_INET6;
        sin6->sin6_port = htons(SNTP_PORT);
        if (net_addr_pton(AF_INET6, CONFIG_APP_SNTP_SERVER, &sin6->sin6_addr) == 1) {
            sa_len = sizeof(struct sockaddr_in6);
        }
#endif
#if defined(CONFIG_NET_IPV4)
        if (sa_len == 0) {
            struct sockaddr_in *sin = (struct sockaddr_in *)&sa;
            sin->sin_family = AF_INET;
            sin->sin_port = htons(SNTP_PORT);
            if (net_addr_pton(AF_INET, CONFIG_APP_SNTP_SERVER, &sin->sin_addr) == 1) {
                sa_len = sizeof(struct sockaddr_in);
            }
        }
#endif
        if (sa_len == 0) {
            LOG_WRN("Endereço SNTP inválido: %s", CONFIG_APP_SNTP_SERVER);
            k_sleep(K_SECONDS(CONFIG_APP_SNTP_POLL_INTERVAL_SEC));
            continue;
        }

        int64_t epoch_s = 0;
        int rc = sntp_simple((struct sockaddr *)&sa, sa_len,
                             CONFIG_APP_SNTP_TIMEOUT_MS, &epoch_s);

        if (rc == 0 && epoch_s > 0) {
            time_t t = (time_t)epoch_s;
            struct tm out_tm;
            gmtime_r(&t, &out_tm);

            struct time_msg msg = {
                .epoch_ms = epoch_s * 1000LL,
                .tm_val = out_tm,
                .valid = true,
            };
            zbus_chan_pub(&time_channel, &msg, K_FOREVER);
            LOG_INF("SNTP ok: %lld ms", msg.epoch_ms);
        } else {
            LOG_WRN("SNTP falha rc=%d", rc);
        }

        k_sleep(K_SECONDS(CONFIG_APP_SNTP_POLL_INTERVAL_SEC));
    }
}

K_THREAD_STACK_DEFINE(sntp_stack, 2048);
static struct k_thread sntp_tid;

void sntp_client_start(void) {
    k_thread_create(&sntp_tid, sntp_stack, K_THREAD_STACK_SIZEOF(sntp_stack),
                    sntp_client_thread, NULL, NULL, NULL,
                    K_PRIO_COOP(8), 0, K_NO_WAIT);
    k_thread_name_set(&sntp_tid, "sntp_client");
}
