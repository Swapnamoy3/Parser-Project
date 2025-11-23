#pragma once
#include "generator/Grammar.hpp"
#include "generator/ParseState.hpp"
#include "common/Action.hpp"
#include <map>
#include <set>
#include <vector>
#include <optional>
#include <stack>

class parseTable{
    Grammar g;
    std::map<parseState, std::map<Symbol, std::optional<Action>>> actionTable;
    std::map<parseState, std::map<Symbol, std::optional<Action>>> gotoTable;


    std::set<parseState> visitedStates;

    std::vector<ProductionRule> allProductionRules;
    std::map<std::pair<Symbol, std::vector<Symbol>>, int> ruleIndexMap;


    std::map<Symbol, std::set<Symbol>> firstSets;
    std::map<Symbol, std::set<Symbol>> followSets;


    parseState initialState;

    parseState closure(parseState s);


    std::optional<parseState> shift(parseState s, Symbol symbol);



    void fillAllProductionRules();


    parseState& findOrAddState(parseState& newState, std::stack<parseState>& workList);



    std::set<Symbol> calculating;
    std::set<Symbol> FIRST(Symbol symbol);

    std::set<Symbol> FOLLOW(Symbol symbol);



    void buildActionTable(parseState initialState, ProductionRule startProductionRule);


    public:

    Grammar getGrammar();

    parseTable();
    parseTable(Grammar g);


    std::map<int, std::map<Symbol, std::optional<Action>>> actionTableById;
    std::map<int, std::map<Symbol, std::optional<int>>> gotoTableById; // Stores target state ID directly

    public:
    void buildLookupTablesById();

    std::optional<Action> queryActionTable(int stateId, const Symbol& terminal) const;
    std::optional<int> queryGotoTable(int stateId, const Symbol& nonTerminal) const;
    const std::vector<ProductionRule> getAllProductionRules() const;


    int getInitialStateID() const;

    void printTable();
};