# Changelog

Todos los cambios notables de Buster Launcher se documentarán en este archivo.

El formato está basado en [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
y este proyecto sigue [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [0.1.0] - 2026-12-22

### Añadido
- Estructura inicial del proyecto con CMake
- Núcleo C++ conModuleRegistry, ConfigManager, DatabaseManager, Logger, TaskManager
- Interfaz de usuario básica con Qt 6 (MainWindow, Sidebar, TopBar)
- Sistema de temas (oscuro/claro)
- Base de datos SQLite con migraciones
- Configuración JSON versionada
- Pruebas unitarias básicas
- Documentación técnica (ARQUITECTURA.md, BUILD.md, ADR)
- Configuración CI/CD con GitHub Actions
- Templates de PR y guía de contribucion

### Seguridad
- Logs sin datos sensibles
- Configuración local sin telemetría

## [Unreleased]

### Planeado (Fase 1 - Fundamentos)
- Completar tests unitarios
- Implementar sistema de plugins modular
- Añadir más views a la biblioteca
- Optimizar consumo de memoria
