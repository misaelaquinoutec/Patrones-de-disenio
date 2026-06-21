# Patrones de diseño

Este proyecto aplica tres patrones para desacoplar responsabilidades:

- **Strategy**: separa la lógica de ordenación de la lista de gastos. Gracias a `sort_with`, el código cliente puede elegir distintos criterios de comparación sin modificar el flujo principal.
- **Factory Method**: centraliza la creación de exportadores (`CsvExporter`, `JsonExporter`, `TextExporter`). Así, el programa no necesita `if`/`else` para decidir qué formato usar.
- **Decorator**: permite añadir comportamiento adicional sobre un exportador sin cambiar su interfaz. `AuditedExporter` agrega información de auditoría y `SummaryExporter` agrega el total general.

En resumen, el diseño desacopla:
- el **ordenamiento** (Strategy),
- la **creación del formato de salida** (Factory),
- la **extensión del resultado exportado** (Decorator).
