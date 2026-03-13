#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "lexer.h"
#include "parser.h"
#include "codegen.h"

// Helper to escape strings for JSON output
std::string escapeJSONString(const std::string& input) {
    std::string output;
    for (char c : input) {
        if (c == '"') output += "\\\"";
        else if (c == '\\') output += "\\\\";
        else if (c == '\n') output += "\\n";
        else if (c == '\r') output += "\\r";
        else if (c == '\t') output += "\\t";
        else output += c;
    }
    return output;
}

int main(int argc, char* argv[]) {
    // 1. Check for input file
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file.md>\n";
        return 1;
    }

    // 2. Read the Markdown file
    std::ifstream file(argv[1]);
    if (!file.is_open()) {
        std::cout << "{\"error\": \"Could not open input file.\"}" << std::endl;
        return 1;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string markdownInput = buffer.str();

    try {
        // 3. Lexical Analysis
        Lexer lexer(markdownInput);
        std::vector<Token> tokens = lexer.tokenize();

        // 4. Syntax Analysis (Parsing)
        Parser parser(tokens);
        std::shared_ptr<ASTNode> astRoot = parser.parseDocument();

        // 5. Code Generation
        CodeGenerator codegen(astRoot);
        std::string htmlOutput = codegen.generateHTML();
        std::string astJson = codegen.generateJSON();

        // 6. Combine into a single JSON response for the Node.js API
        std::cout << "{\n";
        std::cout << "  \"error\": null,\n";
        // --- ADD THIS NEW WARNINGS BLOCK ---
    std::cout << "  \"warnings\": [";
    for (size_t i = 0; i < parser.warnings.size(); ++i) {
        std::cout << "\"" << parser.warnings[i] << "\"";
        if (i < parser.warnings.size() - 1) std::cout << ", ";
    }
    std::cout << "],\n";
    // --- END NEW WARNINGS BLOCK ---
        std::cout << "  \"html\": \"" << escapeJSONString(htmlOutput) << "\",\n";
        std::cout << "  \"ast\": " << astJson << "\n";
        std::cout << "}\n";

    } catch (const std::exception& e) {
        // Catch syntax errors and output them as JSON so the frontend can display them
        std::cout << "{\n";
        std::cout << "  \"error\": \"" << escapeJSONString(e.what()) << "\",\n";
        std::cout << "  \"html\": null,\n";
        std::cout << "  \"ast\": null\n";
        std::cout << "}\n";
    }

    return 0;
}