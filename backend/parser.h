#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <memory>
#include <string>
#include "lexer.h"
#include "ast.h"

class Parser {
private:
    std::vector<Token> tokens;
    size_t pos;

    // Helper methods to navigate the token stream
    Token peek(int offset = 0);
    Token advance();
    bool match(TokenType type);
    
    // Crucial for reporting syntax errors with line/column numbers
    void expect(TokenType type, const std::string& errorMessage);

    // Recursive descent functions mapped to your grammar
    std::shared_ptr<ASTNode> parseBlock();
    std::shared_ptr<ASTNode> parseHeading();
    std::shared_ptr<ASTNode> parseParagraph();
    std::shared_ptr<ASTNode> parseList();
    std::shared_ptr<ASTNode> parseBlockquote();

public:
    std::vector<std::string> warnings;
    Parser(const std::vector<Token>& tokenList);
    std::shared_ptr<ASTNode> parseDocument();
};

#endif