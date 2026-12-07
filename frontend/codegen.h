#ifndef CODEGEN_H
#define CODEGEN_H

#include "ast.h"
#include "symtable.h"


typedef struct {
    char    *name;    
    TypeKind type;      
    int      is_addr;   
} GenResult;


typedef struct {
    SymTable *symtable;
    FILE     *out;
    int       tmp_count;
    int       label_count;
    char     *current_func;
    int       error_compil;
} CodeGen;


CodeGen   *codegen_create(SymTable *st, FILE *out);
void       codegen_destroy(CodeGen *cg);


void       codegen_program(CodeGen *cg, ASTNode *root);


void       codegen_struct_decl(CodeGen *cg, ASTNode *node);
void       codegen_extern_decl(CodeGen *cg, ASTNode *node);
void       codegen_func_decl(CodeGen *cg, ASTNode *node);

void       codegen_stmt(CodeGen *cg, ASTNode *node);
void       codegen_block(CodeGen *cg, ASTNode *node);
void       codegen_if(CodeGen *cg, ASTNode *node);
void       codegen_for(CodeGen *cg, ASTNode *node);
void       codegen_while(CodeGen *cg, ASTNode *node);
void       codegen_return(CodeGen *cg, ASTNode *node);


GenResult  codegen_expr(CodeGen *cg, ASTNode *node);


void       codegen_cond(CodeGen *cg, ASTNode *cond,
                        const char *label_true,
                        const char *label_false);


char      *codegen_new_tmp(CodeGen *cg);
char      *codegen_new_label(CodeGen *cg, const char *prefix);
void       codegen_emit(CodeGen *cg, const char *fmt, ...);
void       codegen_emit_label(CodeGen *cg, const char *label);
TypeKind   codegen_type_of(CodeGen *cg, ASTNode *node);


const char *typekind_to_backend(TypeKind t);

#endif