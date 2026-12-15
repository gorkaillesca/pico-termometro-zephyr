#include "led.h"
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

int led_iniciar(void) {
    if (!gpio_is_ready_dt(&led)) {
        return -1;
    }
    return gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
}

void led_parpadear(int veces, int ms) {
    for (int i = 0; i < veces; i++) {
        gpio_pin_set_dt(&led, 1);
        k_msleep(ms);
        gpio_pin_set_dt(&led, 0);
        k_msleep(ms);
    }
}