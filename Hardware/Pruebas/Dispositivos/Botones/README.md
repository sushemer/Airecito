# Módulo de tres botones — prueba ESP-IDF

Proyecto autónomo para observar las pulsaciones y liberaciones de tres botones. Usa entradas GPIO con pull-up interno y antirrebote por software de 40 ms. No envía comandos IR ni decide el modo del aire.

## Contenido del módulo

- `CMakeLists.txt`: proyecto ESP-IDF.
- `sdkconfig.defaults`: objetivo ESP32 y monitor serial a 115200 baudios.
- `main/main.c`: lectura de botones.

## Cableado inicial

Conecte cada botón entre su GPIO y GND:

| Botón | Función | GPIO inicial |
|---:|---|---:|
| 1 | Encendido/apagado | GPIO25 |
| 2 | Aumentar temperatura | GPIO26 |
| 3 | Disminuir temperatura | GPIO27 |

El pull-up interno deja la entrada en nivel alto al soltar el botón y nivel bajo al presionarlo. Si el montaje final usa otros pines, modifique la tabla `buttons` en `main/main.c`.

## Ejecutar

Con ESP-IDF 5.3.1 o posterior, ejecute desde esta carpeta:

```powershell
idf.py set-target esp32
idf.py build
idf.py -p COMx flash monitor
```

Cambie `COMx` por el puerto de la placa. Cierre el monitor con `Ctrl+]`. Pulse y suelte cada botón; se espera una sola línea por transición.

## Registrar resultado

- GPIO y tipo de conexión:
- Pulsaciones fantasma/rebote observados:
- Resultado de botones individualmente y juntos:
- Resultado de la prueba:

El modo usado por los botones de temperatura (modo elegido desde la web o modo fijo) sigue pendiente de definición.

## Referencia

- [GPIO de ESP-IDF 5.3.1](https://docs.espressif.com/projects/esp-idf/en/v5.3.1/esp32/api-reference/peripherals/gpio.html): entradas y pull-ups.
