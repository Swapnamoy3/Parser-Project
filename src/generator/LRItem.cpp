#include "generator/LRItem.hpp"
#include <iostream>

using namespace std;

LRitem::LRitem(){
    dotPos = 0;
}

LRitem::LRitem(Symbol lhs, vector<Symbol> rhs, int dotPos, int ruleIndex ){
    this -> lhs = lhs;
    this -> rhs = rhs;
    this -> dotPos = dotPos;
    this -> ruleIndex = ruleIndex;
}

LRitem LRitem::getNextItem() const{
    return LRitem(lhs, rhs, dotPos + 1, ruleIndex);
}


bool LRitem::isComplete() const{
    if(rhs.size() == 1 and rhs[0] == epsilon) return true;
    return dotPos >= rhs.size();
}

Symbol LRitem::getNextSymbol() const{
    if(dotPos < rhs.size()) return rhs[dotPos];
    else{
        cerr<<"Error: Dot position out of bounds"<<endl;
        exit(1);
    }
    return epsilon;
}

void LRitem::setRuleIndex(int idx){
    ruleIndex = idx;
}

int LRitem::getRuleIndex() const{
    return ruleIndex;
}

bool LRitem::operator==(const LRitem& other) const {
    return dotPos == other.dotPos && lhs == other.lhs && rhs == other.rhs;
}

bool LRitem::operator<(const LRitem& other) const {
    // First compare by LHS
    if(lhs.smbl != other.lhs.smbl) return lhs.smbl < other.lhs.smbl;

    // Then compare RHS vectors
    if(rhs.size() != other.rhs.size()) return rhs.size() < other.rhs.size();

    // Compare each symbol in RHS
    for(size_t i = 0; i < rhs.size(); i++) {
        if(rhs[i].smbl != other.rhs[i].smbl)
            return rhs[i].smbl < other.rhs[i].smbl;
    }

    // Finally compare dot positions
    return dotPos < other.dotPos;
}


void LRitem::print() const {
    std::cout << lhs.smbl << " ->"; // Space after ->

    // Handle epsilon rule cleanly: A -> .
    if (rhs.empty() || (rhs.size() == 1 && rhs[0] == epsilon)) {
        std::cout << " ."; // Dot indicating empty production
    } else {
        for (size_t i = 0; i < rhs.size(); ++i) {
            if (i == dotPos) {
                std::cout << " ."; // Print dot before the symbol
            }
            std::cout << " " << rhs[i].smbl; // Space before symbol
        }
        // If dot is at the very end
        if (dotPos == rhs.size()) {
            std::cout << " .";
        }
    }
    // Optionally print rule index for debugging:
    // if (ruleIndex != -1) {
    //    std::cout << "  (Rule " << ruleIndex << ")";
    // }
}

Symbol LRitem::getLHS() const { return lhs; }
vector<Symbol> LRitem::getRHS() const { return rhs; }
int LRitem::getDotPos() const { return dotPos; }