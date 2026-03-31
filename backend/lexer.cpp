#include "lexer.h"
#include <cctype>

// Constructor initializes the input string and sets the starting position, line, and column to 1.
Lexer::Lexer(const std::string& source) 
    : input(source), pos(0), current_line(1), current_column(1) {}

// peek() looks at the current character without moving the position forward.
char Lexer::peek() {
    if (pos >= input.length()) return '\0'; // Return null terminator if at the end of the string
    return input[pos];
}

// advance() grabs the current character, moves the position forward, and updates line/col tracking.
char Lexer::advance() {
    char c = peek();
    pos++;
    
    // If we hit a newline, increment the line counter and reset the column counter.
    if (c == '\n') {
        current_line++;
        current_column = 1;
    } else {
        current_column++;
    }
    return c;
}

// tokenize() is the main loop that builds the vector of Tokens.
std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    
    while (pos < input.length()) {
        char c = peek();
        
        // Save the starting column of the token for accurate error reporting later
        int start_col = current_column;
        
        if (c == '#') {
            std::string hashes = "";
            while (peek() == '#') {
                hashes += advance();
            }
            tokens.push_back({TokenType::HEADING_MARKER, hashes, current_line, start_col});
        } 
        else if (c == '*') {
            advance();
            // Look ahead to see if it's a list marker, bold, or italic
            if (start_col == 1 && peek() == ' ') {
                tokens.push_back({TokenType::LIST_MARKER, "*", current_line, start_col});
            } else if (peek() == '*') {
                advance();
                tokens.push_back({TokenType::BOLD_MARKER, "**", current_line, start_col});
            } else {
                tokens.push_back({TokenType::ITALIC_MARKER, "*", current_line, start_col});
            }
        } 
        else if (c == '\n') {
            advance();
            tokens.push_back({TokenType::NEWLINE, "\\n", current_line, start_col});
        } 
        else if (c == '-' && start_col == 1) {
             advance();
             tokens.push_back({TokenType::LIST_MARKER, "-", current_line, start_col});
        } 
        else if (c == '`') {
            advance();
            tokens.push_back({TokenType::CODE_MARKER, "`", current_line, start_col});
        }
        else if (c == '>' && start_col == 1) {
            advance();
            tokens.push_back({TokenType::BLOCKQUOTE_MARKER, ">", current_line, start_col});
        }
        else {
            // If it's not a special Markdown character, treat it as standard text.
            std::string textValue = "";
            
            // Keep gathering characters until we hit a special Markdown symbol or the end of the file.
            while (pos < input.length() && peek() != '#' && peek() != '*' && peek() != '\n' && peek() != '`') {
                textValue += advance();
            }
            
            if (!textValue.empty()) {
                tokens.push_back({TokenType::TEXT, textValue, current_line, start_col});
            }
        }
    }
    
    // Always append an End-Of-File token so the parser knows when to stop.
    tokens.push_back({TokenType::EOF_TOKEN, "EOF", current_line, current_column});
    
    return tokens;
}