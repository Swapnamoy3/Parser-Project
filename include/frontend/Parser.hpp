#pragma once
#include "generator/ParseTable.hpp"
#include "frontend/Lexer.hpp"
#include "frontend/SymbolTable.hpp"
#include <vector>
#include <string>

class Parser{
    std::vector<Symbol> input;
    std::vector<bool> visited;
    Grammar grammar;
    Lexer lexer;
    parseTable pt;
    std::vector<ProductionRule> allProductionRules;
    SymbolTable symbolTable;

    void setInput(const std::vector<Symbol>& tokens);

public:
    Parser(Grammar& g);

    void readInputFile(std::string filename);

    bool parse();

    void printParseTable();
};