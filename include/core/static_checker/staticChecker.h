#ifndef STATIC_CHECKER_H
#define STATIC_CHECKER_H

#pragma once
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
#include "core/ast/ASTNode.h"

// initial stack checker headers, subject to change depending on other components

enum class ValueType {
    Number,
    String,
    Bool,
    Player,
    Tile,
    Card,
    Deck,
    Unknown
};

struct SemanticError {
    std::string message;
    ASTNode::SourceLocation location;
};

class SymbolTable {
    public:
        void pushScope();
        void popScope();
        bool declare(std::string_view name, ValueType type); // returns false if duplicate declaration
        ValueType* lookup(std::string_view name); // returns nullptr if not found

    private:
        std::vector<std::unordered_map<std::string, ValueType>> scopes; //stack of maps, back of the vector is the current scope
};

// semantic error handling
class StaticChecker {
    public:
        bool check(ASTNode* node);
        const std::vector<SemanticError>& getErrors() const {return errors;}
    
    private:
        ValueType checkNode(const ASTNode* node);

        ValueType checkLiteral(const LiteralExprASTNode* node);
        ValueType checkBinaryExpr(const BinaryExprASTNode* node);
        // TODO: add check function for other ASTNode types

        static ValueType getValueTypeFromLieteral(LiteralExprASTNode::Type type);
        void report(std::string message, const ASTNode& node); //records an error, with message, and node and adds that to errors

        SymbolTable symbols;
        std::vector<SemanticError> errors;
};

#endif // STATIC_CHECKER_H