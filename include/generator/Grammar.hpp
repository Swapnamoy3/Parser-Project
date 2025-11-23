#pragma once
#include "common/Symbol.hpp"
#include <vector>
#include <string>
#include <map>
#include <set>

class Grammar{
    std::map<Symbol, std::vector<std::vector<Symbol>>> productionRules;
    std::set<Symbol> terminals;
    std::set<Symbol> nonTerminals;
    bool isStartSet = false;
    Symbol start;


    std::map<std::string, Symbol> symbolMap;// helper to get symbols by name
    Symbol getOrCreateSymbol(const std::string& s);

    public:

    Grammar();

    friend class Parser;
    void  readGrammarFile(std::string filename);

    bool isTerminal(Symbol symbol);

    bool isNonTerminal(Symbol symbol);

    std::set<Symbol> getTerminals() const;

    std::set<Symbol> getNonTerminals() const;

    std::map<Symbol, std::vector<std::vector<Symbol>>>& getProductionRules();

    Symbol getStartSymbol();

    Symbol getSymbol(std::string s);

    void printGrammar() const;
};