# Examen 4 — Variante C: Monitoreo de Luminosidad
**Práctica 3er EDC — Sistemas Embebidos II**
**Susann Baldiviezo C.**

---

## ¿Qué hace el sistema?

Este proyecto implementa un sistema embebido basado en **coprocesamiento** utilizando comunicación I2C. 

```text
[Módulo LDR]
   AO (analógico)
      │
      ▼
[ESP32 — Esclavo I2C  dir=0x42]          
   • Inicializa el sensor LDR en GPIO 34
   • Lee ADC cada 1 segundo, promedia 4 lecturas
   • Valida que no esté saturado (0 o 4095)
   • Almacena la última lectura válida internamente
   • Espera solicitudes de la RPi
      │
      │  2 bytes I2C (big-endian)
      │
      ▼
[Raspberry Pi — Maestra I2C]             
   • Solicita datos al ESP32 cada 2 segundos
   • Decodifica el valor ADC
   • Agrega fecha y hora a cada muestra
   • Clasifica: OSCURO / NORMAL / MUY_ILUMINADO
   • Guarda CSV con timestamp
   • Genera gráfica PNG al detener
```

> **Arquitectura de coprocesamiento requerida por la consigna:**
> El ESP32 se encarga exclusivamente de la adquisición y preparación de datos; la Raspberry Pi realiza el procesamiento, almacenamiento y visualización. La RPi **no** lee el sensor directamente — toda la información viaja a través del bus I2C.

---

## Estructura del proyecto

```text
05-Examen_04/
├── CMakeLists.txt              ← raíz del proyecto ESP-IDF
├── main/
│   ├── inc/                    ← CABECERAS (.h)
│   │   ├── config.h            ← pines, dirección I2C, intervalos
│   │   ├── ldr_sensor.h        ← interfaz del módulo LDR
│   │   └── i2c_esclavo.h       ← interfaz del módulo I2C esclavo
│   ├── src/                    ← IMPLEMENTACIONES (.c)
│   │   ├── ldr_sensor.c        ← lectura ADC con promedio y validación
│   │   └── i2c_esclavo.c       ← driver I2C esclavo
│   ├── esp32_ldr.c             ← app_main + tarea FreeRTOS
│   └── CMakeLists.txt
├── rpi/
│   └── lector_ldr.py           ← script Python para la Raspberry Pi
└── README.md
```

---

## Formato de datos I2C 

El ESP32 transmite el valor ADC como **2 bytes en formato big-endian**:

| Byte   | Contenido       | Ejemplo (ADC=2345) |
|--------|-----------------|--------------------|
| byte 0 | Byte alto (MSB) | `0x09`               |
| byte 1 | Byte bajo (LSB) | `0x29`               |

Reconstrucción matemática en la Raspberry Pi:
```python
adc = (byte_alto << 8) | byte_bajo
# Ejemplo: (0x09 << 8) | 0x29 = 2304 + 41 = 2345
```

---

## Clasificación de estados y calibración

Basado en pruebas empíricas con el hardware, el módulo LDR presenta una relación inversa (a mayor luz, menor resistencia y por ende, menor valor ADC leído). Los umbrales definidos en `lector_ldr.py` son:

| Condición           | Estado        | Significado              |
|---------------------|---------------|--------------------------|
| `ADC < 800`           | **MUY_ILUMINADO** | Luz directa o linterna  |
| `800 <= ADC < 1800`   | **NORMAL**        | Iluminación ambiente    |
| `ADC >= 1800`         | **OSCURO**        | Sensor tapado por completo |

---

## Archivos generados automáticamente

Al detener el script en la Raspberry Pi con `Ctrl+C` luego de recolectar al menos 30 muestras, se generan automáticamente dos archivos como evidencia de funcionamiento:

1. **registro_YYYY-MM-DD.csv**: Contiene el historial completo con columnas `fecha_hora`, `adc` y `estado`.
2. **grafica_YYYY-MM-DD.png**: Gráfico visual (generado de forma *headless* con `matplotlib`) mostrando la serie temporal, los puntos medidos codificados por color según su estado, y las líneas de límite de los umbrales.
