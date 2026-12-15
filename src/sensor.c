#include "sensor.h"

static const struct device *const temp_dev = DEVICE_DT_GET(DT_NODELABEL(die_temp));

int sensor_iniciar(void) {
    if (!device_is_ready(temp_dev)) {
        return -1;
    }
    return 0;
}

int sensor_leer_temperatura(struct sensor_value *val) {
    int ret = sensor_sample_fetch(temp_dev);
    if (ret != 0) {
        return ret;
    }
    return sensor_channel_get(temp_dev, SENSOR_CHAN_DIE_TEMP, val);
}