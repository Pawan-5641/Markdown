#ifndef CODEGEN_H
#define CODEGEN_H

#include "ast.h"
#include <string>
#include <memory>

class CodeGenerator {
private:
    std::shared_ptr<ASTNode> root;

    // Helper functions for recursive tree traversal
    std::string traverseHTML(std::shared_ptr<ASTNode> node);
    std::string traverseJSON(std::shared_ptr<ASTNode> node, int indentLevel);
    
    // Escapes special characters for valid JSON formatting
    std::string escapeJSON(const std::string& input);

    // Escapes special characters for HTML injection
    std::string escapeHTML(const std::string& input);

public:
    CodeGenerator(std::shared_ptr<ASTNode> astRoot);
    
    // Outputs the compiled HTML string
    std::string generateHTML();
    
    // Outputs the AST as a JSON string for the frontend visualization
    std::string generateJSON();
};

#endif