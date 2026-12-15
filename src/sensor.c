#include "sensor.h"
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>

#define MUESTRAS     50   // número de lecturas a promediar
#define AJUSTE_MILI  0    // calibración en milésimas de grado (4000 = +4,0 °C)

static const struct device *const temp_dev = DEVICE_DT_GET(DT_NODELABEL(die_temp));

int sensor_iniciar(void) {
    if (!device_is_ready(temp_dev)) {
        return -1;
    }
    return 0;
}

int sensor_leer_temperatura(int32_t *mili_grados) {
    int64_t total = 0;
    struct sensor_value val;

    for (int i = 0; i < MUESTRAS; i++) {
        int ret = sensor_sample_fetch(temp_dev);
        if (ret != 0) {
            return ret;
        }
        ret = sensor_channel_get(temp_dev, SENSOR_CHAN_DIE_TEMP, &val);
        if (ret != 0) {
            return ret;
        }
        total += sensor_value_to_milli(&val);
    }

    *mili_grados = (int32_t)(total / MUESTRAS) + AJUSTE_MILI;
    return 0;
}