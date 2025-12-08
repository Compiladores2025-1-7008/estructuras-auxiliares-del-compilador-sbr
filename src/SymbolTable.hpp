#pragma once
#include <unordered_map>
#include <string>
#include <vector>
#include <optional>

/**
 * @brief Categorías de símbolos en la tabla del Compilador
 * 
 * Basado en: Aho, Sethi, Ullman - "Compiladores: Principios, Técnicas y Herramientas"
 * Capítulo 7: Entornos en Tiempo de Ejecución, Sección 7.3
 */
enum Category {
    VarCategory,       // Variable
    ConstCategory,     // Constante
    StructCategory,    // Estructura
    FunctionCategory,  // Función
    ParamCategory      // Parámetro de función
};

/**
 * @brief Entrada en la tabla de símbolos del Compilador
 * 
 * Almacena información semántica de cada identificador.
 */
struct SymbolEntry {
    std::string name;          // Identificador (nombre)
    int typeId;                // Tipo (índice a la tabla de tipos)
    Category category;         // Categoría: variable, constante, función, etc.
    int dir;                   // Dirección de memoria
    std::vector<int> params;   // Lista de tipos de parámetros (si es función)
};

/**
 * @brief Tabla de Símbolos del Compilador
 * 
 * Almacena información semántica de los identificadores del programa.
 * Permite inserción, búsqueda y consulta de símbolos.
 */
class SymbolTable {
private:
    std::unordered_map<std::string, SymbolEntry> table;

public:
    /**
     * @brief Inserta un símbolo en la tabla
     * @param name Nombre del identificador
     * @param typeId ID del tipo en la tabla de tipos
     * @param category Categoría del símbolo
     * @param dir Dirección de memoria asignada
     * @param params Lista de tipos de parámetros (opcional, para funciones)
     * @return true si se insertó correctamente, false si ya existía
     */
    bool insert(const std::string& name, int typeId, Category category, 
                int dir, const std::vector<int>& params = {});
    
    /**
     * @brief Inserta un símbolo usando una estructura SymbolEntry
     * @param entry Entrada a insertar
     * @return true si se insertó correctamente, false si ya existía
     */
    bool insert(const SymbolEntry& entry);

    // Consultas individuales
    
    /**
     * @brief Obtiene el tipo de un símbolo
     * @param name Nombre del símbolo
     * @return ID del tipo, -1 si no existe
     */
    int getType(const std::string& name) const;

    /**
     * @brief Obtiene la dirección de un símbolo
     * @param name Nombre del símbolo
     * @return Dirección de memoria, -1 si no existe
     */
    int getAddress(const std::string& name) const;

    /**
     * @brief Obtiene la categoría de un símbolo
     * @param name Nombre del símbolo
     * @return Categoría del símbolo
     */
    Category getCategory(const std::string& name) const;

    /**
     * @brief Obtiene los parámetros de una función
     * @param name Nombre de la función
     * @return Vector con los IDs de tipos de los parámetros
     */
    std::vector<int> getParams(const std::string& name) const;

    // Consulta completa
    
    /**
     * @brief Busca un símbolo por nombre
     * @param name Nombre del símbolo
     * @return optional con la entrada si existe, vacío si no
     */
    std::optional<SymbolEntry> get(const std::string& name) const;
    
    /**
     * @brief Busca un símbolo por nombre (versión puntero)
     * @param name Nombre del símbolo
     * @return Puntero a la entrada, nullptr si no existe
     */
    SymbolEntry* lookup(const std::string& name);
    
    /**
     * @brief Busca un símbolo por nombre (versión constante)
     * @param name Nombre del símbolo
     * @return Puntero constante a la entrada, nullptr si no existe
     */
    const SymbolEntry* lookup(const std::string& name) const;

    /**
     * @brief Verifica si un símbolo existe en la tabla
     * @param name Nombre del símbolo
     * @return true si existe, false si no
     */
    bool exists(const std::string& name) const;

    /**
     * @brief Imprime la tabla de símbolos
     */
    void print() const;
};

