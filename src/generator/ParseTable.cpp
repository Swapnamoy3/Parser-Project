#include "generator/ParseTable.hpp"
#include <stack>
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

parseState parseTable::closure(parseState s){

    int completed_items = 0;
    stack<LRitem> worklist;
    set<LRitem> items;
    set<Symbol> nonTerminalsSeen;
    for(LRitem item : s.getItems()) {
        items.insert(item);
        worklist.push(item);
    }

    while(worklist.size() > 0){

        LRitem item = worklist.top();
        worklist.pop();
        items.insert(item);
        if(!item.isComplete() and g.isNonTerminal(item.getNextSymbol())){
            if(nonTerminalsSeen.find(item.getNextSymbol()) != nonTerminalsSeen.end()) continue;
            nonTerminalsSeen.insert(item.getNextSymbol());

            for(vector<Symbol> rhs : g.getProductionRules()[item.getNextSymbol()]){
                LRitem newItem = LRitem(item.getNextSymbol(), rhs, 0, ruleIndexMap[{item.getNextSymbol(), rhs}]);



                if(items.find(newItem) != items.end()) continue;
                items.insert(newItem);
                worklist.push(newItem);
            }
        }
        completed_items += item.isComplete();
    }

    return parseState(items);
}


optional<parseState> parseTable::shift(parseState s, Symbol symbol){
    set<LRitem> items;
    for(LRitem item : s.getItems()){
        if(!item.isComplete() && item.getNextSymbol() == symbol){
            items.insert(item.getNextItem());
        }
    }

    if(items.size() == 0) return nullopt;
    return closure(parseState(items));
}



void parseTable::fillAllProductionRules(){
    for(auto& [lhs, productions]: g.getProductionRules()){
        for(vector<Symbol> rhs : productions){
            ProductionRule rule = ProductionRule(lhs, rhs, allProductionRules.size());
            ruleIndexMap[{lhs, rhs}] = rule.ruleIndex;
            allProductionRules.push_back(rule);
        }
    }
}


parseState& parseTable::findOrAddState(parseState& newState, stack<parseState>& workList){

    // newState.print();
    set<parseState>::iterator it;
    it = visitedStates.find(newState);




    if(it == visitedStates.end()){
        visitedStates.insert(newState);
        workList.push(newState);
    }
    else{
        newState = *it;
    }

    return newState;
}



set<Symbol> parseTable::FIRST(Symbol symbol) {

    if(firstSets.find(symbol) != firstSets.end())
        return firstSets[symbol];
    if(calculating.find(symbol) != calculating.end()) return set<Symbol>{};

    set<Symbol> res;
    if(g.isTerminal(symbol) || symbol == epsilon || symbol == endMarker) {
        res.insert(symbol);
        return firstSets[symbol] = res;
    }

    calculating.insert(symbol);
    for (const auto &rhs : g.getProductionRules()[symbol]) {
        set<Symbol> prodFirst;
        bool productionNullable = true;

        if(rhs.size() == 1 && rhs[0] == epsilon) {
            prodFirst.insert(epsilon);
            productionNullable = true;
        } else {
            for (Symbol s : rhs) {
                set<Symbol> sFirst = FIRST(s);
                for (const Symbol &sym : sFirst) {
                    if (sym != epsilon)
                        prodFirst.insert(sym);
                }
                if (sFirst.find(epsilon) == sFirst.end()) {
                    productionNullable = false;
                    break;
                }
            }
        }
        if (productionNullable)
            prodFirst.insert(epsilon);

        res.insert(prodFirst.begin(), prodFirst.end());
    }

    calculating.erase(symbol);

    return firstSets[symbol] = res;
}

