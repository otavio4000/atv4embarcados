#include <zephyr/kernel.h>

extern void sntp_client_start(void);
extern void logger_start(void);
extern void application_start(void);

int main(void) {
    sntp_client_start();
    logger_start();
    application_start();
    return 0;
}
