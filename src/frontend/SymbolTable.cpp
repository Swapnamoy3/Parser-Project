#include "frontend/SymbolTable.hpp"
#include <iostream>

using namespace std;

SymbolInfo::SymbolInfo(std::string n, SymbolKind k, std::string t, int line, int level)
    : name(n), kind(k), typeName(t), declarationLine(line), scopeLevel(level) {}

SymbolInfo::SymbolInfo(string name, int line, int col, int scope){
    this-> name = name;
    this-> currLine = line;
    this-> col = col;
    this-> scopeLevel = scope;
}

void SymbolInfo::print() const {
     std::cout << "  Symbol: '" << name
               << "', Kind: " << static_cast<int>(kind) // Simple kind print
               << ", Type: '" << typeName
               << "', Declared Line: " << declarationLine
               << ", Current Line: " << currLine
               << ", Scope Level: " << scopeLevel << std::endl;
}


SymbolTable::SymbolTable() : currentScopeLevel(0) {
    enterScope();
}

// --- Scope Management ---

void SymbolTable::enterScope() {
    scopeStack.push_back({});
    currentScopeLevel++;
    std::cout << "[SymbolTable] Entered scope level " << currentScopeLevel << std::endl;
}

void SymbolTable::exitScope() {
    if (scopeStack.empty() || currentScopeLevel <= 1) { // Prevent exiting global scope accidentally
         std::cerr << "[SymbolTable Error] Attempted to exit global scope or empty stack." << std::endl;
         return;
    }
    std::cout << "[SymbolTable] Exiting scope level " << currentScopeLevel;
    // Optional: Print symbols being removed from this scope
    if (!scopeStack.back().empty()) {
        std::cout << " (Removing symbols:";
        for(const auto& pair : scopeStack.back()) {
            std::cout << " " << pair.first;
        }
        std::cout << ")";
    }
    std::cout << std::endl;

    scopeStack.pop_back();
    currentScopeLevel--;
}

// --- Symbol Operations ---

bool SymbolTable::insert(const std::string& name, SymbolInfo info) {
    if (scopeStack.empty()) {
        std::cerr << "[SymbolTable Error] Scope stack is empty, cannot insert." << std::endl;
        return false;
    }

    std::map<std::string, SymbolInfo>& currentScope = scopeStack.back();



    if(lookup(name).has_value()){
        SymbolInfo decleration = lookup(name).value();
        info.declarationLine = decleration.declarationLine;
    }else{
        info.declarationLine = info.currLine;
    }

    SymbolInfo newInfo = info;
    newInfo.scopeLevel = currentScopeLevel;
    currentScope[name] = newInfo;
    return true;
}

std::optional<SymbolInfo> SymbolTable::lookup(const std::string& name) const {
    for (auto it = scopeStack.rbegin(); it != scopeStack.rend(); ++it) {
        const std::map<std::string, SymbolInfo>& scope = *it;
        auto found = scope.find(name);
        if (found != scope.end()) {
            return found->second;
        }
    }
    return std::nullopt;
}


std::optional<SymbolInfo> SymbolTable::lookupCurrentScope(const std::string& name) const {
     if (scopeStack.empty()) {
        return std::nullopt;
     }
     const std::map<std::string, SymbolInfo>& currentScope = scopeStack.back();
     auto found = currentScope.find(name);
     if (found != currentScope.end()) {
         return found->second;
     }
     return std::nullopt;
}


// --- Utility ---
int SymbolTable::getCurrentScopeLevel() const {
    return currentScopeLevel;
}

void SymbolTable::printCurrentScope() const {
    if (scopeStack.empty()) {
        std::cout << "[SymbolTable] No active scope." << std::endl;
        return;
    }
    std::cout << "--- Symbols in Current Scope (Level " << currentScopeLevel << ") ---" << std::endl;
    const auto& currentScope = scopeStack.back();
    if (currentScope.empty()) {
        std::cout << "  (Scope is empty)" << std::endl;
    } else {
        for (const auto& pair : currentScope) {
            pair.second.print();
        }
    }
     std::cout << "-------------------------------------" << std::endl;
}

void SymbolTable::printAllScopes() const {
     std::cout << "======= Symbol Table Dump =======" << std::endl;
     int level = 1;
     for (const auto& scope : scopeStack) {
         std::cout << "--- Scope Level " << level << " ---" << std::endl;
         if (scope.empty()) {
             std::cout << "  (Scope is empty)" << std::endl;
         } else {
             for (const auto& pair : scope) {
                 pair.second.print();
             }
         }
         level++;
     }
     std::cout << "===============================" << std::endl;
}