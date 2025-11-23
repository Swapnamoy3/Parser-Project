#include "frontend/Lexer.hpp"
#include <iostream>
#include <iomanip>

Lexer::Lexer() {
    initPythonLikeTokens();
}

void Lexer::initPythonLikeTokens() {
    // --- Tokens to Ignore ---
    // 1. Comments (Python-style '#' to end of line)
    tokenPatterns.push_back({"COMMENT", R"(#.*)"});

    // 2. Whitespace (Spaces, Tabs - *exclude* newline \n)
    tokenPatterns.push_back({"WHITESPACE", R"([ \t]+)"});

    // --- Tokens to Capture ---
    // Order matters: Keywords before IDs, Floats before Ints, Newline relatively early.

    // 3. Newline Character (Explicit terminal in the grammar)
    tokenPatterns.push_back({"NEWLINE", R"(\n)"});

    // 4. String Literals (Double or single quotes, handling escaped quotes)
    tokenPatterns.push_back({"STRING_LITERAL", R"("([^"\\]|\\.)*"|'([^'\\]|\\.)*')"});

    // 5. Keywords (Use word boundaries \b)
    //    Match the terminal names used in the grammar (e.g., PRINT, FOR)
    tokenPatterns.push_back({"PRINT", R"(\bprint\b)"});
    tokenPatterns.push_back({"FOR", R"(\bfor\b)"});
    tokenPatterns.push_back({"IN", R"(\bin\b)"});
    tokenPatterns.push_back({"TRUE", R"(\bTrue\b)"});   // Use Python's capitalization
    tokenPatterns.push_back({"FALSE", R"(\bFalse\b)"}); // Use Python's capitalization
    tokenPatterns.push_back({"ENDFOR", R"(\bendfor\b)"});

    // 6. Floating Point Literals (Before Integer)
    tokenPatterns.push_back({"FLOAT_LITERAL", R"(\b\d+\.\d*\b|\b\.\d+\b)"});

    // 7. Integer Literals
    tokenPatterns.push_back({"INT_LITERAL", R"(\b\d+\b)"});

    // 8. Identifiers (After keywords)
    tokenPatterns.push_back({"ID", R"([a-zA-Z_][a-zA-Z0-9_]*)"});

    // 9. Operators (Match terminal names)
    tokenPatterns.push_back({"ASSIGN", R"(=)"});
    tokenPatterns.push_back({"PLUS", R"(\+)"});
    tokenPatterns.push_back({"MINUS", R"(-)"});
    tokenPatterns.push_back({"STAR", R"(\*)"});
    tokenPatterns.push_back({"SLASH", R"(\/)"});

    // 10. Punctuation / Delimiters (Match terminal names)
    tokenPatterns.push_back({"LPAREN", R"(\()"});
    tokenPatterns.push_back({"RPAREN", R"(\))"});
    tokenPatterns.push_back({"LBRACKET", R"(\[)"});
    tokenPatterns.push_back({"RBRACKET", R"(\])"});
    tokenPatterns.push_back({"COMMA", R"(,)"});
    tokenPatterns.push_back({"COLON", R"(:)"});
}

std::vector<Token> Lexer::tokenizeLine(const std::string& line, int LineNo) {
    std::vector<Token> tokens;
    std::string remaining = line;

    while (!remaining.empty()) {
        bool matchedThisIteration = false;

        for (const Regex& tokenPattern : tokenPatterns) {
            std::regex pattern(tokenPattern.regexPattern);
            std::smatch match;

            if (std::regex_search(remaining, match, pattern, std::regex_constants::match_continuous)) {
                std::string matchedString = match.str(0); // The matched token value

                if (tokenPattern.type != "COMMENT" && tokenPattern.type != "WHITESPACE") {
                     tokens.push_back({tokenPattern.type, matchedString, LineNo});
                }

                remaining = match.suffix().str(); // Update remaining part of the line
                matchedThisIteration = true;
                break; // Move to the next part of the string
            }
        }

        // If no pattern matched
        if (!matchedThisIteration) {
             // Report an unknown character/token
             tokens.push_back({"UNKNOWN", std::string(1, remaining[0]), LineNo});
             remaining = remaining.substr(1); // Consume one character and continue
        }
    }

    return tokens;
}
