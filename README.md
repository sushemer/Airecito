# Airecito

Repositorio organizado por las áreas que trabajan en el proyecto.

## Áreas

- [`Web/`](Web/README.md): interfaz web y servicios web/API. La implementación productiva aún no está en este repositorio.
- [`Hardware/`](Hardware/README.md): nodos ESP32, cableado, circuitos, firmware embebido y pruebas físicas.
- [`Documentacion/`](Documentacion/README.md): contexto común y acuerdos de integración entre Web y Hardware.

## Cómo colaborar

Cada equipo trabaja dentro de su área. Antes de cambiar cómo la web se comunica con los nodos, actualicen juntos el [acuerdo de integración](Documentacion/Integracion.md). Las pruebas actuales son experimentales; no representan por sí solas decisiones finales de arquitectura.

Para ramas, commits, solicitudes de cambio y revisión, sigan [CONTRIBUTING.md](CONTRIBUTING.md). El trabajo se integra primero en `test` y pasa a `main` mediante Pull Request cuando esté revisado.
