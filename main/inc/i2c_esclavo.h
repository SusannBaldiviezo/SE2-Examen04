#ifndef I2C_ESCLAVO_H
#define I2C_ESCLAVO_H

#include <stdint.h>

// Init I2C esclavo
void i2c_esclavo_init(void);

// Actualizar buffer I2C
void i2c_esclavo_actualizar(uint16_t valor);

#endif // I2C_ESCLAVO_H
