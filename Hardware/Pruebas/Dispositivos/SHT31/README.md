# Módulo SHT31 — prueba ESP-IDF

Proyecto autónomo para probar el sensor SHT31 conectado a un ESP32 DevKit V1. Cada dos segundos inicia una medición de alta repetibilidad, valida el CRC de los datos y reporta solo la temperatura. Lee los bytes de humedad para validar su CRC, pero no convierte ni usa ese dato.

## Contenido del módulo

- `CMakeLists.txt`: proyecto ESP-IDF.
- `sdkconfig.defaults`: objetivo ESP32 y monitor serial a 115200 baudios.
- `main/main.c`: controlador I²C y prueba del sensor.

## Cableado inicial

| Módulo SHT31 | ESP32 DevKit V1 |
|---|---|
| VIN/VCC | 3V3 (confirme el voltaje aceptado por su módulo) |
| GND | GND |
| SDA | GPIO21 |
| SCL | GPIO22 |

La dirección inicial del firmware es `0x44`; algunos módulos usan `0x45`. Si cambia, edite `SHT31_I2C_ADDRESS` en `main/main.c`. Los pull-ups I²C del módulo pueden variar; compruebe el montaje.

## Ejecutar

Active el entorno ESP-IDF 5.3.1 o posterior y ejecute estos comandos desde esta carpeta:

```powershell
idf.py set-target esp32
idf.py build
idf.py -p COMx flash monitor
```

Cambie `COMx` por el puerto de la placa. Cierre el monitor con `Ctrl+]`. Se espera un mensaje `Temperatura: ... C` cada dos segundos; fallos I²C o CRC aparecen como error.

## Registrar resultado

- Fecha / módulo y dirección I²C:
- GPIO usados y voltaje:
- Temperaturas observadas / comparación con referencia:
- Errores o desconexiones:
- Resultado de la prueba:

## Referencias

- [Datasheet oficial SHT3x-DIS de Sensirion](https://admin.sensirion.com/media/documents/213E6A3B/63A5A569/Datasheet_SHT3x_DIS.pdf): comando de medición, conversión y CRC.
- [Controlador I²C master de ESP-IDF 5.3.1](https://docs.espressif.com/projects/esp-idf/en/v5.3.1/esp32/api-reference/peripherals/i2c.html).
