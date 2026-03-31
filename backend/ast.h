#ifndef AST_H
#define AST_H

#include <string>
#include <vector>
#include <memory>

enum class NodeType {
    Document, Heading, Paragraph, Text, Bold, Italic, List, ListItem, Link, Code, Blockquote
};

struct ASTNode {
    NodeType type;
    std::string value; 
    int line;
    int column;
    std::vector<std::shared_ptr<ASTNode>> children;

    ASTNode(NodeType t, std::string v, int l, int c) 
        : type(t), value(v), line(l), column(c) {}
};

#endif