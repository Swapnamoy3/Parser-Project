#include "frontend/Parser.hpp"
#include <iostream>

int main(){
    // Initialization
    std::cout << "Initializing Grammar and Lexer Patterns..." << std::endl;
    Grammar g;
    try {
        g.readGrammarFile("../data/grammar.txt");
        g.printGrammar();
    } catch (const std::exception& e) {
        std::cerr << "Error reading grammar file: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Unknown error reading grammar file." << std::endl;
        return 1;
    }
    std::cout << std::endl;

    std::cout << "\nCreating Parser..." << std::endl;
    Parser p(g);
    p.printParseTable();
    std::cout << std::endl;

    std::cout << "Reading Input File 'input.py'..." << std::endl;
    try {
        p.readInputFile("../data/input.py");
    } catch (const std::exception& e) {
        std::cerr << "Error reading input file: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Unknown error reading input file." << std::endl;
        return 1;
    }


    bool success = p.parse();

    if (success) {
        std::cout << "\nInput successfully parsed according to the grammar." << std::endl;
    } else {
        std::cout << "\nInput parsing failed." << std::endl;
    }

    return success ? 0 : 1;
}


