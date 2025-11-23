#pragma once
#include <string>
#include <vector>
#include <regex>

typedef struct {
    std::string type;
    std::string regexPattern;
} Regex;

typedef struct {
    std::string tokenType;
    std::string tokenValue;
    int line;
} Token;

class Lexer {
public:
    Lexer();
    std::vector<Token> tokenizeLine(const std::string& line, int LineNo = 1);
private:
    std::vector<Regex> tokenPatterns;
    void initPythonLikeTokens();
};