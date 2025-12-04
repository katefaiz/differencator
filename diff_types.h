#ifndef TYPES_H
#define TYPES_H

#include <stdio.h>
#include <math.h> 

typedef double NodeData;

enum NodeType{
    NUM     = 0,    
    VAR     = 1,   
    UN_OP   = 2, 
    BI_OP   = 3  //todo мб просто op
};

enum OperationCode{
    ADD     = 1,
    SUB     = 2, 
    MUL     = 3, 
    DIV     = 4,
    POW     = 5,  
    SIN     = 6, 
    COS     = 7, 
    TG      = 8, 
    CTG     = 9, 
    EXP     = 10, 
    LN      = 11,
    SQRT    = 12  
};

struct Operation {
    OperationCode  op_code;
    const char*          name;
    NodeType       node_type;
};

struct Node_d {
    NodeType     type;
    NodeData     val; // TODO: union
    struct Node_d* left;
    struct Node_d* right;
};

static Operation OPERATIONS[] = { 
    { ADD,    "+", BI_OP},
    { SUB,    "-", BI_OP},
    { DIV,    "/", BI_OP},
    { MUL,    "*", BI_OP},
    { SIN,  "sin", UN_OP},
    { COS,  "cos", UN_OP},
    {  TG,  "tan", UN_OP},
    { CTG,  "cot", UN_OP},
    {  LN,   "ln", UN_OP},
    {SQRT, "sqrt", UN_OP},
    { EXP,  "exp", UN_OP},
    { POW,    "^", BI_OP},
};
static size_t OPERATIONS_CNT = sizeof(OPERATIONS) / sizeof(Operation);

struct Tree_d {
    Node_d* root;
};

#endif