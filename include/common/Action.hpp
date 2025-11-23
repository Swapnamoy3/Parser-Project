#pragma once
#include "common/Symbol.hpp"
#include "generator/ParseState.hpp"
#include <vector>
#include <string>

struct ProductionRule {
    Symbol lhs;
    std::vector<Symbol> rhs;
    int ruleIndex;

    ProductionRule() = default;
    ProductionRule(Symbol lhs, std::vector<Symbol> rhs, int ruleIndex);

    bool operator==(const ProductionRule& other) const;
    bool operator<(const ProductionRule& other) const;

    std::string toString() const;
    void print() const;
};

enum class ActionType {
    SHIFT,
    REDUCE,
    ACCEPT,
    ERROR
};

struct Action {
    ActionType type = ActionType::ERROR;
    parseState targetState;
    ProductionRule reduceRule;

    Action() = default;

    Action(ActionType t);

    Action(ActionType t, parseState state);

    Action(ActionType t, ProductionRule rule);

    std::string toString() const;

     void print() const;
};