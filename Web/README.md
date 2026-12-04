# Área Web

Esta carpeta pertenece al equipo Web. Aquí irá el código de la interfaz y, si forma parte del proyecto, el servicio/API del lado del servidor.

## Estado

La implementación web productiva todavía no está en este repositorio. No se fija framework, estructura de paquetes ni despliegue hasta que el equipo acuerde esas decisiones.

## Límite con Hardware

El equipo Web trabaja en `Web/`; no modifica el firmware ni los circuitos del ESP32. La integración se realiza mediante el contrato común de [`Documentacion/Integracion.md`](../Documentacion/Integracion.md). Ahí se deben acordar transporte, mensajes, errores y confirmaciones antes de depender de ellos desde la interfaz.
