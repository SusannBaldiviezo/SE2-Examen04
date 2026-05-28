#include "ldr_sensor.h"
#include "config.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_log.h"

static const char *TAG = "LDR";
static adc_oneshot_unit_handle_t adc_handle;

void ldr_init(void)
{
    adc_oneshot_unit_init_cfg_t cfg = {
        .unit_id  = LDR_ADC_UNIT,
        .ulp_mode = ADC_ULP_MODE_DISABLE,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&cfg, &adc_handle));

    adc_oneshot_chan_cfg_t chan_cfg = {
        .atten    = LDR_ADC_ATTEN,
        .bitwidth = ADC_BITWIDTH_12,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc_handle, LDR_ADC_CHANNEL, &chan_cfg));

    ESP_LOGI(TAG, "ADC listo  GPIO34 / canal %d  atten DB_12", LDR_ADC_CHANNEL);
}

bool ldr_leer(uint16_t *valor_out)
{
    int suma = 0;
    for (int i = 0; i < MUESTRAS_PROMEDIO; i++) {
        int raw = 0;
        adc_oneshot_read(adc_handle, LDR_ADC_CHANNEL, &raw);
        suma += raw;
    }
    uint16_t promedio = (uint16_t)(suma / MUESTRAS_PROMEDIO);

    // Descartar lecturas invalidas
    if (promedio == 0 || promedio >= 4090) {
        ESP_LOGW(TAG, "Lectura invalida: %u  (descartada)", promedio);
        return false;
    }

    *valor_out = promedio;
    return true;
}
