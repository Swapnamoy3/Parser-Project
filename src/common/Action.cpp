#include "common/Action.hpp"
#include <iostream>
#include <sstream>
#include <cassert>

ProductionRule::ProductionRule(Symbol lhs, std::vector<Symbol> rhs, int ruleIndex) : lhs(lhs), rhs(rhs), ruleIndex(ruleIndex) {}

bool ProductionRule::operator==(const ProductionRule& other) const {
    return lhs == other.lhs && rhs == other.rhs;
}
bool ProductionRule::operator<(const ProductionRule& other) const {
    if (lhs < other.lhs) return true;
    if (other.lhs < lhs) return false;
    return rhs < other.rhs;
}

std::string ProductionRule::toString() const{
    std::string result = lhs.smbl + " -> ";
    for (const auto& sym : rhs) {
        result += sym.smbl + " ";
    }
    return result;
}
void ProductionRule::print() const {
    std::cout << lhs.smbl << " ->";
    // Handle epsilon cleanly
    if (rhs.empty() || (rhs.size() == 1 && rhs[0] == epsilon)) {
        std::cout << " epsilon"; // Explicitly state epsilon
    } else {
       for(const auto& sym : rhs) {
           std::cout << " " << sym.smbl; // Space before each symbol
       }
    }
    // Optionally print rule index
    // std::cout << "  (Rule " << ruleIndex << ")";
}

Action::Action(ActionType t) : type(t) {}

Action::Action(ActionType t, parseState state) : type(t), targetState(state) {
    assert(t == ActionType::SHIFT);
}

Action::Action(ActionType t, ProductionRule rule) : type(t), reduceRule(rule) {
    assert(t == ActionType::REDUCE);
}

std::string Action::toString() const {
    std::stringstream ss;
    switch (type) {
        case ActionType::SHIFT:  ss << "s" << targetState.stateID; break;
        case ActionType::REDUCE: ss << "r" << reduceRule.ruleIndex; break;
        case ActionType::ACCEPT: ss << "acc"; break;
        case ActionType::ERROR:  ss << " - "; break; // Use " - " or "" for empty/error cells
        default:                 ss << "???"; break;
    }
    return ss.str();
}

 void Action::print() const {
    switch (type) {
    case ActionType::SHIFT:
        std::cout << "SHIFT to State " << targetState.stateID;
        break;
    case ActionType::REDUCE:
        std::cout << "REDUCE using rule " << reduceRule.ruleIndex << ": ";
        reduceRule.print(); // Use ProductionRule::print
        break;
    case ActionType::ACCEPT:
        std::cout << "ACCEPT";
        break;
    case ActionType::ERROR:
         std::cout << "ERROR";
        break;
    default:
         std::cout << "Unknown Action";
        break;
    }
}