#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <string>
#include <map>

class SymbolTable {
private:
    std::map<std::string, std::string> table;

public:
    bool declareVariable(std::string name, std::string type) {
        if (table.find(name) != table.end()) return false;
        table[name] = type;
        return true;
    }
    bool isDeclared(std::string name) { return table.find(name) != table.end(); }
};

#endif