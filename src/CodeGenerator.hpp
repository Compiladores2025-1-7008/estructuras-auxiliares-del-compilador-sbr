#pragma once
#include <string>

/**
 * @brief Generador de Código Intermedio del Compilador
 * 
 * Basado en: Aho, Sethi, Ullman - "Compiladores: Principios, Técnicas y Herramientas"
 * Capítulo 6: Generación de Código Intermedio
 * 
 * Crea:
 * - Variables temporales: t0, t1, t2, ...
 * - Etiquetas: L0, L1, L2, ...
 * 
 * Ejemplo de código de tres direcciones:
 *   t0 = a + b
 *   t1 = t0 * c
 *   if t1 < 10 goto L0
 *   goto L1
 *   L0: t2 = t1 + 1
 *   L1: ...
 */
class CodeGenerator {
private:
    int nextTemp = 0;   // Contador para temporales
    int nextLabel = 0;  // Contador para etiquetas

public:
    /**
     * @brief Crea una variable temporal
     * @return Nombre de la temporal en formato "t#" (t0, t1, t2, ...)
     * 
     * Las temporales se usan para almacenar resultados intermedios
     * en expresiones complejas. Son fundamentales en el código de
     * tres direcciones donde cada instrucción tiene como máximo
     * un operador.
     * 
     * Ejemplo:
     *   Para la expresión: a + b * c
     *   Se crean dos temporales:
     *     t0 = b * c
     *     t1 = a + t0
     */
    std::string newTemp();

    /**
     * @brief Crea una etiqueta
     * @return Nombre de la etiqueta en formato "L#" (L0, L1, L2, ...)
     * 
     * Las etiquetas se usan como destinos de saltos (goto) en el
     * código de tres direcciones. Son necesarias para implementar:
     * - Condicionales (if-else)
     * - Ciclos (while, for)
     * - Expresiones booleanas con cortocircuito (&&, ||)
     * 
     * Ejemplo:
     *   if condition goto L0
     *   ; código del else
     *   goto L1
     *   L0: ; código del if
     *   L1: ; continuación
     */
    std::string newLabel();

    /**
     * @brief Reinicia los contadores
     * 
     * Para comenzar la generación de código de una nueva función
     */
    void reset();
};
