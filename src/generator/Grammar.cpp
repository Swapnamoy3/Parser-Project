#include "generator/Grammar.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>

using namespace std;

Symbol Grammar::getOrCreateSymbol(const string& s) {
    if (symbolMap.find(s) == symbolMap.end()) {
        symbolMap.emplace(s, Symbol(s));
    }
    return symbolMap.at(s);
}

Grammar::Grammar(){}

void  Grammar::readGrammarFile(string filename){
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error opening file: " << filename << endl;
        return;
    }

    vector<vector<string>> lineParts;
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        vector<string> parts;
        string part;
        while (ss >> part) {
            parts.push_back(part);
        }
        lineParts.push_back(parts);
    }
    file.close();


    set<string> lhsStrings;
    for(vector<string>& parts: lineParts){
        if(parts.size() < 2){
            cerr << "Invalid grammar rule: " << line << endl;
            return;
        }

        if(parts[1] != "->"){
            cerr << "Invalid grammar rule: " << line << endl;
            return;
        }

        if(!isStartSet){
            start = getOrCreateSymbol(parts[0]);
            isStartSet = true;
        }
        lhsStrings.insert(parts[0]);
    }

    for(vector<string>& parts: lineParts){
        if(parts.size() == 2){
            Symbol lhs = getOrCreateSymbol(parts[0]);
            nonTerminals.insert(lhs);

            vector<Symbol> rhs;

            rhs.push_back(epsilon);
            productionRules[lhs].push_back(rhs);
        } // epsilon productions
        else{
            Symbol lhs = getOrCreateSymbol(parts[0]);
            nonTerminals.insert(lhs);

            vector<Symbol> rhs;
            for(int i = 2; i < parts.size(); i++){
                Symbol rhsSymbol = getOrCreateSymbol(parts[i]);
                rhs.push_back(rhsSymbol);

                if(lhsStrings.find(rhsSymbol.smbl) == lhsStrings.end()){
                    terminals.insert(rhsSymbol);
                }else{
                    nonTerminals.insert(rhsSymbol);
                }
            }

            productionRules[lhs].push_back(rhs);
        }

    }
}

bool Grammar::isTerminal(Symbol symbol){
    return terminals.find(symbol) != terminals.end();
}

bool Grammar::isNonTerminal(Symbol symbol){
    return nonTerminals.find(symbol) != nonTerminals.end();
}

set<Symbol> Grammar::getTerminals() const{
    return terminals;
}

set<Symbol> Grammar::getNonTerminals() const{
    return nonTerminals;
}

map<Symbol, vector<vector<Symbol>>>& Grammar::getProductionRules(){
    return productionRules;
}

Symbol Grammar::getStartSymbol(){
    return start;
}

Symbol Grammar::getSymbol(string s){
    if(symbolMap.find(s) == symbolMap.end()){
        cerr<<"Error: Symbol not found "<<s<<endl;
        exit(1);
    }
    return symbolMap.at(s);
}

void Grammar::printGrammar() const {
    std::cout << "--- Grammar Definition ---" << std::endl;

    // Print Non-terminals
    std::cout << "Non-terminals: {";
    bool first = true;
    for(const auto& nt : nonTerminals) { // Assumes nonTerminals is std::set for sorted order
        if (!first) std::cout << ", ";
        std::cout << nt.smbl; // Assumes smbl is accessible or use getter
        first = false;
    }
    std::cout << "}" << std::endl;

    // Print Terminals
    std::cout << "Terminals:     {";
    first = true;
    for(const auto& t : terminals) { // Assumes terminals is std::set for sorted order
        if (t == epsilon) continue; // Don't print epsilon symbol itself here
        if (!first) std::cout << ", ";
        std::cout << t.smbl; // Assumes smbl is accessible or use getter
        first = false;
    }
    std::cout << "}" << std::endl;

    // Print Start Symbol
    if (isStartSet) {
        std::cout << "Start Symbol:  " << start.smbl << std::endl; // Assumes smbl is accessible
    } else {
        std::cout << "Start Symbol:  (Not Set)" << std::endl;
    }

    // Print Production Rules
    std::cout << "Production Rules:" << std::endl;
    if (productionRules.empty()) {
        std::cout << "  (No rules defined)" << std::endl;
    } else {
        int ruleNum = 0; // Consistent rule numbering for reference
        // Iterate through the map (ordered by LHS Symbol if std::map)
        for(const auto& pair : productionRules) {
            const Symbol& lhs = pair.first;
            const auto& rulesForLHS = pair.second;
            for(const auto& rhs : rulesForLHS) {
                 // Find the rule index if stored (e.g., from allProductionRules in parseTable)
                 // This part might require access to the parseTable's rule list or a similar mapping
                 // For now, just number them sequentially as printed.
                 // int displayedRuleIndex = findRuleIndex(lhs, rhs); // Hypothetical function
                 int displayedRuleIndex = ruleNum++; // Simple sequential numbering

                std::cout << "  (" << std::setw(2) << displayedRuleIndex << ") " << lhs.smbl << " ->";
                if (rhs.empty() || (rhs.size() == 1 && rhs[0] == epsilon)) {
                    std::cout << " epsilon";
                } else {
                    for(const auto& sym : rhs) {
                        std::cout << " " << sym.smbl;
                    }
                }
                std::cout << std::endl;
            }
        }
    }
    std::cout << "------------------------" << std::endl;
}