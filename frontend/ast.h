#ifndef AST_H
#define AST_H


typedef enum {

    NODE_PROGRAM,
    NODE_STRUCT_DECL,
    NODE_FIELD_DECL,
    NODE_FUNC_DECL,
    NODE_VAR_DECL,
    NODE_EXTERN_DECL,
    NODE_PARAM,


    NODE_BLOCK,
    NODE_IF,
    NODE_IF_ELSE,
    NODE_FOR,
    NODE_WHILE,
    NODE_RETURN,
    NODE_EXPR_STMT,

    NODE_ASSIGN,
    NODE_BINOP,
    NODE_UNOP,
    NODE_CALL,
    NODE_IDENT,
    NODE_INT_CONST,
    NODE_ARROW,
    NODE_SIZEOF,
} NodeKind;


typedef enum {
    TYPE_INT,
    TYPE_VOID,
    TYPE_VOID_PTR,
    TYPE_STRUCT_PTR,   
    TYPE_FUNC_PTR,    
    TYPE_INT_PTR,      
    TYPE_UNKNOWN,
} TypeKind;


typedef struct ASTNode {
    NodeKind kind;
    TypeKind type;


    char *sval; 
    int   ival; 
    int   line;   /* ligne source (pour les messages d'erreur) */


    struct ASTNode *left;
    struct ASTNode *right;
    struct ASTNode *extra;
    struct ASTNode *extra2;


    struct ASTNode *next;
} ASTNode;


ASTNode *make_node(NodeKind kind);
ASTNode *make_binop(const char *op, ASTNode *left, ASTNode *right);
ASTNode *make_unop(const char *op, ASTNode *operand);
ASTNode *make_ident(const char *name);
ASTNode *make_int_const(int val);
ASTNode *make_assign(ASTNode *lhs, ASTNode *rhs);
ASTNode *make_arrow(ASTNode *ptr, const char *field);
ASTNode *append_list(ASTNode *list, ASTNode *node);
int      list_length(ASTNode *list);

void free_ast(ASTNode *node);

#endif
