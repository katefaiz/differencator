#include <stdio.h>
#include <math.h>
#include <stdlib.h> 
#include <assert.h>

#include "diff_types.h"
#include "differencator.h"

//#include "../tree_task/bin_tree.cpp"

Node_d* CreateNode(NodeType type, NodeData val, Node_d* left, Node_d* right) {
    Node_d* node = (Node_d*)calloc(1, sizeof(Node_d));
    if (node == NULL) {
        printf("Calloc error\n");
        return NULL;
    }
    
    node->type  = type;
    node->val   = val;
    node->left  = left;
    node->right = right;
    
    return node;
}

Tree_d* CreateTree(Node_d* root) {
    assert(root);
    Tree_d* tree = (Tree_d*)calloc(1, sizeof(Tree_d));
    if (tree == NULL) {
        printf("Calloc error\n");
        return NULL;
    }

    tree->root = root;

    return tree;
}

Node_d* CopySubtree(Node_d* node) {
    if (node == NULL) return NULL;
    
    Node_d* new_node  = CreateNode(node->type, node->val, NULL, NULL);
    
    new_node->left  = CopySubtree(node->left);
    new_node->right = CopySubtree(node->right);
    
    return new_node;
}
void NodeDestroy(Node_d* node) {
    if (node == NULL) 
        return;

    NodeDestroy(node->left);
    NodeDestroy(node->right);
    free(node);

    return;
}

void TreeDestroy(Tree_d* tree) {
    
    NodeDestroy(tree->root);
    free(tree);
    
    return;
}

int SubTreeHasVar(Node_d* node) {
    if (node == NULL) 
        return 0;
    
    if (node->type == VAR) 
        return 1;
    
    return SubTreeHasVar(node->left) || SubTreeHasVar(node->right);
}

Node_d* Differentiate(Node_d* node) {
    if (node == NULL) 
        return NULL;
    
    if (node->type == NUM) 
        return _NUM(0); //производная const
    
    if (node->type == VAR) 
        return _NUM(1); //производная x

    Node_d* diff_node = NULL;

    if (node->type == UN_OP) {
        switch ((int)node->val) {
            case SIN:
                diff_node = _MUL(dR, 
                                _COS(cR));
                break;
                
            case COS:
                diff_node = _MUL(dR, 
                                _SUB(_NUM(0), 
                                     _SIN(cR)));
                break;
                
            case TG:
                diff_node = _MUL(dR, 
                                _DIV(_NUM(1), 
                                      _POW(_COS(cR), 
                                           _NUM(2)))); 
                break;
                
            case CTG:
                diff_node = _MUL(dR, 
                                _SUB(_NUM(0), 
                                     _DIV(_NUM(1),
                                          _POW(_SIN(cR), 
                                               _NUM(2)))));
                break;
                
            case EXP:
                diff_node = _MUL(dR, 
                                _EXP(cR));
                break;
                
            case LN:
                diff_node = _MUL(dR, 
                                _DIV(_NUM(1), 
                                      cR));
                break;
                
            case SQRT:
                diff_node = _MUL(dR, 
                                _DIV(_NUM(1), 
                                     _MUL(_NUM(2),
                                          _SQRT(cR))));
                break;
                
            default:
                printf("Unknown operation %d\n", (int)node->val);
                return NULL;
        }
    }
    else if (node->type == BI_OP) { // TODO: 
        switch ((int)node->val) {
            case ADD:
                diff_node = _ADD(dL, dR);
                break;
                
            case SUB:
                diff_node = _SUB(dL, dR);
                break;
                
            case MUL:
                diff_node = _ADD(_MUL(dL, cR), _MUL(cL, dR));
                break;
                
            case DIV:
                diff_node = _DIV(_SUB(_MUL(dL, cR), _MUL(cL, dR)), _POW(cR, _NUM(2)));
                break;
                
            case POW: {
                int left_has_var = SubTreeHasVar(node->left);
                int right_has_var = SubTreeHasVar(node->right);
                
                if (left_has_var == 0 && right_has_var == 0) { // a^a
                    diff_node = _NUM(0);
                } 
                else if (left_has_var == 0 && right_has_var == 1) { // a^x
                    diff_node = _MUL(dR, _MUL(_POW(cL, cR), _LN(cL)));
                } 
                else if (left_has_var && !right_has_var) { // x^a
                    diff_node = _MUL(dL, _MUL(cR, _POW(cL, _SUB(cR, _NUM(1)))));
                } 
                else { // x^x
                    diff_node = _MUL(_ADD(_MUL(dR, _LN(cL)), _DIV(_MUL(dL, cR), cL)), _POW(cL, cR));
                }
                break;
            }
                
            default:
                printf("Unknown operation %d\n", (int)node->val);
                return NULL;
        }
    }
    
    return diff_node;
    
}



