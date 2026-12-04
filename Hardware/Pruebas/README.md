# Pruebas de Airecito

## Módulos del nodo

Los proyectos ESP-IDF independientes para los periféricos están en [`Dispositivos/README.md`](Dispositivos/README.md). Cada carpeta de componente es también la raíz de su proyecto: tiene instrucciones, `CMakeLists.txt`, `sdkconfig.defaults` y `main/main.c`.

## Comunicación

- [`Comunicación/Wifi/`](Comunicación/Wifi/): prueba de Wi-Fi/TCP con ESP-IDF.
- [`Comunicación/ESP-NOW/`](Comunicación/ESP-NOW/): pruebas de comunicación ESP-NOW.

## Infrarrojo

- [`RyE/`](RyE/): captura y emisión infrarroja, incluidas las pruebas anteriores.

Las salidas de compilación y configuraciones locales se excluyen mediante el `.gitignore` de la raíz. Se conservan `sdkconfig.defaults` y `dependencies.lock` para que el proyecto pueda reconstruirse con sus ajustes y dependencias definidos.
