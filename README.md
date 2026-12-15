# 🌡️ Termómetro con Raspberry Pi Pico y Zephyr

Proyecto en C sobre **Zephyr RTOS** que lee el sensor de temperatura
interno de la Raspberry Pi Pico, envía la lectura por USB y usa el LED
de la placa como indicador.

## Qué hace
- Lee la temperatura del chip (sensor interno del RP2040)
- La muestra por consola USB (CDC ACM), visible con PuTTY u otro terminal serie
- El LED parpadea según la temperatura:
  - 1 vez → menos de 25 °C
  - 2 veces → entre 25 y 30 °C
  - 3 veces → 30 °C o más

## Estructura
| Archivo | Función |
|---|---|
| `src/main.c` | Programa principal |
| `src/sensor.c / .h` | Lectura del sensor de temperatura |
| `src/led.c / .h` | Control del LED |
| `CMakeLists.txt` | Configuración de compilación |
| `prj.conf` | Opciones de Zephyr (GPIO, ADC, sensor) |
| `app.overlay` | Activa el ADC y el sensor en el devicetree |

## Requisitos
- Raspberry Pi Pico
- Zephyr 4.5 con `west` y el Zephyr SDK

## Compilar
    west build -p always -b rpi_pico . -S cdc-acm-console

## Cargar en la Pico
1. Conecta la Pico manteniendo pulsado BOOTSEL
2. Copia `build/zephyr/zephyr.uf2` a la unidad RPI-RP2
3. Abre un terminal serie en el puerto COM de la Pico a 115200 baudios

## Ejemplo de salida
    *** Booting Zephyr OS build v4.5.0 ***
    Temperatura: 18.28 C
    Temperatura: 17.70 C

## Nota
El sensor mide la temperatura **del chip**, no la del ambiente, y no es
muy preciso. Para medir la temperatura de la habitación haría falta un
sensor externo.