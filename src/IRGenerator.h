#ifndef IR_GENERATOR_H
#define IR_GENERATOR_H

#include <iostream>
#include "AST.h"

class IRGenerator {
public:
    void generateIR(ASTNode* node) {
        if (node == NULL) return;

        BlockNode* block = dynamic_cast<BlockNode*>(node);
        if (block != NULL) {
            for (size_t i = 0; i < block->statements.size(); ++i) {
                generateIR(block->statements[i]);
            }
            return;
        }

        AssignmentNode* assign = dynamic_cast<AssignmentNode*>(node);
        if (assign != NULL) {
            NumberNode* num = dynamic_cast<NumberNode*>(assign->valueNode);
            if (num != NULL) {
                std::cout << "TAC: " << assign->varName << " = " << num->value << "  (Optimized/Direct)" << std::endl;
                return;
            }

            BinaryOpNode* binOp = dynamic_cast<BinaryOpNode*>(assign->valueNode);
            if (binOp != NULL) {
                NumberNode* leftNum = dynamic_cast<NumberNode*>(binOp->left);
                NumberNode* rightNum = dynamic_cast<NumberNode*>(binOp->right);
                if (leftNum != NULL && rightNum != NULL) {
                    std::cout << "TAC: t0 = " << leftNum->value << " " << binOp->op << " " << rightNum->value << std::endl;
                    std::cout << "TAC: " << assign->varName << " = t0" << std::endl;
                }
            }
            return;
        }

        WhileNode* whileNode = dynamic_cast<WhileNode*>(node);
        if (whileNode != NULL) {
            std::cout << "TAC: Label LOOP_START" << std::endl;
            std::cout << "TAC: If !" << whileNode->conditionVar << " Goto LOOP_END" << std::endl;
            if (whileNode->body != NULL) {
                generateIR(whileNode->body); // Breaks correctly without circular references
            }
            std::cout << "TAC: Goto LOOP_START" << std::endl;
            std::cout << "TAC: Label LOOP_END" << std::endl;
        }
    }
};

#endif