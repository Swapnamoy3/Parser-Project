#pragma once
#include <string>
#include <vector>
#include <map>
#include <optional>

enum class SymbolKind {
    IDENTIFIER,
    UNKNOWN
};

struct SymbolInfo {
    std::string name;
    SymbolKind kind;
    std::string typeName;
    int declarationLine;
    int currLine;
    int scopeLevel;
    int col;


    SymbolInfo(std::string n = "", SymbolKind k = SymbolKind::IDENTIFIER, std::string t = "", int line = -1, int level = -1);

    SymbolInfo(std::string name, int line, int col, int scope);

    void print() const;
};


class SymbolTable {
private:
    std::vector<std::map<std::string, SymbolInfo>> scopeStack;
    int currentScopeLevel;

public:
    SymbolTable();

    // --- Scope Management ---

    void enterScope();

    void exitScope();

    // --- Symbol Operations ---

    bool insert(const std::string& name, SymbolInfo info);

    std::optional<SymbolInfo> lookup(const std::string& name) const;


    std::optional<SymbolInfo> lookupCurrentScope(const std::string& name) const;


    // --- Utility ---
    int getCurrentScopeLevel() const;

    void printCurrentScope() const;

    void printAllScopes() const;
};