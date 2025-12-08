[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/x4cR9XE4)
[![Open in Visual Studio Code](https://classroom.github.com/assets/open-in-vscode-2e0aaae1b6195c2367325f4f02e2d04e9abb55f0b24a779b69b11b9e10269abc.svg)](https://classroom.github.com/online_ide?assignment_repo_id=21976341&assignment_repo_type=AssignmentRepo)

# Estructuras Auxiliares del Compilador

**Universidad Nacional Autónoma de México**  
**Compiladores - Semestre 2026-1**  
**Profesora: Adara Mercado Martínez**  
**Equipo: sbr**  
**Alumnos: Eduardo Castillo Hernández y Sandra Valeria Rivera Lara**

## Descripción

Este proyecto implementa la infraestructura interna de un compilador moderno, incluyendo las estructuras fundamentales para el análisis semántico y la generación de código intermedio. \
Este proyecto está basado en libro:
> **Aho, Sethi, Ullman. "Compiladores: Principios, Técnicas y Herramientas"**

## Estructura del Proyecto

```
├── src/
│   ├── CodeGenerator.hpp/cpp     # Generador de temporales/etiquetas
│   ├── SymbolTable.hpp/cpp       # Tabla de símbolos
│   ├── SymbolTableStack.hpp/cpp  # Pila de tablas de símbolos
│   ├── TypeManager.hpp/cpp       # Manejador de tipos
│   └── TypeTable.hpp/cpp         # Tabla de tipos
├── test/
│   ├── test_code_generator.cpp   # Tests de CodeGenerator
│   ├── test_symbols.cpp          # Tests de SymbolTable
│   ├── test_type_manager.cpp     # Tests de TypeManager
│   └── test_types.cpp            # Tests de TypeTable
├── .github/workflows/ci.yml      # Integración continua
├── Makefile                      # Sistema de compilación
└── README.md
```

## Compilación

```bash
# Compila todo (descarga GoogleTest automáticamente)
make all

# Ejecuta los tests
make test

# Limpia los archivos generados
make clean