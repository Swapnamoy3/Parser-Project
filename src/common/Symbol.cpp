#include "common/Symbol.hpp"

int Symbol::count = 0;

Symbol epsilon("epsilon");
Symbol endMarker("$");

int Symbol::getID(){
    return count++;
}

void Symbol::setName(std::string name){
    this->name = name;
}

Symbol::Symbol(){
    smbl = ""; 
    id = -1;
}

Symbol::Symbol(const Symbol& other) {
    this->smbl = other.smbl;
    this->id = other.id;
}

Symbol::Symbol(std::string smbl){
    this->smbl = smbl;
    this->id = getID();
}

bool Symbol::operator==(const Symbol& other) const {
    return this->id == other.id;
}

bool Symbol::operator!=(const Symbol& other) const {
    return this->id != other.id;
}

bool Symbol::operator<(const Symbol& other) const {
    return this->id > other.id;
}