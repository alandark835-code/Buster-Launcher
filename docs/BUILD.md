# Guía de Compilación — Buster Launcher

## Requisitos Previos

### Windows

- **Windows 10/11** (64-bit)
- **Visual Studio 2022** (componente "Desarrollo para escritorio con C++")
- **CMake 3.21+**
- **Qt 6.5+** (descarga desde [qt.io](https://www.qt.io/download))
- **vcpkg** (opcional, para dependencias adicionales)

### Linux (para desarrollo/testing)

```bash
sudo apt install cmake g++ qt6-base-dev qt6-tools-dev
```

## Compilación en Windows

### Opción 1: Usando Developer PowerShell

```powershell
# Configurar entorno de Visual Studio
"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

# Clonar el repositorio
git clone https://github.com/alandark835-code/Buster-Launcher.git
cd Buster-Launcher

# Configurar con CMake
cmake --preset windows-msvc

# Compilar
cmake --build --preset windows-msvc

# Ejecutar tests
ctest --preset windows-msvc
```

### Opción 2: Usando Qt Creator

1. Abrir Qt Creator
2. Abrir `CMakeLists.txt` del proyecto
3. Seleccionar kit de Qt 6 para Windows
4. Configurar y compilar

## Compilación en Linux

```bash
git clone https://github.com/alandark835-code/Buster-Launcher.git
cd Buster-Launcher

cmake --preset linux-gcc
cmake --build --preset linux-gcc
ctest --preset linux-gcc
```

## Estructura de Build

```
build/
├── windows-msvc/          # Build Release Windows
├── windows-msvc-debug/    # Build Debug Windows
├── linux-gcc/             # Build Release Linux
└── linux-gcc-debug/       # Build Debug Linux
```

## Ejecutar la Aplicación

### Windows

```powershell
.\build\windows-msvc\bin\BusterLauncher.exe
```

### Linux

```bash
./build/linux-gcc/bin/BusterLauncher
```

## Dependencias

| Dependencia | Versión | Licencia | Propósito |
|-------------|---------|----------|-----------|
| Qt 6 | 6.5+ | LGPL v3 / Comercial | Framework UI |
| SQLite | 3.x | Dominio Público | Base de datos |
| CMake | 3.21+ | BSD-3 | Sistema de compilación |

## Solution de Problemas

### Error: "Qt6 no encontrado"

Asegúrate de que Qt 6 esté en el PATH o configura `CMAKE_PREFIX_PATH`:

```powershell
cmake --preset windows-msvc -DCMAKE_PREFIX_PATH="C:\Qt\6.5.0\msvc2019_64"
```

### Error de permisos en Windows

Ejecuta PowerShell como Administrador o ajusta la política de ejecución:

```powershell
Set-ExecutionPolicy -ExecutionPolicy RemoteSigned -Scope CurrentUser
```
