# Módulo de pantalla ST7789 — prueba ESP-IDF

Proyecto autónomo que inicializa la pantalla TFT por SPI y alterna seis colores sólidos. Sirve para revisar conexión, brillo, color, área visible y orientación antes de diseñar la interfaz del nodo.

## Contenido del módulo

- `CMakeLists.txt`: proyecto ESP-IDF.
- `sdkconfig.defaults`: objetivo ESP32 y monitor serial a 115200 baudios.
- `main/main.c`: inicialización SPI/ST7789 y patrón de color.

## Cableado inicial

| Pantalla ST7789 | ESP32 DevKit V1 |
|---|---|
| SCL/SCK | GPIO18 |
| SDA/MOSI | GPIO23 |
| CS | GPIO27 |
| DC/A0 | GPIO16 |
| RES/RST | GPIO17 |
| BL/LED | GPIO4, solo si la entrada de backlight del módulo admite control lógico |
| GND | GND |
| VCC | 3V3, salvo que el módulo indique otro voltaje |

Estos son pines de ejemplo; ajuste al módulo real. El código inicia en 240×320. Cambie `LCD_H_RES`/`LCD_V_RES` si la resolución es otra. `LCD_BL_ON_LEVEL` permite invertir la polaridad del backlight. Algunos módulos usan offsets o requieren ajustes de color/orientación propios.

## Ejecutar

Con ESP-IDF 5.3.1 o posterior, ejecute desde esta carpeta:

```powershell
idf.py set-target esp32
idf.py build
idf.py -p COMx flash monitor
```

Cambie `COMx` por el puerto de la placa. Cierre el monitor con `Ctrl+]`. Se espera que la pantalla alterne rojo, verde, azul, blanco, negro y amarillo. Si queda en blanco, revise primero alimentación, pinout, backlight y resolución.

## Registrar resultado

- Modelo, resolución y voltaje del módulo:
- GPIO usados y polaridad del backlight:
- Colores/área visible/orientación observados:
- Errores o calentamiento:
- Resultado de la prueba:

## Referencias

- [Ejemplo SPI LCD de Espressif para ESP-IDF 5.3.1](https://github.com/espressif/esp-idf/tree/v5.3.1/examples/peripherals/lcd/spi_lcd_touch).
- [API LCD de ESP-IDF 5.3.1](https://docs.espressif.com/projects/esp-idf/en/v5.3.1/esp32/api-reference/peripherals/lcd.html), que incluye el driver ST7789.
