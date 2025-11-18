#ifndef AST_H
#define AST_H

#include <stdint.h>

#include "token.h"

typedef enum Node_Type {
    NODE_LEAF,
    NODE_UNARY,
    NODE_BINARY,
} Node_Type;

typedef struct Node_Type_Leaf {
    int32_t value;
} Node_Type_Leaf;

typedef struct Node_Type_Unary {
    Token_Type op;
    struct Node *operand;
} Node_Type_Unary;

typedef struct Node_Type_Binary {
    struct Node *left;
    Token_Type op;
    struct Node *right;
} Node_Type_Binary;

typedef struct Node {
    Node_Type type;

    union Node_Union {
        Node_Type_Leaf leaf;
        Node_Type_Unary unary;
        Node_Type_Binary binary;
    } as;
} Node;

Node *make_leaf_node(int32_t value);
Node *make_unary_node(Token_Type op, Node *operand);
Node *make_binary_node(Node *left, Token_Type op, Node *right);

#endif /* AST_H */