set<Symbol> parseTable::FOLLOW(Symbol symbol) {
    if(followSets.find(symbol) != followSets.end())
        return followSets[symbol];


    for (const Symbol &nonTerminal : g.getNonTerminals()) {
        followSets[nonTerminal] = {};
    }
    followSets[g.getStartSymbol()].insert(endMarker);

    bool changed = true;
    while (changed) {
        changed = false;
        for (const auto &prodPair : g.getProductionRules()) {
            Symbol A = prodPair.first;
            const vector<vector<Symbol>> &productions = prodPair.second;
            for (const auto &rhs : productions) {
                for (size_t i = 0; i < rhs.size(); i++) {
                    Symbol B = rhs[i];
                    if (!g.isNonTerminal(B))
                        continue;

                    set<Symbol> firstBeta;
                    bool betaNullable = true;
                    for (size_t j = i + 1; j < rhs.size(); j++) {
                        set<Symbol> firstSet = FIRST(rhs[j]);
                        for (const Symbol &sym : firstSet) {
                            if (sym != epsilon)
                                firstBeta.insert(sym);
                        }
                        if (firstSet.find(epsilon) == firstSet.end()) {
                            betaNullable = false;
                            break;
                        }
                    }
                    size_t oldSize = followSets[B].size();
                    followSets[B].insert(firstBeta.begin(), firstBeta.end());
                    if (betaNullable) {
                        followSets[B].insert(followSets[A].begin(), followSets[A].end());
                    }
                    if (followSets[B].size() > oldSize)
                        changed = true;
                }
            }
        }
    }
    return followSets[symbol];
}



void parseTable::buildActionTable(parseState initialState, ProductionRule startProductionRule){

    stack<parseState> workList;
    initialState = findOrAddState(initialState, workList);

    while(!workList.empty()){
        parseState currentState = workList.top();
        workList.pop();

        for(LRitem item: currentState.getItems()){
            if(item.isComplete()) {

                if(item.getRuleIndex() == startProductionRule.ruleIndex){
                    actionTable[currentState][endMarker] = Action(ActionType::ACCEPT);
                }

                for(Symbol term: FOLLOW(item.getLHS())){
                    if(actionTable[currentState][term].has_value() and actionTable[currentState][term].value().type == ActionType::REDUCE and actionTable[currentState][term].value().reduceRule.ruleIndex != item.getRuleIndex()){
                        cerr<<"Error: Reduce and Reduce conflict"<<endl;
                    }else
                    actionTable[currentState][term] = Action(ActionType::REDUCE, allProductionRules[item.getRuleIndex()]);
                }
                continue;
            }

            if(g.isTerminal(item.getNextSymbol())){
                parseState nextState = shift(currentState, item.getNextSymbol()).value();
                parseState nextStateRef = findOrAddState(nextState, workList);
                if(actionTable[currentState][item.getNextSymbol()].has_value() and actionTable[currentState][item.getNextSymbol()].value().type == ActionType::SHIFT and actionTable[currentState][item.getNextSymbol()].value().targetState.stateID != nextStateRef.stateID){
                    cerr<<"Error: Shift and Reduce conflict"<<endl;
                }else
                actionTable[currentState][item.getNextSymbol()] = Action(ActionType::SHIFT, nextStateRef);
            }

            if(g.isNonTerminal(item.getNextSymbol())){
                parseState nextState = shift(currentState, item.getNextSymbol()).value();
                parseState nextStateRef = findOrAddState(nextState, workList);
                if(gotoTable[currentState][item.getNextSymbol()].has_value() and gotoTable[currentState][item.getNextSymbol()].value().type == ActionType::SHIFT and gotoTable[currentState][item.getNextSymbol()].value().targetState.stateID != nextStateRef.stateID){
                    cerr<<"Error: Shift and Goto conflict"<<endl;
                }
                gotoTable[currentState][item.getNextSymbol()] = Action(ActionType::SHIFT, nextStateRef);
            }
        }
    }

}

Grammar parseTable::getGrammar(){
    return g;
}

