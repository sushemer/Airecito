# Cómo colaborar en Airecito

Estas reglas aplican a todo el repositorio. La guía busca que Web y Hardware puedan avanzar en paralelo y que las decisiones compartidas no se contradigan.

## 1. Organización del repositorio

- `Web/`: interfaz y servicios/API web.
- `Hardware/`: diseño físico, firmware ESP32, circuitos y pruebas.
- `Documentacion/`: contexto común y acuerdos entre áreas.
- Los proyectos de prueba se conservan separados del firmware que se use como producto. No presentes una prueba como parte validada del sistema.
- No muevas, renombres ni borres material de otra área sin coordinarlo con quienes la mantienen.

## 2. Ramas

`main` conserva la versión estable y `test` integra el trabajo que todavía requiere revisión conjunta o pruebas en el prototipo. Cada cambio se desarrolla en una rama corta creada desde la versión más reciente de `test`:

```text
feature/<número-issue>-<resumen>
fix/<número-issue>-<resumen>
hardware/<número-issue>-<resumen>
software/<número-issue>-<resumen>
docs/<número-issue>-<resumen>
```

Ejemplos: `hardware/12-lectura-sht31`, `software/18-vista-salones`, `docs/7-contrato-telemetria`. Si no hay Issue, omite el número. Usa minúsculas, guiones y nombres breves.

- No creen ramas permanentes `hardware`, `web` o `develop`: se desactualizan y hacen más costosa la integración. `test` sí es una rama de integración compartida.
- Una rama debe resolver un cambio coherente y tener una sola área responsable cuando sea posible.
- Para iniciar trabajo, actualiza `test` y crea tu rama: `git switch test`, `git pull --ff-only`, `git switch -c <rama>`.
- Integra ramas de trabajo por Pull Request hacia `test`. Cuando el conjunto esté revisado y probado, el responsable abre un Pull Request de `test` hacia `main`.
- Al integrar una rama de trabajo, bórrala en GitHub y localmente. Conserva `test` y `main`.
- No fuerces el push de ramas compartidas. Si una rama ya fue publicada, coordina antes de reescribirla.

Las etiquetas recomendadas para Issues y Pull Requests de GitHub son `area: hardware`, `area: web`, `area: integration` y `area: docs`. Añadan además una etiqueta de tipo, por ejemplo `type: feature`, `type: bug` o `type: docs`. Las etiquetas sirven para filtrar y asignar trabajo; los **Git tags** se reservan para identificar versiones publicadas, como `v0.1.0`.

## 3. Commits

Haz commits pequeños que expliquen el cambio. Usa este formato:

```text
<tipo>(<área>): <resumen en imperativo>
```

Tipos sugeridos: `feat`, `fix`, `docs`, `refactor`, `test`, `build`, `chore`. Áreas sugeridas: `web`, `hardware`, `integration`, `docs`.

Ejemplos:

```text
feat(hardware): reporta temperatura del SHT31
docs(integration): aclara respuesta de orden IR
fix(web): muestra nodo sin conexión
```

No incluyas en commits credenciales, contraseñas, tokens, claves Wi-Fi, archivos locales `sdkconfig`, compilaciones, datos personales ni capturas que contengan información sensible. Si un secreto se publicó, quitarlo del último commit no basta: revócalo y reemplázalo.

## 4. Límites entre áreas

- Trabaja dentro de la carpeta de tu área y mantén las decisiones comunes en `Documentacion/Integracion.md`.
- Si un cambio afecta el formato de mensajes, transporte, identificadores, comandos, estados, errores o tiempos de respuesta, primero registra la propuesta en el acuerdo y coordínala con las dos áreas.
- No cambies el contrato compartido de forma unilateral ni uses valores provisionales como si ya fueran definitivos.
- Distingue siempre una orden enviada, una orden recibida por el nodo y el estado físico del aire. El envío IR no confirma que el aire aplicó el cambio.
- Mantén separados los resultados de cada prueba y anota placa, firmware, fecha, condiciones y limitaciones relevantes.

## 5. Pull Requests y revisión

- Abre el Pull Request hacia `test` y completa la plantilla. Para promover una versión integrada, abre un Pull Request de `test` hacia `main`.
- Explica el problema, el alcance, las carpetas afectadas y cómo se revisó el cambio. Para cambios de firmware o circuitos, incluye placa, conexión relevante y resultado observado; para cambios de interfaz, incluye capturas si ayudan.
- Pide revisión a la persona responsable del área. Los cambios que cruzan Web y Hardware necesitan revisión de ambas áreas antes de aceptar el contrato compartido.
- Resuelve los comentarios y actualiza el acuerdo de integración cuando aplique.
- No mezcles una reorganización grande con cambios funcionales sin relación.
- No declares pruebas como exitosas si no se ejecutaron. Si no fue posible probar en hardware real, deja esa limitación explícita.

## 6. Protección recomendada para las ramas compartidas

En Settings → Rules (o Branches), el responsable del repositorio debe añadir reglas para `test` y `main`:

1. Exigir Pull Request para integrar en ambas ramas y bloquear force-push y eliminación.
2. Exigir una aprobación de alguien distinto del autor para Pull Requests hacia `test` y `main`.
3. Para cambios de contrato entre Web y Hardware, pedir revisión de ambas áreas como regla de equipo.
4. Exigir que las conversaciones de revisión estén resueltas.
5. Añadir comprobaciones automáticas obligatorias cuando el repositorio tenga compilaciones o validaciones estables. No configurar un check obligatorio inexistente.

La protección se configura en GitHub y no por este archivo. Hasta que las reglas estén activas, los colaboradores deben seguir el flujo de Pull Request igualmente.
