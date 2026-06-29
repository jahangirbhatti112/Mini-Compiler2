#ifndef CODE_GENERATOR_H
#define CODE_GENERATOR_H

#include <iostream>
#include "AST.h"

class CodeGenerator {
public:
    void generateAssembly(ASTNode* node) {
        if (node == NULL) return;

        BlockNode* block = dynamic_cast<BlockNode*>(node);
        if (block != NULL) {
            for (size_t i = 0; i < block->statements.size(); ++i) {
                generateAssembly(block->statements[i]);
            }
            return;
        }

        AssignmentNode* assign = dynamic_cast<AssignmentNode*>(node);
        if (assign != NULL) {
            NumberNode* num = dynamic_cast<NumberNode*>(assign->valueNode);
            if (num != NULL) {
                std::cout << "  MOV eax, " << num->value << "   ; Load optimized constant into eax" << std::endl;
                std::cout << "  MOV [" << assign->varName << "], eax   ; Store eax" << std::endl;
            }

            BinaryOpNode* binOp = dynamic_cast<BinaryOpNode*>(assign->valueNode);
            if (binOp != NULL) {
                NumberNode* leftNum = dynamic_cast<NumberNode*>(binOp->left);
                NumberNode* rightNum = dynamic_cast<NumberNode*>(binOp->right);
                if (leftNum != NULL && rightNum != NULL) {
                    std::cout << "  MOV eax, " << leftNum->value << "   ; Load left number" << std::endl;
                    if (binOp->op == "+") std::cout << "  ADD eax, " << rightNum->value << "   ; Add" << std::endl;
                    else if (binOp->op == "-") std::cout << "  SUB eax, " << rightNum->value << "   ; Subtract" << std::endl;
                    else if (binOp->op == "*") std::cout << "  IMUL eax, " << rightNum->value << "   ; Multiply" << std::endl;
                    else if (binOp->op == "/") {
                        std::cout << "  MOV ecx, " << rightNum->value << "\n  CDQ\n  IDIV ecx" << std::endl;
                    }
                    std::cout << "  MOV [" << assign->varName << "], eax   ; Store final" << std::endl;
                }
            }
            return;
        }

        WhileNode* whileNode = dynamic_cast<WhileNode*>(node);
        if (whileNode != NULL) {
            std::cout << "LOOP_START:" << std::endl;
            std::cout << "  MOV eax, [" << whileNode->conditionVar << "]   ; Load condition variable" << std::endl;
            std::cout << "  CMP eax, 0   ; Check condition" << std::endl;
            std::cout << "  JE LOOP_END" << std::endl;
            
            if (whileNode->body != NULL) {
                generateAssembly(whileNode->body); // Recursive base check separation fix
            }
            
            std::cout << "  JMP LOOP_START" << std::endl;
            std::cout << "LOOP_END:" << std::endl;
        }
    }
};

#endif