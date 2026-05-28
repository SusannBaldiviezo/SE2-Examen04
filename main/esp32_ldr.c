// ESP32 -- Variante C: Monitoreo de Luminosidad
// Sensor : LDR (GPIO 34)
// Rol    : Esclavo I2C (addr 0x42)
// Practica 3er EDC -- Sistemas Embebidos II

#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "config.h"
#include "ldr_sensor.h"
#include "i2c_esclavo.h"

static const char *TAG = "MAIN";

// Tarea: Leer LDR y actualizar I2C
static void tarea_ldr(void *param)
{
    uint16_t ultimo_valido = 0;
    bool     tiene_valor   = false;

    while (1) {
        uint16_t valor;

        if (ldr_leer(&valor)) {
            ultimo_valido = valor;
            tiene_valor   = true;
            ESP_LOGI(TAG, "LDR ADC = %4u", valor);
        } else if (tiene_valor) {
            ESP_LOGW(TAG, "Lectura invalida -- manteniendo ultimo: %u", ultimo_valido);
        } else {
            ESP_LOGW(TAG, "Sin lectura valida todavia");
        }

        if (tiene_valor) {
            i2c_esclavo_actualizar(ultimo_valido);
        }

        vTaskDelay(pdMS_TO_TICKS(INTERVALO_MS));
    }
}

// Main
void app_main(void)
{
    ESP_LOGI(TAG, "========================================");
    ESP_LOGI(TAG, "  ESP32 -- Luminosidad LDR              ");
    ESP_LOGI(TAG, "  Esclavo I2C  addr: 0x%02X            ", I2C_ESCLAVO_ADDR);
    ESP_LOGI(TAG, "  SDA=GPIO%d  SCL=GPIO%d  LDR=GPIO34  ",
             I2C_SDA_GPIO, I2C_SCL_GPIO);
    ESP_LOGI(TAG, "========================================");

    ldr_init();
    i2c_esclavo_init();

    xTaskCreate(tarea_ldr, "tarea_ldr", 4096, NULL, 5, NULL);

    ESP_LOGI(TAG, "Sistema listo -- esperando solicitudes I2C de la RPi");
}
