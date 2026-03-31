#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>

enum class TokenType {
    HEADING_MARKER, // #
    BOLD_MARKER,    // **
    ITALIC_MARKER,  // *
    LIST_MARKER,    // -
    CODE_MARKER,    // `
    BLOCKQUOTE_MARKER, // >
    TEXT,
    NEWLINE,
    EOF_TOKEN
};

struct Token {
    TokenType type;
    std::string value;
    int line;
    int column;
};

class Lexer {
private:
    std::string input;
    size_t pos;
    int current_line;
    int current_column;

    char peek();
    char advance();

public:
    Lexer(const std::string& source);
    std::vector<Token> tokenize();
};

#endif