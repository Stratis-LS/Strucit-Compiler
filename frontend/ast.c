#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

extern int line_num;   /* defini dans le lexer */


ASTNode *make_node(NodeKind kind) {
    ASTNode *n = (ASTNode *) malloc(sizeof(ASTNode));
    if (!n) { fprintf(stderr, "Erreur malloc\n"); exit(1); }
    n->kind   = kind;
    n->type   = TYPE_UNKNOWN;
    n->sval   = NULL;
    n->ival   = 0;
    n->line   = line_num;
    n->left   = NULL;
    n->right  = NULL;
    n->extra  = NULL;
    n->extra2 = NULL;
    n->next   = NULL;
    return n;
}

ASTNode *make_binop(const char *op, ASTNode *left, ASTNode *right) {
    ASTNode *n = make_node(NODE_BINOP);
    n->sval    = strdup(op);
    n->left    = left;
    n->right   = right;
    return n;
}

ASTNode *make_unop(const char *op, ASTNode *operand) {
    ASTNode *n = make_node(NODE_UNOP);
    n->sval    = strdup(op);
    n->left    = operand;
    return n;
}

ASTNode *make_ident(const char *name) {
    ASTNode *n = make_node(NODE_IDENT);
    n->sval    = strdup(name);
    return n;
}

ASTNode *make_int_const(int val) {
    ASTNode *n = make_node(NODE_INT_CONST);
    n->ival    = val;
    return n;
}

ASTNode *make_assign(ASTNode *lhs, ASTNode *rhs) {
    ASTNode *n = make_node(NODE_ASSIGN);
    n->left    = lhs;
    n->right   = rhs;
    return n;
}

ASTNode *make_arrow(ASTNode *ptr, const char *field) {
    ASTNode *n = make_node(NODE_ARROW);
    n->left    = ptr;
    n->sval    = strdup(field);
    return n;
}

ASTNode *append_list(ASTNode *list, ASTNode *node) {
    if (!node) return list;
    if (!list) return node;
    ASTNode *cur = list;
    while (cur->next) cur = cur->next;
    cur->next = node;
    return list;
}

int list_length(ASTNode *list) {
    int n = 0;
    while (list) { n++; list = list->next; }
    return n;
}

void free_ast(ASTNode *node) {
    if (!node) return;
    free_ast(node->left);
    free_ast(node->right);
    free_ast(node->extra);
    free_ast(node->extra2);
    free_ast(node->next);
    free(node->sval);
    free(node);
}