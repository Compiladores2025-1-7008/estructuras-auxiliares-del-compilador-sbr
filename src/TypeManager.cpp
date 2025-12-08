/**
 * @file TypeManager.cpp
 * @brief Implementacion del Manejador de Tipos del Compilador
 * 
 * Jerarquia: void(0) < bool(1) < char(2) < int(3) < float(4) < double(5)
 */

#include "TypeManager.hpp"

int TypeManager::priority(int typeId) const {
    return typeId;
}

int TypeManager::maxType(int t1, int t2) const {
    return (priority(t1) >= priority(t2)) ? t1 : t2;
}

int TypeManager::minType(int t1, int t2) const {
    return (priority(t1) <= priority(t2)) ? t1 : t2;
}

int TypeManager::amplify(int dir, int srcType, int dstType) const {
    return maxType(srcType, dstType);
}

int TypeManager::reduce(int dir, int srcType, int dstType) const {
    return minType(srcType, dstType);
}
