#ifndef PARSER_H
#define PARSER_H

#include <iostream>
#include <vector>
#include <sstream>
#include "Lexer.h"
#include "AST.h"
#include "SymbolTable.h"

class Parser {
private:
    Lexer& lexer;
    Token currentToken;
    SymbolTable& symTable;
    bool hasError;

    void advance() { currentToken = lexer.nextToken(); }

    void match(TokenType expectedType) {
        if (currentToken.type == expectedType) {
            advance();
        } else {
            if (!hasError) {
                std::cout << "[Syntax Error] Unexpected token: '" << currentToken.value << "'" << std::endl;
                hasError = true;
            }
        }
    }

    ASTNode* optimizeBinaryOp(ASTNode* left, std::string op, ASTNode* right) {
        NumberNode* leftNum = dynamic_cast<NumberNode*>(left);
        NumberNode* rightNum = dynamic_cast<NumberNode*>(right);

        if (leftNum != NULL && rightNum != NULL) {
            std::stringstream ssLeft(leftNum->value), ssRight(rightNum->value);
            int lVal = 0, rVal = 0, resVal = 0;
            ssLeft >> lVal;
            ssRight >> rVal;

            if (op == "+") resVal = lVal + rVal;
            else if (op == "-") resVal = lVal - rVal;
            else if (op == "*") resVal = lVal * rVal;
            else if (op == "/") { if (rVal != 0) resVal = lVal / rVal; }

            std::stringstream ssRes;
            ssRes << resVal;
            
            delete left;
            delete right;
            return new NumberNode(ssRes.str());
        }
        return new BinaryOpNode(left, op, right);
    }

public:
    Parser(Lexer& lex, SymbolTable& table) : lexer(lex), symTable(table), hasError(false) {
        advance();
    }

    ASTNode* parse() {
        return parseBlockOrStatement();
    }

private:
    ASTNode* parseBlockOrStatement() {
        if (currentToken.value == "{") {
            advance(); 
            BlockNode* block = new BlockNode();
            
            while (currentToken.value != "}" && currentToken.type != TOKEN_EOF) {
                ASTNode* stmt = parseBlockOrStatement();
                if (stmt != NULL) {
                    block->statements.push_back(stmt);
                }
                if (hasError) return NULL;
            }
            
            if (currentToken.value == "}") {
                advance(); 
            } else {
                std::cout << "[Syntax Error] Expected '}'" << std::endl;
                hasError = true;
                return NULL;
            }
            return block;
        } 
        else if (currentToken.type == TOKEN_KEYWORD && currentToken.value == "while") {
            return parseWhileStatement();
        } 
        else {
            return parseAssignmentStatement();
        }
    }

    ASTNode* parseAssignmentStatement() {
        std::string varType = currentToken.value;
        match(TOKEN_KEYWORD);
        if (hasError) return NULL;

        std::string varName = currentToken.value;
        match(TOKEN_IDENTIFIER);
        if (hasError) return NULL;

        symTable.declareVariable(varName, varType); // Dynamic scope override for Web UI simulation

        match(TOKEN_OPERATOR);
        if (hasError) return NULL;

        std::string firstNum = currentToken.value;
        match(TOKEN_NUMBER);
        if (hasError) return NULL;

        ASTNode* exprNode = new NumberNode(firstNum);

        if (currentToken.type == TOKEN_OPERATOR && 
           (currentToken.value == "+" || currentToken.value == "-" || 
            currentToken.value == "*" || currentToken.value == "/")) {
            
            std::string op = currentToken.value;
            match(TOKEN_OPERATOR);

            std::string secondNum = currentToken.value;
            match(TOKEN_NUMBER);
            if (hasError) return NULL;

            exprNode = optimizeBinaryOp(exprNode, op, new NumberNode(secondNum));
        }

        match(TOKEN_SEMI);
        if (hasError) return NULL;

        return new AssignmentNode(varName, exprNode);
    }

    ASTNode* parseWhileStatement() {
        match(TOKEN_KEYWORD); 

        if (currentToken.value != "(") {
            std::cout << "[Syntax Error] Expected '('" << std::endl;
            return NULL;
        }
        advance(); 

        std::string condVar = currentToken.value; 
        match(TOKEN_IDENTIFIER);
        if (hasError) return NULL;

        if (currentToken.value != ")") {
            std::cout << "[Syntax Error] Expected ')'" << std::endl;
            return NULL;
        }
        advance(); 

        ASTNode* loopBody = parseBlockOrStatement(); 
        if (loopBody == NULL) return NULL;

        return new WhileNode(condVar, loopBody);
    }
};

#endif