parseTable::parseTable(){}
parseTable::parseTable(Grammar g){
    this->g = g;
    actionTable.clear();
    gotoTable.clear();
    allProductionRules.clear();
    visitedStates.clear();

    Symbol augmentedStartSymbol = Symbol("S'");
    Symbol start = g.getStartSymbol();

    ProductionRule augmentedStartSymbolRule = ProductionRule(augmentedStartSymbol, vector<Symbol>{start}, allProductionRules.size());
    allProductionRules.push_back(augmentedStartSymbolRule);
    fillAllProductionRules();

    LRitem augmentedStartSymbolItem = LRitem(augmentedStartSymbol, vector<Symbol>{start}, 0, augmentedStartSymbolRule.ruleIndex);
    ruleIndexMap[{augmentedStartSymbol, vector<Symbol>{start}}] = augmentedStartSymbolRule.ruleIndex;
    parseState initialState = parseState(vector<LRitem>{augmentedStartSymbolItem});
    initialState = closure(initialState);
    this-> initialState = initialState;




    buildActionTable(initialState, augmentedStartSymbolRule);
    cout<<endl;

    buildLookupTablesById();

}


void parseTable::buildLookupTablesById(){
    for (const auto& [state, stateMap] : actionTable) {
        actionTableById[state.stateID] = stateMap;
    }

    for(const auto& [state, stateMap] : gotoTable){
        for(const auto& [nonTerminal, action] : stateMap){
            if(!action.has_value()) continue;
            gotoTableById[state.stateID][nonTerminal] = action.value().targetState.stateID;
        }
    }
}

optional<Action> parseTable::queryActionTable(int stateId, const Symbol& terminal) const{
    auto it = actionTableById.find(stateId);
    if (it == actionTableById.end()) return nullopt; // State not found
    auto actionIt = it->second.find(terminal);
    if (actionIt == it->second.end()) return nullopt; // Terminal not found
    return actionIt->second;
}
optional<int> parseTable::queryGotoTable(int stateId, const Symbol& nonTerminal) const{
    auto it = gotoTableById.find(stateId);
    if (it == gotoTableById.end()) return nullopt; // State not found
    auto actionIt = it->second.find(nonTerminal);
    if (actionIt == it->second.end()) return nullopt; // Non-terminal not found
    return actionIt->second;
}
const vector<ProductionRule> parseTable::getAllProductionRules() const{
    return allProductionRules;
}


int parseTable::getInitialStateID() const{
    return initialState.stateID;
}

