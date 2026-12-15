#ifndef SENSOR_H
#define SENSOR_H

#include <stdint.h>

int sensor_iniciar(void);
int sensor_leer_temperatura(int32_t *mili_grados);

#endif