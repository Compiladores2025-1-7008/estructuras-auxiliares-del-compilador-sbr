#pragma once
#include <string>
#include <algorithm>

/**
 * @brief Manejador de Tipos del compilador
 * 
 * Implementa las reglas de compatibilidad entre tipos.
 * Basado en: Aho, Sethi, Ullman - "Compiladores: Principios, Técnicas y Herramientas"
 * Capítulo 6: Generación de Código Intermedio, Sección 6.3 y Sección 6.5
 * 
 * Jerarquía de tipos (de menor a mayor):
 * void(0) < bool(1) < char(2) < int(3) < float(4) < double(5)
 */
class TypeManager {
private:
    // Jerarquía de tipos
    static constexpr int TYPE_VOID = 0;
    static constexpr int TYPE_BOOL = 1;
    static constexpr int TYPE_CHAR = 2;
    static constexpr int TYPE_INT = 3;
    static constexpr int TYPE_FLOAT = 4;
    static constexpr int TYPE_DOUBLE = 5;

public:
    /**
     * @brief Obtiene la prioridad de un tipo en la jerarquía
     * @param typeId ID del tipo (según jerarquía)
     * @return Valor de prioridad (mayor = tipo más amplio)
     */
    int priority(int typeId) const;

    /**
     * @brief Retorna el tipo de mayor jerarquía entre dos tipos
     * @param t1 ID del primer tipo
     * @param t2 ID del segundo tipo
     * @return ID del tipo mayor
     */
    int maxType(int t1, int t2) const;

    /**
     * @brief Retorna el tipo de menor jerarquía entre dos tipos
     * @param t1 ID del primer tipo
     * @param t2 ID del segundo tipo
     * @return ID del tipo menor
     */
    int minType(int t1, int t2) const;

    /**
     * @brief Conversión implícita a tipo mayor (ampliar/widen)
     * @param dir Dirección del valor a convertir
     * @param srcType Tipo origen
     * @param dstType Tipo destino (debe ser mayor)
     * @return Tipo resultante después de la conversión
     * 
     * Ejemplo: char → int, int → float
     */
    int amplify(int dir, int srcType, int dstType) const;

    /**
     * @brief Conversión explícita a tipo menor (reducir/narrow)
     * @param dir Dirección del valor a convertir
     * @param srcType Tipo origen
     * @param dstType Tipo destino (debe ser menor)
     * @return Tipo resultante después de la conversión
     * 
     * Ejemplo: float → int, int → char
     * Requiere cast explícito, puede perder información
     */
    int reduce(int dir, int srcType, int dstType) const;
};
