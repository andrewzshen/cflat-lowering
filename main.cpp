#include <iostream>
#include <fstream>
#include <memory>

#include "json.hpp"
#include "ast.hpp"
#include "lowerer.hpp"

std::unique_ptr<AST::Program> buildProgram(const nlohmann::json& json);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <file.astj>\n";
        return 1;
    }
    
    std::ifstream inputFile(argv[1]);

    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open file " << argv[1] << "\n";
        return 1;
    }
    
    nlohmann::json json;

    try {
        json = nlohmann::json::parse(inputFile);
    } catch (nlohmann::json::parse_error& e) {
        std::cerr << "Error: Failed to parse JSON.\n" << e.what() << std::endl;
        return 1;
    }

    std::unique_ptr<AST::Program> astProg;

    try {
        astProg = buildProgram(json);
    } catch (const std::exception& e) {
        std::cerr << "Error: Failed to build AST from JSON.\n" << e.what() << std::endl;
        return 1;
    }
    
    std::unique_ptr<LIR::Program> lirProg;

    try {
        Lowerer lowerer;
        lirProg = lowerer.lower(astProg.get());
    } catch (const std::exception& e) {
        std::cerr << "Error: Failed during lowering.\n" << e.what() << std::endl;
        return 1;
    }
    
    std::cout << *lirProg;
    
    return 0;
}