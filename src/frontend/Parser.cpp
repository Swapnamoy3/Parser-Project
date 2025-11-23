#include "frontend/Parser.hpp"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <stack>

using namespace std;

void Parser::setInput(const vector<Symbol>& tokens) {
    this->input = tokens;
    visited.resize(tokens.size(), false);
}

Parser::Parser(Grammar& g) : grammar(g) {
    std::cout << "  Building Parse Table..." << std::endl;
    this->pt = parseTable(grammar);
    std::cout << "  Building Lookup Tables by ID..." << std::endl;
    this->pt.buildLookupTablesById();
    std::cout << "  Fetching Production Rules..." << std::endl;
    this->allProductionRules = pt.getAllProductionRules();
    std::cout << "Parser Initialized." << std::endl;
}


void Parser::readInputFile(string filename){
    cout<<"\n\n\n\n\n\n";

    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error opening file: " << filename << endl;
        exit(1);
    }

    string line;
    int lineNo = 1;
    vector<Symbol> fileTokens;

    std::cout << "  Tokenizing file..." << std::endl;
    while (getline(file, line)) {
        vector<Token> tokens = lexer.tokenizeLine(line + "\n");

        int col = 0;
        int scope = 1;
        for(const Token& token: tokens){
            if(token.tokenType == "UNKNOWN"){
                cerr << "Lexer Error: Unknown token '" << token.tokenValue << "' at line " << lineNo << endl;
                exit(1);
            }


            Symbol sym;
            try {
                sym = grammar.getSymbol(token.tokenType);
                sym.name = token.tokenValue;
            } catch (const std::out_of_range& oor) {
                cerr << "Lexer/Grammar Mismatch: Token type '" << token.tokenType
                    << "' from lexer is not a defined symbol in the grammar (check grammar.txt and initPythonLikeTokens)." << endl;
                exit(1);
            } catch (...) {
                cerr << "Error finding symbol for token type '" << token.tokenType << "'" << endl;
                exit(1);
            }
            fileTokens.push_back(sym);
            if(token.tokenType == "COLON") {
                scope++;
                symbolTable.enterScope();
            }
            if(token.tokenType == "ENDFOR"){
                scope--;
                symbolTable.printAllScopes();
                symbolTable.exitScope();
            }

            col++;
            if(token.tokenType == "ID"){
                SymbolInfo info(token.tokenValue, lineNo, col, scope);
                symbolTable.insert(token.tokenValue, info);
            }
        }
        lineNo++;
    }
    file.close();
    std::cout << "  Tokenization complete." << std::endl;

    fileTokens.push_back(endMarker);

    std::cout << "Input Tokens (including $): ";
    for(const auto& sym : fileTokens) { std::cout << sym.smbl << " "; } // Changed from std::endl to " " to match original output
    std::cout << std::endl;

    setInput(fileTokens);

    symbolTable.printAllScopes();
    symbolTable.exitScope();

    cout<<"\n\n\n\n\n\n";

}


