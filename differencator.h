#ifndef DIFF_H
#define DIFF_H

#include <stdio.h>
#include "diff_types.h"


#define _NUM(num)          CreateNode(NUM, num, NULL, NULL)
#define _VAR()             CreateNode(VAR, 0,   NULL, NULL)

#define  _ADD(LEFT, RIGHT) CreateNode(BI_OP, ADD, LEFT, RIGHT)
#define  _SUB(LEFT, RIGHT) CreateNode(BI_OP, SUB, LEFT, RIGHT)
#define  _MUL(LEFT, RIGHT) CreateNode(BI_OP, MUL, LEFT, RIGHT)
#define  _DIV(LEFT, RIGHT) CreateNode(BI_OP, DIV, LEFT, RIGHT)
#define  _POW(LEFT, RIGHT) CreateNode(BI_OP, POW, LEFT, RIGHT)

#define  _SIN(RIGHT)       CreateNode(UN_OP,  SIN, NULL, RIGHT)
#define  _COS(RIGHT)       CreateNode(UN_OP,  COS, NULL, RIGHT)
#define   _TG(RIGHT)       CreateNode(UN_OP,   TG, NULL, RIGHT) 
#define  _CTG(RIGHT)       CreateNode(UN_OP,  CTG, NULL, RIGHT)
#define  _EXP(RIGHT)       CreateNode(UN_OP,  EXP, NULL, RIGHT)
#define   _LN(RIGHT)       CreateNode(UN_OP,   LN, NULL, RIGHT)
#define _SQRT(RIGHT)       CreateNode(UN_OP, SQRT, NULL, RIGHT)

#define dL Differentiate(node->left)
#define dR Differentiate(node->right)

#define cL CopySubtree(node->left)
#define cR CopySubtree(node->right) 

// #define IS_ZERO(x) (fabs(x) < 1e-10) //для упрощений
// #define IS_ONE(x) (fabs((x) - 1.0) < 1e-10)

Node_d* CreateNode(NodeType type, NodeData val, Node_d* left, Node_d* right);
Tree_d* CreateTree(Node_d* root);
Node_d* CopySubtree(Node_d* node);
int SubTreeHasVar(Node_d* node);
Node_d* Differentiate(Node_d* node);
Tree_d* DiffTree(Tree_d* tree);
void PrintExpression(Node_d* node);
void TreeDestroy(Tree_d* tree);
void NodeDestroy(Node_d* node);
Node_d* TreeSimplify(Node_d* root);
int SimpleTrivialCases(Node_d* node, int* tree_changed_flag);
int SimpleConstants(Node_d* node, int* tree_changed_flag);



#endif //DIFF_H