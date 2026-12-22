# Buster Launcher

**Your games. Your library. Your experience.**

Buster Launcher es una aplicación moderna y ligera de gestión y lanzamiento de videojuegos. Construida con C++ y Qt 6 para Windows 10/11, con una futura versión Android en Kotlin + Jetpack Compose.

---

## Características Planificadas

- **Biblioteca de Juegos**: Organiza y gestiona juegos de diferentes plataformas
- **Lanzador Unificado**: Lanza tus juegos desde una interfaz centralizada
- **Colecciones Personalizadas**: Crea colecciones, favoritos y categorías
- **Perfiles de Usuario**: Gestiona múltiples perfiles
- **Estadísticas**: Rastrea tiempo de juego, sesiones y actividad
- **Metadatos y Arte**: Gestiona descripciones, portadas, banners
- **Integración con Tiendas**: Conecta con plataformas compatibles
- **Retrogaming**: Organiza y lanza juegos con emuladores
- **Buster Media**: Reproductor de música y vídeo local
- **Buster Mods**: Gestiona mods compatibles
- **Buster Monitor**: Monitorea recursos del sistema
- **Buster Boost**: Herramientas de rendimiento
- **Buster Overlay**: Información y controles en juego
- **Buster Capture**: Capturas y grabación
- **Buster Input**: Gestión de controles
- **Accesibilidad**: Opciones personalizables
- **Multilingüe**: Español (LatAm), Español (España), Inglés
- **Backup & Transfer**: Exporta, importa y restaura datos

*La disponibilidad de características depende del sistema operativo, integraciones soportadas, permisos y cada juego.*

---

## Plataformas

| Plataforma | Tecnología | Estado |
|------------|-----------|--------|
| Windows 10/11 | C++ y Qt 6 | Desarrollo principal |
| Android 7.0+ | Kotlin y Jetpack Compose | Planificado |

---

## Stack Tecnológico

**Windows:**
- C++17
- Qt 6
- SQLite
- JSON
- CMake 3.21+

**Android (planificado):**
- Kotlin
- Jetpack Compose

---

## Principios del Proyecto

- Interfaz moderna y minimalista
- Rendimiento y uso eficiente de recursos (≤150 MB RAM en reposo)
- Sin anuncios
- Sin cuentas obligatorias
- Sin servicios cloud obligatorios
- Datos locales primero
- Backups y transferencias controladas por el usuario
- Diseño centrado en privacidad
- Arquitectura modular y mantenible

---

## Estructura del Proyecto

```
Buster-Launcher/
├── src/
│   ├── core/          # Núcleo (módulos, config, DB, logs)
│   ├── ui/            # Interfaz Qt (ventanas, widgets)
│   └── modules/       # Módulos de producto
├── tests/             # Pruebas automatizadas
├── resources/         # Iconos, temas, traducciones
├── docs/              # Documentación técnica
└── CMakeLists.txt     # Configuración de compilación
```

---

## Compilación Rápida

### Windows

```powershell
cmake --preset windows-msvc
cmake --build --preset windows-msvc
```

### Linux

```bash
cmake --preset linux-gcc
cmake --build --preset linux-gcc
```

Ver [docs/BUILD.md](docs/BUILD.md) para instrucciones detalladas.

---

## Documentación

- [Arquitectura Técnica](docs/ARQUITECTURA.md)
- [Guía de Compilación](docs/BUILD.md)
- [ADRs (Decisiones de Arquitectura)](docs/ADR/README.md)
- [Changelog](CHANGELOG.md)
- [Contribuir](CONTRIBUTING.md)

---

## Estado del Desarrollo

El proyecto está en **Fase 0 — Preparación**.

Próximos hitos:
- [x] Estructura del proyecto y build system
- [x] Núcleo C++ básico
- [x] Interfaz Qt básica
- [x] Base de datos SQLite
- [ ] Pruebas completas
- [ ] Fase 1 — Fundamentos
- [ ] Fase 2 — Biblioteca MVP

---

## License

El proyecto aún no tiene una licencia establecida. Se está evaluando entre MIT, Apache 2.0 y GPL v3.

---

## Disclaimer

Buster Launcher es un proyecto independiente. Las integraciones con plataformas de terceros, tiendas, juegos y emuladores dependen de sus respectivas APIs, permisos y términos de servicio.

---

## Contacto

- **Repositorio**: [github.com/alandark835-code/Buster-Launcher](https://github.com/alandark835-code/Buster-Launcher)
- **Issues**: [GitHub Issues](https://github.com/alandark835-code/Buster-Launcher/issues)