bool Parser::parse(){


    for(Symbol sym: input){
        cout<<sym.smbl<<" ";
    }
    std::cout << "\n--- Starting SLR Parse ---" << std::endl;
    if (input.empty()) {
         std::cerr << "Parse Error: No input tokens (input vector is empty)." << std::endl;
         return false;
    }
    if (input.back() != endMarker) {
        std::cerr << "Parse Error: Input stream does not end with the end marker ($)." << std::endl;
        return false;
    }


    std::stack<int> stateStack;

    stateStack.push(pt.getInitialStateID());
    std::cout << "Initial State: " << stateStack.top() << std::endl;

    size_t inputPtr = 0;
    size_t tokenPtr = 0;

    while (true) {
        if (stateStack.empty()) {
             std::cerr << "Parse Error: State stack became empty unexpectedly." << std::endl;
             return false;
        }
        int currentStateId = stateStack.top();

        if (inputPtr >= input.size()) {
             std::cerr << "Parse Error: Input pointer went past end of input stream." << std::endl;
             return false;
        }
        Symbol currentInputSymbol = input[inputPtr];




        std::cout << "Stack Top: " << std::setw(3) << currentStateId
                  << ", Input: '" << std::setw(15) << currentInputSymbol.smbl << "' (ID:" << currentInputSymbol.id << ") -> ";

        std::optional<Action> actionOpt = pt.queryActionTable(currentStateId, currentInputSymbol);

        if (!actionOpt.has_value()) {
            std::cerr << "\nParse Error: No action found in table for State " << currentStateId
                      << " and Input Symbol '" << currentInputSymbol.smbl << "' (ID: " << currentInputSymbol.id << ")" << std::endl;
            // TODO: Add better error reporting (e.g., list expected tokens based on the table row)
            return false;
        }

        Action action = actionOpt.value();

        switch (action.type) {
            case ActionType::SHIFT: {
                int targetStateId = action.targetState.stateID;
                std::cout << "Action: SHIFT " << targetStateId << std::endl;

                stateStack.push(targetStateId);
                inputPtr++;
                break;
            }
            case ActionType::REDUCE: {
                const ProductionRule& rule = action.reduceRule;
                int ruleIndex = rule.ruleIndex;
                Symbol lhs = rule.lhs;
                size_t rhsLength = rule.rhs.size();

                if (rhsLength == 1 && rule.rhs[0] == epsilon) {
                    rhsLength = 0;
                }

                std::cout << "Action: REDUCE " << ruleIndex << " (Rule: ";
                rule.print();
                std::cout << ", Pop " << rhsLength << " states)" << std::endl;


                if (stateStack.size() <= rhsLength) {
                    std::cerr   << "\nParse Error: State stack underflow during REDUCE. Trying to pop "
                                << rhsLength << " states, but stack size is " << stateStack.size()
                                << ". (Rule " << ruleIndex << ")" << std::endl;
                    return false;
                }
                for (size_t i = 0; i < rhsLength; ++i) {
                    stateStack.pop();
                }

                if (stateStack.empty()) {
                    std::cerr << "\nParse Error: State stack became empty after popping for REDUCE." << std::endl;
                    return false;
                }
                int stateAfterPop = stateStack.top();

                // --- GOTO Lookup ---
                std::optional<int> gotoStateIdOpt = pt.queryGotoTable(stateAfterPop, lhs);

                if (!gotoStateIdOpt.has_value()) {
                    std::cerr   << "\nParse Error: No GOTO found in table for State " << stateAfterPop
                                << " and Non-terminal '" << lhs.smbl << "' after reducing rule " << ruleIndex << std::endl;
                    return false;
                }

                int gotoStateId = gotoStateIdOpt.value();
                std::cout << "       GOTO[" << stateAfterPop << ", " << lhs.smbl << "] -> " << gotoStateId << std::endl;

                stateStack.push(gotoStateId);

                break;
            }
            case ActionType::ACCEPT: {
                std::cout << "Action: ACCEPT" << std::endl;
                if (currentInputSymbol == endMarker) {
                     if (inputPtr == input.size() - 1) {
                         std::cout << "\n--- Parse Successful ---" << std::endl;
                         return true;
                     } else {
                          std::cerr << "\nParse Error: ACCEPT action occurred, but there are remaining input symbols after '$'." << std::endl;
                          std::cout << "Remaining input index: " << inputPtr << ", Total size: " << input.size() << std::endl;
                          return false;
                     }
                } else {
                    std::cerr << "\nParse Error: ACCEPT action occurred, but current input symbol is '"
                              << currentInputSymbol.smbl << "' (expected '$')." << std::endl;
                    return false;
                }
            }
            case ActionType::ERROR: {
                std::cerr << "\nParse Error: Explicit ERROR action encountered in table for State " << currentStateId
                          << " and Input '" << currentInputSymbol.smbl << "'" << std::endl;
                return false;
            }
            default: {
                 std::cerr << "\nInternal Error: Unknown action type encountered in parse loop!" << std::endl;
                 return false;
            }
        }

    }
    std::cerr << "\nInternal Error: Exited parse loop unexpectedly." << std::endl;
    return false;
}


void Parser::printParseTable() {
    pt.printTable();
}