Tree_d* DiffTree(Tree_d* tree) {

    Node_d* diff_root = Differentiate(tree->root);

    Tree_d* diff_tree = CreateTree(diff_root);

    return diff_tree;
}

void PrintExpression(Node_d* node) {
    if (node == NULL) {
        printf("NULL");
        return;
    }
    
    switch (node->type) {
        case NUM:
            printf("%g", node->val);
            break;
            
        case VAR:
            printf("x");
            break;
            
        case UN_OP: {
            const char* op_name;
            for (size_t i = 0; i < OPERATIONS_CNT; i++) {
                if (OPERATIONS[i].op_code == (int)node->val) {
                    op_name = OPERATIONS[i].name;
                    break;
                }
            }
            
            printf("%s(", op_name);
            PrintExpression(node->right);
            printf(")");
            break;
        }
            
        case BI_OP: {
            const char* op_name;
            for (size_t i = 0; i < OPERATIONS_CNT; i++) {
                if (OPERATIONS[i].op_code == (int)node->val) {
                    op_name = OPERATIONS[i].name;
                    break;
                }
            }
            
            printf("(");
            PrintExpression(node->left);
            printf(" %s ", op_name);
            PrintExpression(node->right);
            printf(")");
            break;
        }
        default :
            printf("Error\n");
    }
    return;
}

int SimpleTrivialCases(Node_d* node, int* changed_flag) {
    if (changed_flag == NULL) 
        return 0;
    
    if (!node) 
        return 0;
    if (node->type == NUM) 
        return 0;
    if (node->type == VAR) 
        return 0;

    if (node->left) SimpleTrivialCases(node->left, changed_flag);
    if (node->right) SimpleTrivialCases(node->right, changed_flag);

    if (node->type != BI_OP) 
        return 1;

    switch ((int)node->val) {
        case ADD:
            // X + 0 = X
            if (node->right->type == NUM && fabs(node->right->val) < 1e-10) {
                Node_d* old_left = node->left;
                Node_d* old_right = node->right;
                
                node->type = old_left->type;
                node->val = old_left->val;
                node->left = old_left->left;
                node->right = old_left->right;
                
                free(old_left);
                free(old_right);
                (*changed_flag)++;
            }
            // 0 + X = X
            else if (node->left && node->left->type == NUM && fabs(node->left->val) < 1e-10) {
                Node_d* old_left = node->left;
                Node_d* old_right = node->right;
                
                node->type = old_right->type;
                node->val = old_right->val;
                node->left = old_right->left;
                node->right = old_right->right;
                
                free(old_left);
                free(old_right);
                (*changed_flag)++;
            }
            break;

        case SUB:
            // X - 0 = X
            if (node->right && node->right->type == NUM && fabs(node->right->val) < 1e-10) {
                Node_d* old_left = node->left;
                Node_d* old_right = node->right;
                
                node->type = old_left->type;
                node->val = old_left->val;
                node->left = old_left->left;
                node->right = old_left->right;
                
                free(old_left);
                free(old_right);
                (*changed_flag)++;
            }
            break;

        case MUL:
            // X * 1 = X
            if (node->right && node->right->type == NUM && fabs(node->right->val - 1.0) < 1e-10) {
                Node_d* old_left = node->left;
                Node_d* old_right = node->right;
                
                node->type = old_left->type;
                node->val = old_left->val;
                node->left = old_left->left;
                node->right = old_left->right;
                
                free(old_left);
                free(old_right);
                (*changed_flag)++;
            }
            // 1 * X = X
            else if (node->left && node->left->type == NUM && fabs(node->left->val - 1.0) < 1e-10) {
                Node_d* old_left = node->left;
                Node_d* old_right = node->right;
                
                node->type = old_right->type;
                node->val = old_right->val;
                node->left = old_right->left;
                node->right = old_right->right;
                
                free(old_left);
                free(old_right);
                (*changed_flag)++;
            }
            // X * 0 = 0
            else if (node->right && node->right->type == NUM && fabs(node->right->val) < 1e-10) {
                NodeDestroy(node->left);
                NodeDestroy(node->right);
                node->type = NUM;
                node->val = 0;
                node->left = NULL;
                node->right = NULL;
                (*changed_flag)++;
            }
            // 0 * X = 0
            else if (node->left && node->left->type == NUM && fabs(node->left->val) < 1e-10) {
                NodeDestroy(node->left);
                NodeDestroy(node->right);
                node->type = NUM;
                node->val = 0;
                node->left = NULL;
                node->right = NULL;
                (*changed_flag)++;
            }
            break;

        case DIV:
            // X / 1 = X
            if (node->right && node->right->type == NUM && fabs(node->right->val - 1.0) < 1e-10) {
                Node_d* old_left = node->left;
                Node_d* old_right = node->right;
                
                node->type = old_left->type;
                node->val = old_left->val;
                node->left = old_left->left;
                node->right = old_left->right;
                
                free(old_left);
                free(old_right);
                (*changed_flag)++;
            }
            // 0 / X = 0 
            else if (node->left && node->left->type == NUM && fabs(node->left->val) < 1e-10) {
                NodeDestroy(node->left);
                NodeDestroy(node->right);
                node->type = NUM;
                node->val = 0.0;
                node->left = NULL;
                node->right = NULL;
                (*changed_flag)++;
            }

            break;

        case POW:
            // X ^ 1 = X
            if (node->right && node->right->type == NUM && fabs(node->right->val - 1.0) < 1e-10) {
                Node_d* old_left = node->left;
                Node_d* old_right = node->right;
                
                node->type = old_left->type;
                node->val = old_left->val;
                node->left = old_left->left;
                node->right = old_left->right;
                
                free(old_left);
                free(old_right);
                (*changed_flag)++;
            }
            // X ^ 0 = 1
            else if (node->right && node->right->type == NUM && fabs(node->right->val) < 1e-10) {
                NodeDestroy(node->left);
                NodeDestroy(node->right);
                node->type = NUM;
                node->val = 1.0;
                node->left = NULL;
                node->right = NULL;
                (*changed_flag)++;
            }
            break;

        default:
            break;
    }

    return 1;
}

