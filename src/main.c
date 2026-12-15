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
        int32_t temp;

        if (sensor_leer_temperatura(&temp) == 0) {
            int entero = temp / 1000;
            int decimales = (temp < 0 ? -temp : temp) % 1000 / 10;
            printk("Temperatura: %d.%02d C\n", entero, decimales);

            int parpadeos;
            if (temp < 25000)       parpadeos = 1;
            else if (temp < 30000)  parpadeos = 2;
            else                    parpadeos = 3;

            led_parpadear(parpadeos, 150);
        }
        k_msleep(2000);
    }
    return 0;
}