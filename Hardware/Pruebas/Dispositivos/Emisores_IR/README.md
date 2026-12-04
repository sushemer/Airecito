# Módulo de emisores infrarrojos — prueba ESP-IDF

Proyecto autónomo para comprobar los tres LED emisores IR del nodo. El firmware produce una ráfaga de diagnóstico con portadora de 38 kHz cada dos segundos. **La ráfaga no es una orden para el aire acondicionado.**

## Contenido del módulo

- `CMakeLists.txt`: proyecto ESP-IDF.
- `sdkconfig.defaults`: objetivo ESP32 y monitor serial a 115200 baudios.
- `main/main.c`: emisor de diagnóstico mediante RMT.

## Conexión

- GPIO32 va a la etapa de manejo de los emisores; no conecte los LED IR directamente a ese GPIO.
- Cada LED tiene su propia resistencia serie.
- Use el controlador y los voltajes adecuados al circuito real. La corriente de las tres ramas debe quedar dentro de los límites de la fuente y los controladores.
- Para revisar cada LED, cubra o desconecte temporalmente los otros emisores y use un receptor IR. Después verifique los tres juntos.

El GPIO, la frecuencia y la ráfaga se pueden cambiar en `main/main.c`. Esta prueba no reemplaza las capturas del control Midea que están en `../../RyE`.

## Ejecutar

Con ESP-IDF 5.3.1 o posterior, ejecute desde esta carpeta:

```powershell
idf.py set-target esp32
idf.py build
idf.py -p COMx flash monitor
```

Cambie `COMx` por el puerto de la placa. Cierre el monitor con `Ctrl+]`. El monitor anunciará cada ráfaga; verifique su recepción con un receptor IR.

## Registrar resultado

- Modelo/longitud de onda de LED 1, 2 y 3:
- Resistencia y circuito controlador por rama:
- Voltaje usado:
- Resultado individual y de los tres emisores:
- Distancia/receptor IR y observaciones:
- Resultado de la prueba:

## Referencias

- [RMT de ESP-IDF 5.3.1](https://docs.espressif.com/projects/esp-idf/en/v5.3.1/esp32/api-reference/peripherals/rmt.html): transmisión temporizada y portadora.
- [Ejemplos RMT de Espressif para ESP-IDF 5.3.1](https://github.com/espressif/esp-idf/tree/v5.3.1/examples/peripherals/rmt).
