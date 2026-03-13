#include "parser.h"
#include <iostream>
#include <stdexcept>

Parser::Parser(const std::vector<Token>& tokenList) : tokens(tokenList), pos(0) {}

Token Parser::peek(int offset) {
    if (pos + offset >= tokens.size()) {
        return tokens.back(); // Return EOF token safely
    }
    return tokens[pos + offset];
}

Token Parser::advance() {
    Token current = peek();
    pos++;
    return current;
}

bool Parser::match(TokenType type) {
    if (peek().type == type) {
        advance();
        return true;
    }
    return false;
}

// Throws an error with exact line and column tracking if the syntax is wrong
void Parser::expect(TokenType type, const std::string& errorMessage) {
    if (peek().type != type) {
        Token t = peek();
        throw std::runtime_error("Syntax Error at line " + std::to_string(t.line) +
                                 ", col " + std::to_string(t.column) + ": " + errorMessage);
    }
    advance();
}

// ---------------------------------------------------------
// Recursive Descent Rules
// ---------------------------------------------------------

std::shared_ptr<ASTNode> Parser::parseDocument() {
    auto root = std::make_shared<ASTNode>(NodeType::Document, "Document", 1, 1);

    while (peek().type != TokenType::EOF_TOKEN) {
        if (peek().type == TokenType::NEWLINE) {
            advance(); // Skip empty lines
            continue;
        }
        root->children.push_back(parseBlock());
    }

    return root;
}

std::shared_ptr<ASTNode> Parser::parseBlock() {
    // If the token is a '#', we know we are parsing a heading
    if (peek().type == TokenType::HEADING_MARKER) {
        return parseHeading();
    }
    if (peek().type == TokenType::LIST_MARKER) {
        return parseList(); // <-- ADD THIS ROUTING
    }
    // Otherwise, we treat it as a standard paragraph
    return parseParagraph();
}

std::shared_ptr<ASTNode> Parser::parseHeading() {
    Token marker = advance(); // Consume the '#'
    
    auto headingNode = std::make_shared<ASTNode>(NodeType::Heading, marker.value, marker.line, marker.column);

    // Read the text that follows the '#'
    if (peek().type == TokenType::TEXT) {
        Token textToken = advance();
        auto textNode = std::make_shared<ASTNode>(NodeType::Text, textToken.value, textToken.line, textToken.column);
        headingNode->children.push_back(textNode);
    }

    // A heading must end at a newline or the end of the file
    if (peek().type != TokenType::EOF_TOKEN) {
        expect(TokenType::NEWLINE, "Expected newline after heading");
    }

    return headingNode;
}

std::shared_ptr<ASTNode> Parser::parseParagraph() {
    Token startToken = peek();
    auto paragraphNode = std::make_shared<ASTNode>(NodeType::Paragraph, "Paragraph", startToken.line, startToken.column);

    bool endOfParagraph = false;

    while (!endOfParagraph && peek().type != TokenType::EOF_TOKEN) {
        Token t = advance();
        
        if (t.type == TokenType::BOLD_MARKER) {
            auto boldNode = std::make_shared<ASTNode>(NodeType::Bold, "Bold", t.line, t.column);
            
            while (peek().type != TokenType::BOLD_MARKER && peek().type != TokenType::EOF_TOKEN && peek().type != TokenType::NEWLINE) {
                // Check for nested italic inside bold!
                if (peek().type == TokenType::ITALIC_MARKER) {
                    Token it = advance();
                    auto italicNode = std::make_shared<ASTNode>(NodeType::Italic, "Italic", it.line, it.column);
                    while (peek().type != TokenType::ITALIC_MARKER && peek().type != TokenType::EOF_TOKEN && peek().type != TokenType::NEWLINE) {
                        Token inner = advance();
                        italicNode->children.push_back(std::make_shared<ASTNode>(NodeType::Text, inner.value, inner.line, inner.column));
                    }
                    if (peek().type == TokenType::ITALIC_MARKER) advance();
                    boldNode->children.push_back(italicNode);
                } else {
                    Token inner = advance();
                    boldNode->children.push_back(std::make_shared<ASTNode>(NodeType::Text, inner.value, inner.line, inner.column));
                }
            }
            if (peek().type == TokenType::BOLD_MARKER) {advance();}
            else{
                warning.push_back("Warning on line "+ std::to_string(t.line) + ": Unclosed bold marker '**'. Consider adding '**' at the end of the line. Auto-closed by compiler.");
            } 

            paragraphNode->children.push_back(boldNode);
        } 
        else if (t.type == TokenType::ITALIC_MARKER) {
            auto italicNode = std::make_shared<ASTNode>(NodeType::Italic, "Italic", t.line, t.column);
            while (peek().type != TokenType::ITALIC_MARKER && peek().type != TokenType::EOF_TOKEN && peek().type != TokenType::NEWLINE) {
                Token inner = advance();
                italicNode->children.push_back(std::make_shared<ASTNode>(NodeType::Text, inner.value, inner.line, inner.column));
            }
            if (peek().type == TokenType::ITALIC_MARKER){ advance(); }
            else {
                
                warnings.push_back("Warning on line " + std::to_string(t.line) + ": Unclosed italic marker '*'.Consider adding '*'. Auto-closed by compiler.");
            }
            paragraphNode->children.push_back(italicNode);
        } 
        else if (t.type == TokenType::NEWLINE) {
            // If we hit a newline, check if the NEXT token is also a newline (or EOF)
            if (peek().type == TokenType::NEWLINE || peek().type == TokenType::EOF_TOKEN || peek().type == TokenType::HEADING_MARKER || peek().type == TokenType::LIST_MARKER) {
                endOfParagraph = true; // Double newline or new block element found, end paragraph
            } else {
                // Single newline, treat as a space to combine the sentences
                paragraphNode->children.push_back(std::make_shared<ASTNode>(NodeType::Text, " ", t.line, t.column));
            }
        }
        else {
            paragraphNode->children.push_back(std::make_shared<ASTNode>(NodeType::Text, t.value, t.line, t.column));
        }
    }

    return paragraphNode;
}

    std::shared_ptr<ASTNode> Parser::parseList() {
    Token startToken = peek();
    auto listNode = std::make_shared<ASTNode>(NodeType::List, "List", startToken.line, startToken.column);

    // Keep parsing list items as long as the next token is a LIST_MARKER
    while (peek().type == TokenType::LIST_MARKER) {
        Token marker = advance(); // Consume '-'
        auto listItemNode = std::make_shared<ASTNode>(NodeType::ListItem, "ListItem", marker.line, marker.column);

        // Gather text for the list item until a newline
        while (peek().type != TokenType::NEWLINE && peek().type != TokenType::EOF_TOKEN) {
            Token t = advance();
            listItemNode->children.push_back(std::make_shared<ASTNode>(NodeType::Text, t.value, t.line, t.column));
        }

        if (peek().type == TokenType::NEWLINE) {
            advance(); // Consume the newline at the end of the item
        }
        
        listNode->children.push_back(listItemNode);
    }

    return listNode;
}
