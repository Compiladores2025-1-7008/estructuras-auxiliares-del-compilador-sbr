/**
 * @file TypeTable.cpp
 * @brief Implementación de la Tabla de Tipos del Compilador
 */

#include "TypeTable.hpp"
#include <iostream>
#include <stdexcept>

int TypeTable::insertType(const std::string& name, int size) {
    TypeEntry entry;
    entry.id = nextId++;
    entry.kind = TypeKind::BASIC;
    entry.name = name;
    entry.size = size;
    entry.numElements = 1;
    entry.baseTypeId = -1;
    entry.structFields = nullptr;
    
    types.push_back(entry);
    return entry.id;
}

int TypeTable::insertArrayType(const std::string& name, int baseTypeId, int numElements) {
    if (baseTypeId < 0 || baseTypeId >= static_cast<int>(types.size())) {
        throw std::out_of_range("TypeTable::insertArrayType: tipo base inválido");
    }
    
    TypeEntry entry;
    entry.id = nextId++;
    entry.kind = TypeKind::ARRAY;
    entry.name = name;
    entry.size = types[baseTypeId].size * numElements;
    entry.numElements = numElements;
    entry.baseTypeId = baseTypeId;
    entry.structFields = nullptr;
    
    types.push_back(entry);
    return entry.id;
}

int TypeTable::insertStructType(const std::string& name, SymbolTable* fields) {
    TypeEntry entry;
    entry.id = nextId++;
    entry.kind = TypeKind::STRUCT;
    entry.name = name;
    entry.size = 0;
    entry.numElements = 1;
    entry.baseTypeId = -1;
    entry.structFields = fields;
    
    types.push_back(entry);
    return entry.id;
}

const TypeEntry& TypeTable::getType(int id) const {
    if (id < 0 || id >= static_cast<int>(types.size())) {
        throw std::out_of_range("TypeTable::getType: ID inválido");
    }
    return types[id];
}

int TypeTable::getSize(int id) const {
    return getType(id).size;
}

int TypeTable::getNumElements(int id) const {
    return getType(id).numElements;
}

int TypeTable::getBaseType(int id) const {
    return getType(id).baseTypeId;
}

SymbolTable* TypeTable::getStructFields(int id) const {
    return getType(id).structFields;
}

int TypeTable::findByName(const std::string& name) const {
    for (const auto& type : types) {
        if (type.name == name) {
            return type.id;
        }
    }
    return -1;
}

void TypeTable::print() const {
    std::cout << "- Tabla de Tipos" << std::endl;
    std::cout << "ID\tKind\tName\t\tSize\tElements\tBase" << std::endl;
    
    for (const auto& type : types) {
        std::cout << type.id << "\t";
        
        switch (type.kind) {
            case TypeKind::BASIC:  std::cout << "BASIC"; break;
            case TypeKind::ARRAY:  std::cout << "ARRAY"; break;
            case TypeKind::STRUCT: std::cout << "STRUCT"; break;
        }
        
        std::cout << "\t" << type.name 
                  << "\t\t" << type.size 
                  << "\t" << type.numElements 
                  << "\t\t" << type.baseTypeId 
                  << std::endl;
    }
    std::cout << std::endl;
}