void parseTable::printTable() {
    std::cout << "=== SLR(1) Parse Table ===" << std::endl << std::endl;

    std::cout << "--- States (LR(0) Items) ---" << std::endl;
    std::vector<parseState> sortedStates(visitedStates.begin(), visitedStates.end());
    std::sort(sortedStates.begin(), sortedStates.end(), [](const parseState& a, const parseState& b) {
        return a.stateID < b.stateID;
    });
    for (const auto& state : sortedStates) {
        state.print(); // Uses the improved parseState::print()
        std::cout << std::endl; // Separation between states
    }
    std::cout << std::endl;

    // 2. Prepare Headers for Action/Goto Tables
    std::vector<Symbol> terminalsList;
    std::vector<Symbol> nonTerminalsList;
    Symbol augmentedStart; // Placeholder for augmented start symbol
    if (!allProductionRules.empty()) {
        augmentedStart = allProductionRules[0].lhs; // Assuming rule 0 is S' -> S
    }

    // Collect terminal symbols, excluding epsilon
    for (const auto& t : g.getTerminals()) {
        if (t != epsilon)
            terminalsList.push_back(t);
    }
    // Ensure '$' (end marker) is present
    bool hasEndMarker = false;
    for (const auto& t : terminalsList) {
        if (t == endMarker) {
            hasEndMarker = true;
            break;
        }
    }
    if (!hasEndMarker)
        terminalsList.push_back(endMarker);

    // Collect non-terminal symbols, excluding augmented start symbol
    for (const auto& nt : g.getNonTerminals()) {
        if (nt != augmentedStart)
            nonTerminalsList.push_back(nt);
    }

    // Sort headers for consistent column order
    auto symbolSort = [](const Symbol& a, const Symbol& b) { return a.id < b.id; };
    std::sort(terminalsList.begin(), terminalsList.end(), symbolSort);
    std::sort(nonTerminalsList.begin(), nonTerminalsList.end(), symbolSort);

    // 3. Determine Column Widths (Simplified fixed width example)
    const int stateWidth = 6;
    const int actionWidth = 7; // Accommodates "acc", "sXXX", "rXXX", " - "
    const int gotoWidth = 5;   // Accommodates " XXX", " - "

    // 4. Print Action Table
    std::cout << "--- ACTION Table ---" << std::endl;
    // Header Row
    std::cout << std::left << std::setw(stateWidth) << "State" << "|";
    for (const auto& t : terminalsList) {
        std::cout << std::right << std::setw(actionWidth) << t.smbl << "|";
    }
    std::cout << std::endl;
    // Separator Row
    std::cout << std::string(stateWidth, '-') << "+";
    for (size_t i = 0; i < terminalsList.size(); ++i) {
        std::cout << std::string(actionWidth, '-') << "+";
    }
    std::cout << std::endl;

    // Data Rows for Action Table
    for (const auto& state : sortedStates) {
        std::cout << std::left << std::setw(stateWidth) << state.stateID << "|";
        auto actionRowIt = actionTable.find(state);
        for (const auto& t : terminalsList) {
            std::string entry = " - "; // Default for error/empty
            if (actionRowIt != actionTable.end()) {
                auto actionIt = actionRowIt->second.find(t);
                if (actionIt != actionRowIt->second.end() && actionIt->second.has_value()) {
                    entry = actionIt->second->toString(); // Use concise string
                }
            }
            std::cout << std::right << std::setw(actionWidth) << entry << "|";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;

    // 5. Print Goto Table
    std::cout << "--- GOTO Table ---" << std::endl;
    // Header Row
    std::cout << std::left << std::setw(stateWidth) << "State" << "|";
    for (const auto& nt : nonTerminalsList) {
        std::cout << std::right << std::setw(gotoWidth) << nt.smbl << "|";
    }
    std::cout << std::endl;
    // Separator Row
    std::cout << std::string(stateWidth, '-') << "+";
    for (size_t i = 0; i < nonTerminalsList.size(); ++i) {
        std::cout << std::string(gotoWidth, '-') << "+";
    }
    std::cout << std::endl;

    // Data Rows for Goto Table
    for (const auto& state : sortedStates) {
        std::cout << std::left << std::setw(stateWidth) << state.stateID << "|";
        auto gotoRowIt = gotoTable.find(state);
        for (const auto& nt : nonTerminalsList) {
            std::string entry = " - "; // Default for error/empty
            if (gotoRowIt != gotoTable.end()) {
                auto gotoIt = gotoRowIt->second.find(nt);
                if (gotoIt != gotoRowIt->second.end() && gotoIt->second.has_value()) {
                    // GOTO action implies SHIFT, so print target state ID
                    entry = std::to_string(gotoIt->second->targetState.stateID);
                }
            }
            std::cout << std::right << std::setw(gotoWidth) << entry << "|";
        }
        std::cout << std::endl;
    }
    std::cout << "==========================" << std::endl;

    for (Symbol s : g.getTerminals()) {
        std::cout << s.smbl << " -> ";
        for (Symbol term : FIRST(s)) {
            std::cout << term.smbl << " ";
        }
        std::cout << std::endl;
    }

    for (Symbol s : g.getNonTerminals()) {
        std::cout << s.smbl << " -> ";
        for (Symbol term : FIRST(s)) {
            std::cout << term.smbl << " ";
        }
        std::cout << std::endl;
    }
}