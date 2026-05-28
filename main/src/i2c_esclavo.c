#include "i2c_esclavo.h"
#include "config.h"
#include "driver/i2c.h"
#include "esp_log.h"

static const char *TAG = "I2C_ESC";

void i2c_esclavo_init(void)
{
    i2c_config_t conf = {
        .mode                = I2C_MODE_SLAVE,
        .sda_io_num          = I2C_SDA_GPIO,
        .scl_io_num          = I2C_SCL_GPIO,
        .sda_pullup_en       = GPIO_PULLUP_ENABLE,
        .scl_pullup_en       = GPIO_PULLUP_ENABLE,
        .slave.addr_10bit_en = 0,
        .slave.slave_addr    = I2C_ESCLAVO_ADDR,
        .slave.maximum_speed = 100000,
    };
    ESP_ERROR_CHECK(i2c_param_config(I2C_PORT, &conf));
    ESP_ERROR_CHECK(i2c_driver_install(I2C_PORT, I2C_MODE_SLAVE,
                                       I2C_RX_BUF, I2C_TX_BUF, 0));

    ESP_LOGI(TAG, "I2C esclavo listo  dir=0x%02X  SDA=GPIO%d  SCL=GPIO%d",
             I2C_ESCLAVO_ADDR, I2C_SDA_GPIO, I2C_SCL_GPIO);
}

void i2c_esclavo_actualizar(uint16_t valor)
{
    // Buffer datos I2C (2 bytes, big-endian)
    i2c_reset_tx_fifo(I2C_PORT); // Limpiar FIFO TX

    uint8_t datos[2] = {
        (valor >> 8) & 0xFF,
        (valor     ) & 0xFF,
    };

    int escritos = i2c_slave_write_buffer(I2C_PORT, datos, sizeof(datos),
                                          pdMS_TO_TICKS(10));
    if (escritos != sizeof(datos)) {
        ESP_LOGW(TAG, "Buffer TX no pudo escribir (%d escrito)", escritos);
    }
}

