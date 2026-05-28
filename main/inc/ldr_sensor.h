#ifndef LDR_SENSOR_H
#define LDR_SENSOR_H

#include <stdint.h>
#include <stdbool.h>

// Init ADC
void ldr_init(void);

// Leer LDR y promediar
bool ldr_leer(uint16_t *valor_out);

#endif // LDR_SENSOR_H
