# Buster Launcher — Arquitectura Técnica

## Visión General

Buster Launcher es una aplicación de gestión y lanzamiento de videojuegos moderna, ligera y multiplataforma. Está construido con C++ y Qt 6 para Windows, con una futura versión Android en Kotlin.

## Principios Rectores

- **Local primero**: La biblioteca, perfiles y datos funcionan sin Internet
- **Diseño modular**: Módulos independientes con contratos definidos
- **Rendimiento medido**: Objetivos de RAM ≤150 MB en reposo
- **Privacidad**: Sin telemetría automática, sin cuentas obligatorias
- **Seguridad**: El usuario controla qué importar, exportar y compartir

## Arquitectura de Capas

```
┌─────────────────────────────────────┐
│         Presentación (Qt UI)         │
│  MainWindow, Sidebar, TopBar, Views  │
├─────────────────────────────────────┤
│      Casos de Uso / Aplicación       │
│   Coordinación de acciones y flujo   │
├─────────────────────────────────────┤
│            Dominio                   │
│    Entidades, reglas de negocio      │
├─────────────────────────────────────┤
│      Servicios de Plataforma         │
│   Processes, Files, Notifications    │
├─────────────────────────────────────┤
│         Infraestructura              │
│    SQLite, JSON, Caché, Logs         │
├─────────────────────────────────────┤
│         Módulos de Producto          │
│  Biblioteca, Perfiles, Stats, etc.   │
└─────────────────────────────────────┘
```

## Estructura de Carpetas

```
Buster-Launcher/
├── src/
│   ├── main.cpp              # Punto de entrada
│   ├── core/                 # Núcleo de la aplicación
│   │   ├── ModuleRegistry    # Registro de módulos
│   │   ├── ConfigManager     # Configuración JSON
│   │   ├── DatabaseManager   # SQLite + migraciones
│   │   ├── Logger            # Sistema de logs
│   │   ├── TaskManager       # Tareas asíncronas
│   │   └── Version           # Información de versión
│   ├── ui/                   # Interfaz de usuario
│   │   ├── MainWindow        # Ventana principal
│   │   ├── SidebarWidget     # Barra lateral
│   │   ├── TopBarWidget      # Barra superior
│   │   └── ThemeManager      # Gestión de temas
│   └── modules/              # Módulos de producto
│       └── ModuleInterface   # Contrato de módulos
├── tests/                    # Pruebas automatizadas
├── resources/                # Recursos (iconos, temas, traducciones)
├── docs/                     # Documentación técnica
├── cmake/                    # Módulos CMake personalizados
└── CMakeLists.txt            # Configuración de compilación
```

## Módulos del Núcleo

### ModuleRegistry
Registra y gestiona el ciclo de vida de los módulos de la aplicación. Resuelve dependencias y biztos que los módulos se inicialicen en el orden correcto.

### ConfigManager
Gestiona la configuración de la aplicación usando archivos JSON versionados. Proporciona valores por defecto y validación de esquema.

### DatabaseManager
Maneja la base de datos SQLite con migraciones de esquema versionadas. Crea las tablas necesarias para juegos, perfiles, sesiones y colecciones.

### Logger
Sistema de logs con niveles (Debug, Info, Warning, Error, Critical). Escribe a archivo y emite señales para la UI.

### TaskManager
Ejecuta tareas asíncronas sin bloquear la interfaz. Soporta cancelación y notificación de resultados.

## Base de Datos

Esquema SQLite con las siguientes tablas:

- **games**: Información de juegos
- **profiles**: Perfiles de usuario
- **play_sessions**: Sesiones de juego
- **collections**: Colecciones personalizadas
- **collection_items**: Items en colecciones
- **schema_version**: Versionado de migraciones

## Interfaz de Usuario

Navegación híbrida:
- **Barra lateral**: Secciones principales (Inicio, Biblioteca, Descubrir, etc.)
- **Barra superior**: Búsqueda, perfil, notificaciones
- **Área central**: Contenido de la sección activa

Temas disponibles: Oscuro, Claro, Midnight, Ayu

## Rendimiento

Objetivos:
- RAM en reposo: ≤150 MB
- Tiempo de inicio: <2 segundos
- Carga diferida de módulos secundarios
- Caché limitada de imágenes y metadatos

## Seguridad

- Sin almacenamiento de credenciales en texto plano
- Logs sin datos sensibles
- Validación de importaciones
- Copias de seguridad cifradas (futuro)
