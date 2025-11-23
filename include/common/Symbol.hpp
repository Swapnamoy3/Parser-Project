#pragma once
#include <string>

class Symbol{
    public:
    std::string smbl; // to show during print
    int id;

    static int count;
    static int getID();


    public:
    std::string name;
    void setName(std::string name);
    Symbol();

    Symbol(const Symbol& other);

    Symbol(std::string smbl);

    bool operator==(const Symbol& other) const;

    bool operator!=(const Symbol& other) const;

    bool operator<(const Symbol& other) const;

};

extern Symbol epsilon;
extern Symbol endMarker;