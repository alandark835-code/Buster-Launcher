# Contribuir a Buster Launcher

¡Gracias por tu interés en contribuir a Buster Launcher!

## Cómo Contribuir

1. **Fork** el repositorio
2. **Crea una rama** para tu feature: `git checkout -b feature/mi-feature`
3. **Haz commits** atómicos con mensajes descriptivos
4. **Ejecuta los tests**: `ctest --preset <preset>`
5. **Push** a tu fork
6. **Abre un Pull Request**

## Estándares de Código

- Síguenos `.clang-format` para el formato
- Usa `.clang-tidy` para análisis estático
- Escribe tests para nuevas funcionalidades
- Documenta decisiones importantes en `docs/ADR/`

## Flujo de Trabajo

```
main
 ├── vibe/feeature-slug    # Tus cambios
 │    └── PR → main
 └── release/vX.Y.Z        # Releases estables
```

## Reportar Bugs

Abre un issue en GitHub con:
- Descripción del problema
- Pasos para reproducir
- Comportamiento esperado
- Screenshots (si aplica)

## Código de Conducta

Sé respetuoso y constructivo. Este es un proyecto open source.
