#include "generator/ParseState.hpp"
#include <iostream>

int parseState::count = 0;

int parseState::getID(){
    return count++;
}

parseState::parseState(){
    this->stateID = getID();
}

parseState::parseState(const parseState& other) {
    this->items = other.items;
    this->stateID = other.stateID;
}

parseState::parseState(std::vector<LRitem> items){
    this->items = items;
    this->stateID = getID();
}

parseState::parseState(std::set<LRitem> items){
    this->items = std::vector<LRitem>(items.begin(), items.end());
    this->stateID = getID();
}

std::vector<LRitem> parseState::getItems() const{
    return items;
}

std::set<LRitem> parseState::getItemSet() const{
    return std::set<LRitem>(items.begin(), items.end());
}

bool parseState::operator==(const parseState& other) const {
    return items == other.items;
}

bool parseState::operator<(const parseState& other) const {
    bool res = items < other.items;
    return res;
}

parseState parseState::operator=(const parseState& other){
    if(this != &other){
        this->items = other.items;
        this->stateID = other.stateID;
    }
    return *this;
}

void parseState::print() const {
    std::cout << "--- State " << stateID << " ---" << std::endl;
    const std::vector<LRitem>& current_items = getItems(); // Use getter
    if (current_items.empty()) {
        std::cout << "  (No items)" << std::endl;
    } else {
        for (const LRitem& item : current_items) {
            std::cout << "  ";
            item.print();
            std::cout << std::endl;
        }
    }
}