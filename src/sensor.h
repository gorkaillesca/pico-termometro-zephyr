#ifndef SENSOR_H
#define SENSOR_H

#include <zephyr/drivers/sensor.h>

int sensor_iniciar(void);
int sensor_leer_temperatura(struct sensor_value *val);

#endif