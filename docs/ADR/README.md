# ADRs (Architecture Decision Records)

## ADR-0001: Uso de Qt 6 para la interfaz de usuario

**Fecha**: 2026-12-22
**Estado**: Aceptado
**Contexto**: Se necesita un framework para crear la interfaz de usuario de Buster Launcher en Windows.

**Decisión**: Usar Qt 6 (módulos Core, Gui, Widgets, Sql, Network, Concurrent).

**Consequencias**:
- ✅ Madurez, documentación extensa, buena integración con SQLite
- ✅ Soporte multiplataforma (futura portabilidad)
- ✅ Licencia LGPL/v3 comercial-friendly
- ⚠️ Peso en memoria (mitigado con carga diferida)
- ⚠️ Requiere distribuir DLLs de Qt con la aplicación

## ADR-0002: Arquitectura modular con contratos explícitos

**Fecha**: 2026-12-22
**Estado**: Aceptado
**Contexto**: El proyecto necesita crecer sin volverse un monolito.

**Decisión**: Implementar un sistema de módulos con interfaz `IModule` versionada y registro centralizado (`ModuleRegistry`).

**Consequencias**:
- ✅ Módulos independently testeables
- ✅ Carga diferida posible
- ✅ Fácil añadir nuevas funcionalidades
- ⚠️ Complejidad inicial mayor
- ⚠️ Necesita disciplina para mantener contratos

## ADR-0003: SQLite como fuente de verdad para datos relacionales

**Fecha**: 2026-12-22
**Estado**: Aceptado
**Contexto**: Se necesitan datos estructurados, consultables y transaccionales.

**Decisión**: Usar SQLite para entidades relacionadas (juegos, perfiles, sesiones) y JSON para configuración.

**Consequencias**:
- ✅ Transacciones ACID
- ✅ Consultas SQL potentes
- ✅ Sin dependencia de servidor
- ✅ Migraciones versionables
- ⚠️ Requiere capa de migración cuidadosa

## ADR-0004: CMake como sistema de compilación

**Fecha**: 2026-12-22
**Estado**: Aceptado
**Contexto**: Se necesita un build system multiplataforma y modern.

**Decisión**: Usar CMake 3.21+ con presets para Windows MSVC y Linux GCC.

**Consequencias**:
- ✅ Estándar de facto en C++
- ✅ Integración nativa con Qt6
- ✅ Soporte para vcpkg
- ✅ Generación de proyectos para MSVC
- ⚠️ Configuración inicialverbosa
