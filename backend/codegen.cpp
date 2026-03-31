#include "codegen.h"
#include <sstream>


CodeGenerator::CodeGenerator(std::shared_ptr<ASTNode> astRoot) : root(astRoot) {}

// ---------------------------------------------------------
// HTML Generation
// ---------------------------------------------------------

std::string CodeGenerator::generateHTML() {
    if (!root) return "";
    
    std::string finalHTML = "<!DOCTYPE html>\n<html>\n<head>\n";
    finalHTML += "<title>Compiled Markdown</title>\n";
    finalHTML += "</head>\n<body>\n";
    
    // Add the translated tags
    finalHTML += traverseHTML(root);
    
    finalHTML += "</body>\n</html>\n";
    
    return finalHTML;
}

std::string CodeGenerator::traverseHTML(std::shared_ptr<ASTNode> node) {
    std::string result = "";

    if (node->type == NodeType::Document) {
        for (auto& child : node->children) {
            result += traverseHTML(child) + "\n";
        }
    } 
    else if (node->type == NodeType::Heading) {
        // Determine heading level by counting the '#' characters
        int level = node->value.length();
        if (level > 6) level = 6; // Cap at <h6> per HTML standards
        
        result += "<h" + std::to_string(level) + ">";
        for (auto& child : node->children) {
            result += traverseHTML(child);
        }
        result += "</h" + std::to_string(level) + ">";
    } 
    else if (node->type == NodeType::Paragraph) {
        result += "<p>";
        for (auto& child : node->children) {
            result += traverseHTML(child);
        }
        result += "</p>";
    }
    else if (node->type == NodeType::List) {
        result += "<ul>\n";
        for (auto& child : node->children) {
            result += traverseHTML(child);
        }
        result += "</ul>\n";
    }
    else if (node->type == NodeType::ListItem) {
        result += "<li>";
        for (auto& child : node->children) {
            result += traverseHTML(child);
        }
        result += "</li>\n";
    }
    
    else if (node->type == NodeType::Paragraph) {
        result += "<p>";
        for (auto& child : node->children) {
            result += traverseHTML(child);
        }
        result += "</p>\n";
    } 
    // ADD THESE NEW BLOCKS:
    else if (node->type == NodeType::Blockquote) {
        result += "<blockquote>\n";
        for (auto& child : node->children) {
            result += traverseHTML(child);
        }
        result += "</blockquote>\n";
    }
    else if (node->type == NodeType::Code) {
        result += "<code>";
        for (auto& child : node->children) {
            result += traverseHTML(child);
        }
        result += "</code>";
    }
    else if (node->type == NodeType::Bold) {
        result += "<strong>";
        for (auto& child : node->children) {
            result += traverseHTML(child);
        }
        result += "</strong>";
    }
    else if (node->type == NodeType::Italic) {
        result += "<em>";
        for (auto& child : node->children) {
            result += traverseHTML(child);
        }
        result += "</em>";
    }
    // END NEW BLOCKS
    else if (node->type == NodeType::Text) {
        result += escapeHTML(node->value);
    }
    // Future parsing rules (Bold, Italic, List) will be added here

    return result;
}

// ---------------------------------------------------------
// HTML Escaping Utility
// ---------------------------------------------------------

std::string CodeGenerator::escapeHTML(const std::string& input) {
    std::string output;
    for (char c : input) {
        if (c == '<') output += "&lt;";
        else if (c == '>') output += "&gt;";
        else if (c == '&') output += "&amp;";
        else if (c == '"') output += "&quot;";
        else if (c == '\'') output += "&#39;";
        else output += c;
    }
    return output;
}

// ---------------------------------------------------------
// JSON Generation for AST Visualization
// ---------------------------------------------------------

std::string CodeGenerator::escapeJSON(const std::string& input) {
    std::string output;
    for (char c : input) {
        if (c == '"') output += "\\\"";
        else if (c == '\\') output += "\\\\";
        else if (c == '\n') output += "\\n";
        else output += c;
    }
    return output;
}

std::string CodeGenerator::generateJSON() {
    if (!root) return "{}";
    return traverseJSON(root, 0);
}

std::string CodeGenerator::traverseJSON(std::shared_ptr<ASTNode> node, int indentLevel) {
    std::string indent(indentLevel * 2, ' ');
    std::string innerIndent((indentLevel + 1) * 2, ' ');
    
    std::stringstream ss;
    ss << "{\n";
    
    // Map the NodeType enum to a readable string for the frontend
    std::string typeStr;
    switch(node->type) {
        case NodeType::Document: typeStr = "Document"; break;
        case NodeType::Heading: typeStr = "Heading"; break;
        case NodeType::Paragraph: typeStr = "Paragraph"; break;
        case NodeType::Text: typeStr = "Text"; break;
        case NodeType::Bold: typeStr = "Bold"; break;      
        case NodeType::Italic: typeStr = "Italic"; break;
        case NodeType::List: typeStr = "List"; break;
        case NodeType::ListItem: typeStr = "ListItem"; break;
        case NodeType::Code: typeStr = "Code"; break;
        case NodeType::Blockquote: typeStr = "Blockquote"; break;
        default: typeStr = "Unknown";
    }

    // Write node properties
    ss << innerIndent << "\"type\": \"" << typeStr << "\",\n";
    ss << innerIndent << "\"value\": \"" << escapeJSON(node->value) << "\",\n";
    ss << innerIndent << "\"line\": " << node->line << ",\n";
    ss << innerIndent << "\"column\": " << node->column << ",\n";
    ss << innerIndent << "\"children\": [";

    // Recursively process children
    if (!node->children.empty()) {
        ss << "\n";
        for (size_t i = 0; i < node->children.size(); ++i) {
            ss << innerIndent << "  " << traverseJSON(node->children[i], indentLevel + 2);
            if (i < node->children.size() - 1) ss << ","; // Add comma between elements
            ss << "\n";
        }
        ss << innerIndent;
    }
    
    ss << "]\n" << indent << "}";
    return ss.str();
}