int SimpleConstants(Node_d* node, int* changed_flag) {
    if (changed_flag == NULL) return 0;
    
    if (node == NULL) 
        return 0;
    if (node->type == NUM) 
        return 0;
    if (node->type == VAR) 
        return 0;

    SimpleConstants(node->left, changed_flag);
    SimpleConstants(node->right, changed_flag);

    if (node->type == BI_OP && node->left && node->right && node->left->type == NUM && node->right->type == NUM) {
        
        double result = 0;
        int success = 0;
        
        switch ((int)node->val) {
            case ADD:
                result = node->left->val + node->right->val;
                success = 1;
                break;
            case SUB:
                result = node->left->val - node->right->val;
                success = 1;
                break;
            case MUL:
                result = node->left->val * node->right->val;
                success = 1;
                break;
            case DIV:
                if (fabs(node->right->val - 0) > 1e-10) { 
                    result = node->left->val / node->right->val;
                    success = 1;
                }
                break;
            case POW:
                result = pow(node->left->val, node->right->val);
                success = 1;
                break;
            default:
                break;
        }
        
        if (success != 0) {
            NodeDestroy(node->left);
            NodeDestroy(node->right);
            node->type = NUM;
            node->val = result;
            node->left = NULL;
            node->right = NULL;
            
            (*changed_flag)++;
            return 1;
        }
    }

    return 1;
}

Node_d* TreeSimplify(Node_d* root) {
    if (root == NULL) 
        return NULL;
    
    for (int i = 0; i < 10; i++) {
        int changed = 0;
        SimpleTrivialCases(root, &changed);
        SimpleConstants(root, &changed);
        if (changed == 0) {
            break;
        }
    }
    
    return root;
}



























































// Node* DiffAdd(Node* node) {
//     Node* left_deriv = Differentiate(node->left);
//     Node* right_deriv = Differentiate(node->right);
//     return CreateNode(BI_OP, (NodeData)ADD, left_deriv, right_deriv);
// }

// Node* DiffSub(Node* node) {
//     // (u - v)' = u' - v'
//     Node* left_deriv = Differentiate(node->left);
//     Node* right_deriv = Differentiate(node->right);
//     return CreateNode(BI_OP, (NodeData)SUB, left_deriv, right_deriv);
// }

// Node* DiffMul(Node* node) {
//     // (u * v)' = u'*v + u*v'
//     Node* u = node->left;
//     Node* v = node->right;
//     Node* u_prime = Differentiate(u);
//     Node* v_prime = Differentiate(v);
    
//     Node* left_term = CreateNode(BI_OP, (NodeData)MUL, u_prime, CopySubtree(v));
//     Node* right_term = CreateNode(BI_OP, (NodeData)MUL, CopySubtree(u), v_prime);
    
//     return CreateNode(BI_OP, (NodeData)ADD, left_term, right_term);
// }

// Node* DiffDiv(Node* node) {
//     // (u/v)' = (u'*v - u*v') / (v^2)
//     Node* u = node->left;
//     Node* v = node->right;
//     Node* u_prime = Differentiate(u);
//     Node* v_prime = Differentiate(v);
    
//     Node* numerator_left = CreateNode(BI_OP, (NodeData)MUL, u_prime, CopySubtree(v));
//     Node* numerator_right = CreateNode(BI_OP, (NodeData)MUL, CopySubtree(u), v_prime);
//     Node* numerator = CreateNode(BI_OP, (NodeData)SUB, numerator_left, numerator_right);
    
