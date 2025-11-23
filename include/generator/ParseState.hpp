#pragma once
#include "generator/LRItem.hpp"
#include <vector>
#include <set>

class parseState{
    static int count;
    static int getID();

    std::vector<LRitem> items;

    public:
    int stateID;
    parseState();
    parseState(const parseState& other);

    parseState(std::vector<LRitem> items);
    parseState(std::set<LRitem> items);

    std::vector<LRitem> getItems() const;

    std::set<LRitem> getItemSet() const;

    bool operator==(const parseState& other) const;

    bool operator<(const parseState& other) const;

    parseState operator=(const parseState& other);

    void print() const;
};