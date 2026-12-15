#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include "sensor.h"
#include "led.h"

int main(void) {
    if (sensor_iniciar() != 0) {
        printk("Error: sensor no disponible\n");
        return 0;
    }
    if (led_iniciar() != 0) {
        printk("Error: LED no disponible\n");
        return 0;
    }

    while (1) {
        struct sensor_value temp;

        if (sensor_leer_temperatura(&temp) == 0) {
            printk("Temperatura: %d.%02d C\n", temp.val1, temp.val2 / 10000);

            int parpadeos;
            if (temp.val1 < 25)       parpadeos = 1;
            else if (temp.val1 < 30)  parpadeos = 2;
            else                      parpadeos = 3;

            led_parpadear(parpadeos, 150);
        }
        k_msleep(2000);
    }
    return 0;
}