//     Node* denominator = CreateNode(BI_OP, (NodeData)POW, CopySubtree(v), CreateNode(NUM, 2.0, NULL, NULL));
    
//     return CreateNode(BI_OP, (NodeData)DIV, numerator, denominator);
// }

// Node* DiffPow(Node* node) {
//     // Пока базовая реализация для u^const
//     if (node->right->type == NUM) {
//         // (u^n)' = n*u^(n-1)*u'
//         Node* u = node->left;
//         double n = node->right->val;
//         Node* u_prime = Differentiate(u);
        
//         Node* power = CreateNode(NUM, n - 1.0, NULL, NULL);
//         Node* u_pow = CreateNode(BI_OP, (NodeData)POW, CopySubtree(u), power);
//         Node* coeff = CreateNode(NUM, n, NULL, NULL);
//         Node* n_times_u_pow = CreateNode(BI_OP, (NodeData)MUL, coeff, u_pow);
        
//         return CreateNode(BI_OP, (NodeData)MUL, n_times_u_pow, u_prime);
//     }
    
//     // TODO: добавить обработку других случаев
//     printf("Power differentiation for non-constant exponent not implemented yet\n");
//     return NULL;
// }

// Node* DiffSin(Node* node) {
//     // (sin(u))' = cos(u)*u'
//     Node* u = node->left;
//     Node* u_prime = Differentiate(u);
//     Node* cos_u = CreateNode(UN_OP, (NodeData)COS, CopySubtree(u), NULL);
//     return CreateNode(BI_OP, (NodeData)MUL, cos_u, u_prime);
// }

// Node* DiffCos(Node* node) {
//     // (cos(u))' = -sin(u)*u'
//     Node* u = node->left;
//     Node* u_prime = Differentiate(u);
//     Node* sin_u = CreateNode(UN_OP, (NodeData)SIN, CopySubtree(u), NULL);
//     Node* neg_sin_u = CreateNode(BI_OP, (NodeData)MUL, CreateNode(NUM, -1.0, NULL, NULL), sin_u);
//     return CreateNode(BI_OP, (NodeData)MUL, neg_sin_u, u_prime);
// }

// Node* DiffTan(Node* node) {
//     // (tan(u))' = u' / cos(u)^2
//     Node* u = node->left;
//     Node* u_prime = Differentiate(u);
//     Node* cos_u = CreateNode(UN_OP, (NodeData)COS, CopySubtree(u), NULL);
//     Node* cos_squared = CreateNode(BI_OP, (NodeData)POW, cos_u, CreateNode(NUM, 2.0, NULL, NULL));
//     return CreateNode(BI_OP, (NodeData)DIV, u_prime, cos_squared);
// }

// Node* DiffCot(Node* node) {
//     // (cot(u))' = -u' / sin(u)^2
//     Node* u = node->left;
//     Node* u_prime = Differentiate(u);
//     Node* sin_u = CreateNode(UN_OP, (NodeData)SIN, CopySubtree(u), NULL);
//     Node* sin_squared = CreateNode(BI_OP, (NodeData)POW, sin_u, CreateNode(NUM, 2.0, NULL, NULL));
//     Node* neg_u_prime = CreateNode(BI_OP, (NodeData)MUL, CreateNode(NUM, -1.0, NULL, NULL), u_prime);
//     return CreateNode(BI_OP, (NodeData)DIV, neg_u_prime, sin_squared);
// }

// Node* DiffExp(Node* node) {
//     // (exp(u))' = exp(u)*u'
//     Node* u = node->left;
//     Node* u_prime = Differentiate(u);
//     Node* exp_u = CreateNode(UN_OP, (NodeData)EXP, CopySubtree(u), NULL);
//     return CreateNode(BI_OP, (NodeData)MUL, exp_u, u_prime);
// }

// Node* DiffLn(Node* node) {
//     // (ln(u))' = u' / u
//     Node* u = node->left;
//     Node* u_prime = Differentiate(u);
//     return CreateNode(BI_OP, (NodeData)DIV, u_prime, CopySubtree(u));
// }

// Node* DiffSqrt(Node* node) {
//     // (sqrt(u))' = u' / (2*sqrt(u))
//     Node* u = node->left;
//     Node* u_prime = Differentiate(u);
//     Node* two = CreateNode(NUM, 2.0, NULL, NULL);
//     Node* sqrt_u = CreateNode(UN_OP, (NodeData)SQRT, CopySubtree(u), NULL);
//     Node* denominator = CreateNode(BI_OP, (NodeData)MUL, two, sqrt_u);
//     return CreateNode(BI_OP, (NodeData)DIV, u_prime, denominator);
// }