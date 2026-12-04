# Acuerdo de integración Web ↔ Hardware

Este documento es el límite entre las áreas: cada equipo mantiene su propio código y coordina aquí los cambios que afectan a ambos. Los puntos “pendientes” no son requisitos acordados.

## Responsabilidades

- **Web:** interfaz y servicios web/API; muestra datos y solicita acciones usando el contrato acordado.
- **Hardware:** nodo ESP32, sensores, pantalla, botones, emisores IR, alimentación y firmware ESP-IDF.
- **Ambos:** definir el contrato, probar los casos de integración y registrar aquí los acuerdos antes de implementarlos en sus áreas.

## Contexto confirmado

- Cada nodo usa un ESP32 DevKit V1.
- El SHT31 mide temperatura y humedad, pero el proyecto solo utilizará y reportará temperatura.
- Cada nodo tendrá pantalla ST7789, tres botones físicos, tres LED emisores IR (cada uno con resistencia) y adaptador de corriente USB.
- Los botones son para encendido/apagado y aumentar/disminuir temperatura. Sigue pendiente qué modo del aire usarán los botones de temperatura.
- El control infrarrojo del aire requiere enviar un estado completo. El nodo no recibe confirmación del aire de que haya aplicado la orden; la web no debe presentar la última orden enviada como estado real confirmado.
- Hay prototipos de Wi-Fi/TCP y ESP-NOW dentro de `Hardware/Pruebas/`. Son pruebas, no una selección del transporte final.

## Decisiones compartidas pendientes

| Tema | Estado | Decisión acordada |
|---|---|---|
| Transporte entre servidor y nodo (Wi-Fi/TCP, ESP-NOW u otro) | Pendiente | |
| Dónde se ejecuta el servidor y cómo alcanza los nodos | Pendiente | |
| Identificador y asignación de cada nodo/salón | Pendiente | |
| Formato y versión de los mensajes | Pendiente | |
| Comandos de aire: encendido, modo, temperatura y demás campos soportados | Pendiente | |
| Telemetría: temperatura, disponibilidad y frecuencia de reporte | Pendiente | |
| Confirmaciones, reintentos, tiempo de espera y comportamiento sin conexión | Pendiente | |
| Autenticación, credenciales y manejo de secretos | Pendiente | |
| Qué modo aplican los botones físicos de temperatura | Pendiente | |
| Qué muestra la web como medición, última orden y disponibilidad | Pendiente | |

## Registro de acuerdos

Antes de cambiar el formato o comportamiento de la integración, anoten aquí:

- **Fecha y versión del acuerdo:**
- **Decisión:**
- **Impacto en Web:**
- **Impacto en Hardware:**
- **Responsables de actualizar cada área:**
- **Cómo se verificará la integración:**
