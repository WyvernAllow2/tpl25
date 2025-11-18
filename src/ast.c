#include "ast.h"

#include <stdlib.h>

/* TODO: Use an arena allocator. All the nodes in the tree have the same lifetime. */
static Node *alloc_node(void) {
    return malloc(sizeof(Node));
}

Node *make_leaf_node(int32_t value) {
    Node *node = alloc_node();
    *node = (Node){
        .type = NODE_LEAF,
        .as.leaf.value = value,
    };
    return node;
}

Node *make_unary_node(Token_Type op, Node *operand) {
    Node *node = alloc_node();
    *node = (Node){
        .type = NODE_UNARY,
        .as.unary = {op, operand},
    };
    return node;
}

Node *make_binary_node(Node *left, Token_Type op, Node *right) {
    Node *node = alloc_node();
    *node = (Node){
        .type = NODE_BINARY,
        .as.binary = {left, op, right},
    };
    return node;
}
