#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <optional>

class SymbolTable; // forward declaration

/**
 * @brief Tipos de entrada en la tabla de tipos del Compilador
 */
enum class TypeKind {
    BASIC,   // Tipos básicos: void, bool, char, int, float, double
    ARRAY,   // Arreglos: int[10], float[5], etc.
    STRUCT   // Estructuras: struct Persona { ... }
};

/**
 * @brief Entrada en la tabla de tipos
 * 
 * Almacena la información estructural de cada tipo del lenguaje.
 * Basado en: Aho, Sethi, Ullman - "Compiladores: Principios, Técnicas y Herramientas"
 * Capítulo 6: Generación de Código Intermedio, Sección 6.3
 */
struct TypeEntry {
    int id;                              // Identificador numérico único
    TypeKind kind;                       // Tipo de entrada (BASIC, ARRAY, STRUCT)
    std::string name;                    // Nombre del tipo
    int size;                            // Tamaño en bytes
    int numElements = 1;                 // Número de elementos (para arreglos)
    int baseTypeId = -1;                 // Tipo base (para arreglos)
    SymbolTable* structFields = nullptr; // Tabla de símbolos (para estructuras)
};

/**
 * @brief Tabla de Tipos del compilador
 * 
 * Almacena información estructural de todos los tipos del lenguaje.
 * Soporta tipos básicos, arreglos y estructuras.
 */
class TypeTable {
private:
    std::vector<TypeEntry> types;
    int nextId = 0;

public:

    // Creación de Tipos
    
    /**
     * @brief Inserta un tipo básico en la tabla
     * @param name Nombre del tipo
     * @param size Tamaño en bytes
     * @return ID del tipo insertado
     */
    int insertType(const std::string& name, int size);
    
    /**
     * @brief Inserta un tipo arreglo en la tabla
     * @param name Nombre del tipo arreglo
     * @param baseTypeId ID del tipo base
     * @param numElements Número de elementos del arreglo
     * @return ID del tipo insertado
     */
    int insertArrayType(const std::string& name, int baseTypeId, int numElements);
    
    /**
     * @brief Inserta un tipo estructura en la tabla
     * @param name Nombre de la estructura
     * @param fields Tabla de símbolos con los campos
     * @return ID del tipo insertado
     */
    int insertStructType(const std::string& name, SymbolTable* fields);

    // Consultas
    
    /**
     * @brief Obtiene una entrada de tipo por su ID
     * @param id ID del tipo a consultar
     * @return Referencia constante a la entrada del tipo
     */
    const TypeEntry& getType(int id) const;
    
    /**
     * @brief Obtiene el tamaño de un tipo
     * @param id ID del tipo
     * @return Tamaño en bytes
     */
    int getSize(int id) const;
    
    /**
     * @brief Obtiene el número de elementos (para arreglos)
     * @param id ID del tipo
     * @return Número de elementos
     */
    int getNumElements(int id) const;
    
    /**
     * @brief Obtiene el ID del tipo base (para arreglos)
     * @param id ID del tipo
     * @return ID del tipo base, -1 si no aplica
     */
    int getBaseType(int id) const;
    
    /**
     * @brief Obtiene la tabla de campos (para estructuras)
     * @param id ID del tipo
     * @return Puntero a la tabla de símbolos, nullptr si no aplica
     */
    SymbolTable* getStructFields(int id) const;
    
    /**
     * @brief Busca un tipo por nombre
     * @param name Nombre del tipo
     * @return ID del tipo, -1 si no existe
     */
    int findByName(const std::string& name) const;

    /**
     * @brief Imprime la tabla de tipos
     */
    void print() const;
};
