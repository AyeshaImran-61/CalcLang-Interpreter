
#include "symbol_table.h"

#include <stdexcept>

void SymbolTable::set(const std::string& name, double value) {
    variables[name] = value;
}

double SymbolTable::get(const std::string& name) const {
    auto it = variables.find(name);

    if (it == variables.end()) {
        throw std::runtime_error("Undefined variable: " + name);
    }

    return it->second;
}

bool SymbolTable::contains(const std::string& name) const {
    return variables.find(name) != variables.end();
}
