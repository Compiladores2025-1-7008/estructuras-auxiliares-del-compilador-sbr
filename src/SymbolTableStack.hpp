#pragma once
#include <vector>
#include <memory>
#include "SymbolTable.hpp"

/**
 * @brief Pila de Tablas de Símbolos del Compilador
 * 
 * Implementa el manejo de alcances (scopes) del Compilador.
 * Basado en: Aho, Sethi, Ullman - "Compiladores: Principios, Técnicas y Herramientas"
 * Capítulo 7: Entornos de Ejecución, Sección 7.3
 * 
 * Restricciones según especificación:
 * - Solo se puede insertar en el tope o en la base
 * - Solo se puede buscar en el tope o en la base
 * - pop() retorna la tabla expulsada sin liberarla
 * 
 * Uso típico:
 * - Base (global): variables globales, funciones
 * - Tope (local): variables locales, parámetros de función
 */
class SymbolTableStack {
private:
    std::vector<std::unique_ptr<SymbolTable>> stack;

public:
    /**
     * @brief Crea un nuevo alcance (scope)
     * 
     * Apila una nueva tabla de símbolos vacía.
     * Usado al entrar a una función o bloque.
     */
    void pushScope();

    /**
     * @brief Sale del alcance actual
     * 
     * Elimina y libera la tabla del tope.
     * Usado al salir de una función o bloque.
     */
    void popScope();

    /**
     * @brief Sale del alcance y retorna la tabla
     * @return Puntero a la tabla expulsada (el llamador es responsable de liberarla)
     * 
     * Permite enlazar la tabla local de una función
     * o la tabla de campos de una estructura.
     */
    SymbolTable* popSymbolTable();

    /**
     * @brief Inserta un símbolo en el tope (alcance local)
     * @param entry Entrada del símbolo a insertar
     * @return true si se insertó, false si ya existía o la pila está vacía
     */
    bool insertTop(const SymbolEntry& entry);

    /**
     * @brief Inserta un símbolo en la base (alcance global)
     * @param entry Entrada del símbolo a insertar
     * @return true si se insertó, false si ya existía o la pila está vacía
     */
    bool insertBase(const SymbolEntry& entry);

    /**
     * @brief Busca un símbolo solo en el tope
     * @param name Nombre del símbolo
     * @return Puntero al símbolo, nullptr si no existe
     */
    SymbolEntry* lookupTop(const std::string& name);

    /**
     * @brief Busca un símbolo solo en la base
     * @param name Nombre del símbolo
     * @return Puntero al símbolo, nullptr si no existe
     */
    SymbolEntry* lookupBase(const std::string& name);

    // Métodos de utilidad

    /**
     * @brief Obtiene la tabla del alcance actual
     * @return Puntero a la tabla del tope, nullptr si está vacía
     */
    SymbolTable* currentScope() {
        if (stack.empty()) return nullptr;
        return stack.back().get();
    }

    /**
     * @brief Obtiene la tabla del alcance global
     * @return Puntero a la tabla base, nullptr si está vacía
     */
    SymbolTable* globalScope() {
        if (stack.empty()) return nullptr;
        return stack.front().get();
    }

    /**
     * @brief Obtiene el número de niveles de alcance
     * @return Cantidad de tablas en la pila
     */
    size_t levels() const { return stack.size(); }
    
    /**
     * @brief Verifica si la pila está vacía
     * @return true si no hay ámbitos, false si hay al menos uno
     */
    bool empty() const { return stack.empty(); }
};
