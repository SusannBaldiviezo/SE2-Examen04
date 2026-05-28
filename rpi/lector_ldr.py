#!/usr/bin/env python3
"""
RPi -- Maestra I2C -- Variante C: Monitoreo de Luminosidad
Practica 3er EDC -- Sistemas Embebidos II
"""

import smbus2
import csv
import time
import datetime
import signal
import sys

# I2C Config
I2C_BUS    = 1
ESP32_ADDR = 0x42

# Muestreo
INTERVALO_S  = 2
MUESTRAS_MIN = 30

# Umbrales (ADC 12-bit)
# ADC bajo = mucha luz | ADC alto = oscuro
UMBRAL_MUY_ILUMINADO = 800
UMBRAL_OSCURO        = 1800

# Salida
fecha_hoy   = datetime.date.today().isoformat()
ARCHIVO_CSV = f"registro_{fecha_hoy}.csv"
ARCHIVO_PNG = f"grafica_{fecha_hoy}.png"

muestras  = []
corriendo = True
bus       = None


def clasificar(adc: int) -> str:
    if adc < UMBRAL_MUY_ILUMINADO:
        return "MUY_ILUMINADO"
    elif adc < UMBRAL_OSCURO:
        return "NORMAL"
    else:
        return "OSCURO"


def leer_esp32():
    try:
        datos = bus.read_i2c_block_data(ESP32_ADDR, 0, 2)
        return (datos[0] << 8) | datos[1]
    except OSError as e:
        print(f"[ERROR] I2C: {e}")
        return None


def generar_grafica():
    if len(muestras) < 2:
        print("[WARN] Muy pocas muestras para graficar")
        return
    try:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
        import matplotlib.dates as mdates
        from matplotlib.patches import Patch

        tiempos = [m["dt"]     for m in muestras]
        valores = [m["adc"]    for m in muestras]
        estados = [m["estado"] for m in muestras]

        paleta  = {"OSCURO": "#2196F3", "NORMAL": "#4CAF50", "MUY_ILUMINADO": "#FF9800"}
        colores = [paleta[e] for e in estados]

        fig, ax = plt.subplots(figsize=(13, 5))
        ax.plot(tiempos, valores, color="#9E9E9E", linewidth=1.2, label="ADC (0-4095)", zorder=2)
        ax.scatter(tiempos, valores, c=colores, s=25, zorder=3)

        ax.axhline(UMBRAL_MUY_ILUMINADO, color="#FF9800", linestyle="--", linewidth=0.9,
                   label=f"Limite MUY_ILUMINADO ({UMBRAL_MUY_ILUMINADO})")
        ax.axhline(UMBRAL_OSCURO, color="#2196F3", linestyle="--", linewidth=0.9,
                   label=f"Limite OSCURO ({UMBRAL_OSCURO})")

        leyenda_extra = [
            Patch(facecolor="#2196F3", label="OSCURO"),
            Patch(facecolor="#4CAF50", label="NORMAL"),
            Patch(facecolor="#FF9800", label="MUY_ILUMINADO"),
        ]
        h, l = ax.get_legend_handles_labels()
        ax.legend(handles=h + leyenda_extra, loc="upper right", fontsize=8)

        ax.set_title(
            f"Monitoreo de Luminosidad -- Sensor LDR + ESP32 (Esclavo I2C)\n"
            f"Variante C -- Sistemas Embebidos II -- {fecha_hoy}", fontsize=11)
        ax.set_xlabel("Tiempo (HH:MM:SS)")
        ax.set_ylabel("Valor ADC (0 - 4095)\n[mayor valor = mas luz]")
        ax.xaxis.set_major_formatter(mdates.DateFormatter("%H:%M:%S"))
        fig.autofmt_xdate(rotation=35)
        ax.grid(True, alpha=0.3)
        ax.set_ylim(0, 4095)

        plt.tight_layout()
        plt.savefig(ARCHIVO_PNG, dpi=150)
        print(f"[OK] Grafica guardada --> {ARCHIVO_PNG}")
        plt.close()

    except ImportError:
        print("[WARN] Instala matplotlib:  pip install matplotlib")


def detener(sig, frame):
    global corriendo
    corriendo = False


signal.signal(signal.SIGINT,  detener)
signal.signal(signal.SIGTERM, detener)

# Inicio
bus = smbus2.SMBus(I2C_BUS)

print("=" * 52)
print("  RPi -- Maestra I2C -- Luminosidad LDR")
print(f"  Esclavo: 0x{ESP32_ADDR:02X}   Bus: /dev/i2c-{I2C_BUS}")
print(f"  CSV : {ARCHIVO_CSV}")
print(f"  PNG : {ARCHIVO_PNG}")
print(f"  MUY_ILUMINADO < {UMBRAL_MUY_ILUMINADO} | NORMAL < {UMBRAL_OSCURO} | OSCURO")
print("  Ctrl+C para detener y generar grafica")
print("=" * 52)

with open(ARCHIVO_CSV, "w", newline="") as f:
    writer = csv.writer(f)
    writer.writerow(["fecha_hora", "adc", "estado"])

    while corriendo:
        valor = leer_esp32()

        if valor is not None and valor > 0:
            ahora  = datetime.datetime.now()
            estado = clasificar(valor)
            ts_str = ahora.strftime("%Y-%m-%d %H:%M:%S")

            writer.writerow([ts_str, valor, estado])
            f.flush()
            muestras.append({"dt": ahora, "adc": valor, "estado": estado})
            print(f"[{ts_str}]  ADC = {valor:4d}  -->  {estado}")

        time.sleep(INTERVALO_S)

# Resumen
print(f"\nMuestras registradas: {len(muestras)}")
if len(muestras) >= MUESTRAS_MIN:
    print(f"[OK] Minimo de {MUESTRAS_MIN} muestras alcanzado")
else:
    print(f"[WARN] Solo {len(muestras)} muestras -- minimo requerido: {MUESTRAS_MIN}")

generar_grafica()
bus.close()
print("Fin del programa.")
