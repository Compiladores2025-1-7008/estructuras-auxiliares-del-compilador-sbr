/**
 * @file SymbolTable.cpp
 * @brief Implementacion de la Tabla de Simbolos del Compilador
 */

#include "SymbolTable.hpp"
#include <iostream>

bool SymbolTable::insert(const std::string& name, int typeId, Category category, 
                         int dir, const std::vector<int>& params) {
    if (table.find(name) != table.end()) {
        return false;
    }
    
    SymbolEntry entry;
    entry.name = name;
    entry.typeId = typeId;
    entry.category = category;
    entry.dir = dir;
    entry.params = params;
    
    table[name] = entry;
    return true;
}

bool SymbolTable::insert(const SymbolEntry& entry) {
    if (table.find(entry.name) != table.end()) {
        return false;
    }
    table[entry.name] = entry;
    return true;
}

int SymbolTable::getType(const std::string& name) const {
    auto it = table.find(name);
    return (it != table.end()) ? it->second.typeId : -1;
}

int SymbolTable::getAddress(const std::string& name) const {
    auto it = table.find(name);
    return (it != table.end()) ? it->second.dir : -1;
}

Category SymbolTable::getCategory(const std::string& name) const {
    auto it = table.find(name);
    return (it != table.end()) ? it->second.category : VarCategory;
}

std::vector<int> SymbolTable::getParams(const std::string& name) const {
    auto it = table.find(name);
    return (it != table.end()) ? it->second.params : std::vector<int>{};
}

std::optional<SymbolEntry> SymbolTable::get(const std::string& name) const {
    auto it = table.find(name);
    return (it != table.end()) ? std::optional<SymbolEntry>(it->second) : std::nullopt;
}

SymbolEntry* SymbolTable::lookup(const std::string& name) {
    auto it = table.find(name);
    return (it != table.end()) ? &it->second : nullptr;
}

const SymbolEntry* SymbolTable::lookup(const std::string& name) const {
    auto it = table.find(name);
    return (it != table.end()) ? &it->second : nullptr;
}

bool SymbolTable::exists(const std::string& name) const {
    return table.find(name) != table.end();
}

void SymbolTable::print() const {
    std::cout << "- Tabla de Simbolos" << std::endl;
    std::cout << "Name\t\tType\tCategory\tDir\tParams" << std::endl;
    
    for (const auto& pair : table) {
        const SymbolEntry& sym = pair.second;
        std::cout << sym.name << "\t\t" << sym.typeId << "\t";
        
        switch (sym.category) {
            case VarCategory:      std::cout << "VAR"; break;
            case ConstCategory:    std::cout << "CONST"; break;
            case StructCategory:   std::cout << "STRUCT"; break;
            case FunctionCategory: std::cout << "FUNC"; break;
            case ParamCategory:    std::cout << "PARAM"; break;
        }
        
        std::cout << "\t\t" << sym.dir << "\t[";
        for (size_t i = 0; i < sym.params.size(); ++i) {
            std::cout << sym.params[i];
            if (i < sym.params.size() - 1) std::cout << ",";
        }
        std::cout << "]" << std::endl;
    }
    std::cout << std::endl;
}
