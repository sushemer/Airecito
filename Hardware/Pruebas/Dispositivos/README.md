# Módulos de prueba de Airecito

Cada carpeta de módulo es un proyecto ESP-IDF independiente. Abra la carpeta del módulo en la terminal, compile, grabe y pruebe ese componente con el ESP32 DevKit V1. El DevKit es la placa de desarrollo común, no un módulo con proyecto propio.

## Componentes por nodo

| Cantidad | Módulo | Función |
|---:|---|---|
| 1 | ESP32 DevKit V1 | Placa que ejecuta el firmware y conecta los módulos. |
| 1 | Sensor SHT31 | Medir temperatura; la humedad no se usará en esta versión. |
| 1 | Pantalla TFT ST7789 | Mostrar información local. |
| 3 | Botones físicos | Encender/apagar y aumentar/disminuir la temperatura. El modo de los botones de temperatura sigue pendiente. |
| 3 | LED emisores IR, cada uno con su resistencia | Transmitir las instrucciones al aire acondicionado. |
| 1 | Adaptador de corriente USB y cable apropiado para el DevKit | Alimentar el nodo desde el enchufe mediante el adaptador. No se abre ni se modifica el adaptador; no requiere firmware de prueba propio. |

## Proyectos ESP-IDF

- [SHT31](SHT31/README.md): lectura de temperatura por I²C y validación CRC.
- [Pantalla ST7789](Pantalla/README.md): patrón de colores por SPI.
- [Botones](Botones/README.md): pulsación y liberación de tres entradas con antirrebote.
- [Emisores infrarrojos](Emisores_IR/README.md): ráfaga de diagnóstico con portadora de 38 kHz.

Todos los proyectos se prepararon para ESP-IDF 5.3.1 o posterior y el objetivo ESP32 clásico. Sus pines son iniciales de prueba y se pueden ajustar al montaje. Cada carpeta contiene `CMakeLists.txt`, `sdkconfig.defaults`, `main/main.c` y las instrucciones de compilación.

## Orden sugerido

1. Pruebe cada módulo por separado con el adaptador USB y el DevKit.
2. Anote los GPIO y voltajes reales en la ficha del módulo.
3. Integre módulos de uno en uno y vuelva a revisar estabilidad y alimentación.

Las mediciones de voltaje se hacen con multímetro. No se incluye un firmware separado para alimentación porque el nodo usa un adaptador USB comercial.
