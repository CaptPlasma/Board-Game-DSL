#ifndef STATIC_CHECKER_H
#define STATIC_CHECKER_H

#pragma once
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
#include "ASTNode.h"

// initial stack checker headers, subject to change depending on other components

enum class ValueType {
    Number,
    String,
    Bool,
    Player,
    Tile,
    Card,
    Deck,
    Function,
    Void,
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

        ValueType checkLiteral(const LiteralExprASTNode& node);
        ValueType checkBinaryExpr(const BinaryExprASTNode& node);
        ValueType checkUnaryExpr(const UnaryExprASTNode& node);
        ValueType checkVarExpr(const VariableExprASTNode& node);
        ValueType checkCallExpr(const CallExprASTNode& node);
        ValueType checkFunctionExpr(const FunctionExprASTNode& node);


        ValueType checkProgram(const ProgramASTNode& node);
        ValueType checkCodeBlockExpr(const CodeBlockASTNode& node);
        ValueType checkCallExpr(const CallExprASTNode& node);
        ValueType checkLoopExpr(const LoopASTNode& node);
        ValueType checkCondExpr(const ConditionalASTNode& node);
        ValueType checkOptionExpr(const OptionASTNode& node);
        ValueType checkReturnExpr(const ReturnASTNode& node);
        ValueType checkBreakExpr(const BreakASTNode& node);

        static ValueType getValueTypeFromLieteral(LiteralExprASTNode::Type type);
        void report(std::string message, const ASTNode& node); //records an error, with message, and node and adds that to errors

        SymbolTable symbols;
        std::vector<SemanticError> errors;

        // variables to track AST depth
        int loopDepth = 0;
        int functionDepth = 0;
};

#endif // STATIC_CHECKER_H