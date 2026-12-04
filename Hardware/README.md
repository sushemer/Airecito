# Área Hardware

Esta carpeta pertenece al equipo Hardware e incluye el diseño físico del nodo y el firmware ESP-IDF que controla directamente sus dispositivos. El equipo Web no necesita editar estos archivos para trabajar en su interfaz.

## Estado actual

El material disponible está en [`Pruebas/`](Pruebas/): proyectos ESP-IDF individuales para SHT31, pantalla ST7789, botones y emisores IR; además de pruebas Wi-Fi, ESP-NOW y captura/emisión infrarroja. Son ensayos y todavía deben validarse con los módulos reales.

Cada nodo previsto usa ESP32 DevKit V1, un sensor SHT31 (se reportará temperatura), una pantalla ST7789, tres botones, tres emisores IR con resistencias y alimentación mediante adaptador USB.

## Límite con Web

El equipo Hardware trabaja en `Hardware/`; el equipo Web en `Web/`. Si un cambio requiere modificar el comportamiento o formato que consume la otra área, primero actualicen el [acuerdo de integración](../Documentacion/Integracion.md). No se debe asumir que los ensayos Wi-Fi/TCP o ESP-NOW ya definieron el transporte final.
