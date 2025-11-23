#pragma once
#include "common/Symbol.hpp"
#include <vector>

class LRitem{
    Symbol lhs;
    std::vector<Symbol> rhs;
    int dotPos;

    int ruleIndex = 0;

    public:
    LRitem();
    LRitem(Symbol lhs, std::vector<Symbol> rhs, int dotPos, int ruleIndex );

    LRitem getNextItem() const;

    bool isComplete() const;

    Symbol getNextSymbol() const;

    void setRuleIndex(int idx);

    int getRuleIndex() const;

    bool operator==(const LRitem& other) const;

    bool operator<(const LRitem& other) const;

    void print() const;

    Symbol getLHS() const;
    std::vector<Symbol> getRHS() const;
    int getDotPos() const;
};