
#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <string>
#include <unordered_map>

class SymbolTable {
private:
    std::unordered_map<std::string, double> variables;

public:
    void set(const std::string& name, double value);
    double get(const std::string& name) const;
    bool contains(const std::string& name) const;
};

#endif
