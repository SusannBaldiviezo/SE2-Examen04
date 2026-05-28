#ifndef CONFIG_H
#define CONFIG_H

// I2C
#define I2C_ESCLAVO_ADDR    0x42
#define I2C_PORT            I2C_NUM_0
#define I2C_SDA_GPIO        21
#define I2C_SCL_GPIO        22
#define I2C_TX_BUF          256
#define I2C_RX_BUF          256

// ADC
// LDR a 3.3V, GPIO 34 (input-only)
#define LDR_ADC_UNIT        ADC_UNIT_1
#define LDR_ADC_CHANNEL     ADC_CHANNEL_6
#define LDR_ADC_ATTEN       ADC_ATTEN_DB_12

// Muestreo
#define MUESTRAS_PROMEDIO   4
#define INTERVALO_MS        1000

#endif // CONFIG_H
