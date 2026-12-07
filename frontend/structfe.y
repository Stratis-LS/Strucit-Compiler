%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "symtable.h"
#include "codegen.h"

extern int  yylex(void);
extern int  line_num;
void        yyerror(const char *msg);

extern int  lex_error;

static SymTable *symtable = NULL;
static CodeGen  *codegen  = NULL;

/* Enregistre une fonction dans la table des symboles avec son nombre
   de parametres (utilise pour verifier les appels). */
static void declare_func(ASTNode *n, TypeKind ret, int is_extern) {
    Symbol *s = symtable_add_func(symtable, n->sval, ret, is_extern);
    if (s && s->nparams < 0)
        s->nparams = list_length(n->left);
}

%}

%union {
    int      ival;
    char    *sval;
    ASTNode *node;
    TypeKind type;
}

/* Liberation des valeurs semantiques abandonnees apres une erreur de syntaxe */
%destructor { free($$); }     <sval>
%destructor { free_ast($$); } <node>

%token <sval>  IDENT
%token <ival>  INT_CONST
%token         EXTERN INT VOID FOR WHILE IF ELSE RETURN STRUCT SIZEOF
%token         LE GE EQ NE LT GT AND OR ARROW
%token         INCR DECR
%token         LSHIFT RSHIFT

%type <node>  program
%type <node>  decl_list decl
%type <node>  struct_decl field_list field_decl
%type <node>  extern_decl
%type <node>  func_decl param_list param_list_ne param
%type <node>  var_decl var_decl_list
%type <node>  block stmt_list stmt
%type <node>  expr assign_expr
%type <node>  add_expr mul_expr unary_expr postfix_expr primary_expr
%type <node>  arg_list arg_list_ne
%type <node>  condition and_cond cmp_cond
%type <node>  return_stmt if_stmt for_stmt while_stmt
%type <node>  fptr_decl

%right '='
%left  OR
%left  AND
%left  EQ NE
%left  LT GT LE GE
%left  LSHIFT RSHIFT 
%left  '+' '-'
%left  '*' '/'
%right UMINUS UADDR UDEREF
%nonassoc IF_PREC
%nonassoc ELSE

%%



program
    : decl_list
        {
            ASTNode *root = make_node(NODE_PROGRAM);
            root->left = $1;
            codegen_program(codegen, root);
            free_ast(root);
            $$ = NULL;
        }
    ;

decl_list
    : /* vide */
        { $$ = NULL; }
    | decl_list decl
        { $$ = append_list($1, $2); }
    ;

decl
    : struct_decl  { $$ = $1; }
    | extern_decl  { $$ = $1; }
    | func_decl    { $$ = $1; }
    | var_decl ';'
        {
            /* variable globale : doit etre connue de la table des symboles */
            symtable_add_var(symtable, $1->sval, $1->type,
                             $1->extra ? $1->extra->sval : NULL, 0);
            $$ = $1;
        }
    | fptr_decl ';' { $$ = $1; }
    ;

fptr_decl
    : INT '(' '*' IDENT ')' '(' param_list ')'
        {
            ASTNode *n = make_node(NODE_VAR_DECL);
            n->sval    = strdup($4);
            n->type    = TYPE_FUNC_PTR;
            free($4);
            free_ast($7);   /* la liste de parametres du type n'est pas conservee */
            symtable_add_var(symtable, n->sval,
                             TYPE_FUNC_PTR, NULL, 0);
            $$ = n;
        }
    ;


struct_decl
    : STRUCT IDENT '{' field_list '}' ';'
        {
            ASTNode *n = make_node(NODE_STRUCT_DECL);
            n->sval    = strdup($2);
            n->left    = $4;
            free($2);
            StructInfo *si = symtable_add_struct(symtable, n->sval);
            ASTNode *f = $4;
            while (f) {
                symtable_add_field(si, f->sval, f->type);
                f = f->next;
            }
            symtable_compute_offsets(si);
            $$ = n;
        }
    ;

field_list
    : /* vide */
        { $$ = NULL; }
    | field_list field_decl
        { $$ = append_list($1, $2); }
    ;

field_decl
    : INT IDENT ';'
        {
            ASTNode *n = make_node(NODE_FIELD_DECL);
            n->sval    = strdup($2);
            n->type    = TYPE_INT;
            free($2);
            $$ = n;
        }
    | STRUCT IDENT '*' IDENT ';'
        {
            ASTNode *n = make_node(NODE_FIELD_DECL);
            n->sval    = strdup($4);
            n->type    = TYPE_STRUCT_PTR;
            n->extra   = make_ident($2);
            free($2);
            free($4);
            $$ = n;
        }
    ;



extern_decl
    : EXTERN INT IDENT '(' param_list ')' ';'
        {
            ASTNode *n = make_node(NODE_EXTERN_DECL);
            n->sval    = strdup($3);
            n->type    = TYPE_INT;
            n->left    = $5;
            free($3);
            declare_func(n, TYPE_INT, 1);
            $$ = n;
        }
    | EXTERN VOID IDENT '(' param_list ')' ';'
        {
            ASTNode *n = make_node(NODE_EXTERN_DECL);
            n->sval    = strdup($3);
            n->type    = TYPE_VOID;
            n->left    = $5;
            free($3);
            declare_func(n, TYPE_VOID, 1);
            $$ = n;
        }
    | EXTERN VOID '*' IDENT '(' param_list ')' ';'
        {
            ASTNode *n = make_node(NODE_EXTERN_DECL);
            n->sval    = strdup($4);
            n->type    = TYPE_VOID_PTR;
            n->left    = $6;
            free($4);
            declare_func(n, TYPE_VOID_PTR, 1);
            $$ = n;
        }
    | EXTERN STRUCT IDENT '*' IDENT '(' param_list ')' ';'
        {
            ASTNode *n = make_node(NODE_EXTERN_DECL);
            n->sval    = strdup($5);
            n->type    = TYPE_STRUCT_PTR;
            n->left    = $7;
            free($3);
            free($5);
            declare_func(n, TYPE_STRUCT_PTR, 1);
            $$ = n;
        }
    | EXTERN INT IDENT ';'
        {
            ASTNode *n = make_node(NODE_EXTERN_DECL);
            n->sval    = strdup($3);
            n->type    = TYPE_INT;
            n->left    = NULL;
            free($3);
            symtable_add_var(symtable, n->sval, TYPE_INT, NULL, 1);
            $$ = n;
        }
    | EXTERN VOID '*' IDENT ';'
        {
            ASTNode *n = make_node(NODE_EXTERN_DECL);
            n->sval    = strdup($4);
            n->type    = TYPE_VOID_PTR;
            n->left    = NULL;
            free($4);
            symtable_add_var(symtable, n->sval, TYPE_VOID_PTR, NULL, 1);
            $$ = n;
        }
    ;



func_decl
    : INT IDENT '(' param_list ')' block
        {
            ASTNode *n = make_node(NODE_FUNC_DECL);
            n->sval    = strdup($2);
            n->type    = TYPE_INT;
            n->left    = $4;
            n->right   = $6;
            free($2);
            declare_func(n, TYPE_INT, 0);
            $$ = n;
        }
    | VOID IDENT '(' param_list ')' block
        {
            ASTNode *n = make_node(NODE_FUNC_DECL);
            n->sval    = strdup($2);
            n->type    = TYPE_VOID;
            n->left    = $4;
            n->right   = $6;
            free($2);
            declare_func(n, TYPE_VOID, 0);
            $$ = n;
        }
    | VOID '*' IDENT '(' param_list ')' block
        {
            ASTNode *n = make_node(NODE_FUNC_DECL);
            n->sval    = strdup($3);
            n->type    = TYPE_VOID_PTR;
            n->left    = $5;
            n->right   = $7;
            free($3);
            declare_func(n, TYPE_VOID_PTR, 0);
            $$ = n;
        }
    | STRUCT IDENT '*' IDENT '(' param_list ')' block
        {
            ASTNode *n = make_node(NODE_FUNC_DECL);
            n->sval    = strdup($4);
            n->type    = TYPE_STRUCT_PTR;
            n->left    = $6;
            n->right   = $8;
            free($2);
            free($4);
            declare_func(n, TYPE_STRUCT_PTR, 0);
            $$ = n;
        }
    ;


param_list
    : /* vide */
        { $$ = NULL; }
    | param_list_ne
        { $$ = $1; }
    ;

param_list_ne
    : param
        { $$ = $1; }
    | param_list_ne ',' param
        { $$ = append_list($1, $3); }
    ;

param
    : INT IDENT
        {
            ASTNode *n = make_node(NODE_PARAM);
            n->sval    = strdup($2);
            n->type    = TYPE_INT;
            free($2);
            $$ = n;
        }
    | VOID '*' IDENT
        {
            ASTNode *n = make_node(NODE_PARAM);
            n->sval    = strdup($3);
            n->type    = TYPE_VOID_PTR;
            free($3);
            $$ = n;
        }
    | INT '*' IDENT
        {
            ASTNode *n = make_node(NODE_PARAM);
            n->sval    = strdup($3);
            n->type    = TYPE_INT_PTR;
            free($3);
            $$ = n;
        }
    | STRUCT IDENT '*' IDENT
        {
            ASTNode *n = make_node(NODE_PARAM);
            n->sval    = strdup($4);
            n->type    = TYPE_STRUCT_PTR;
            n->extra   = make_ident($2);
            free($2);
            free($4);
            $$ = n;
        }
    | STRUCT IDENT '*' '(' '*' IDENT ')' '(' param_list ')'
        {
            ASTNode *n = make_node(NODE_PARAM);
            n->sval    = strdup($6);
            n->type    = TYPE_FUNC_PTR;
            free($2);
            free($6);
            free_ast($9);   /* idem */
            $$ = n;
        }
    ;



var_decl
    : INT IDENT
        {
            ASTNode *n = make_node(NODE_VAR_DECL);
            n->sval    = strdup($2);
            n->type    = TYPE_INT;
            free($2);
            $$ = n;
        }
    | VOID '*' IDENT
        {
            ASTNode *n = make_node(NODE_VAR_DECL);
            n->sval    = strdup($3);
            n->type    = TYPE_VOID_PTR;
            free($3);
            $$ = n;
        }
    | INT '*' IDENT
        {
            ASTNode *n = make_node(NODE_VAR_DECL);
            n->sval    = strdup($3);
            n->type    = TYPE_INT_PTR;
            free($3);
            $$ = n;
        }
    | STRUCT IDENT '*' IDENT
        {
            ASTNode *n = make_node(NODE_VAR_DECL);
            n->sval    = strdup($4);
            n->type    = TYPE_STRUCT_PTR;
            n->extra   = make_ident($2);
            free($2);
            free($4);
            $$ = n;
        }
    ;

var_decl_list
    : /* vide */
        { $$ = NULL; }
    | var_decl_list var_decl ';'
        { $$ = append_list($1, $2); }
    | var_decl_list fptr_decl ';'
        { $$ = append_list($1, $2); }
    ;



block
    : '{' var_decl_list stmt_list '}'
        {
            ASTNode *n = make_node(NODE_BLOCK);
            n->left    = $2;
            n->right   = $3;
            $$ = n;
        }
    ;



stmt_list
    : /* vide */
        { $$ = NULL; }
    | stmt_list stmt
        { $$ = append_list($1, $2); }
    ;

stmt
    : expr ';'
        {
            ASTNode *n = make_node(NODE_EXPR_STMT);
            n->left    = $1;
            $$ = n;
        }
    | if_stmt     { $$ = $1; }
    | for_stmt    { $$ = $1; }
    | while_stmt  { $$ = $1; }
    | return_stmt { $$ = $1; }
    | block       { $$ = $1; }
    ;


if_stmt
    : IF '(' condition ')' stmt %prec IF_PREC
        {
            ASTNode *n = make_node(NODE_IF);
            n->left    = $3;
            n->right   = $5;
            n->extra   = NULL;
            $$ = n;
        }
    | IF '(' condition ')' stmt ELSE stmt
        {
            ASTNode *n = make_node(NODE_IF_ELSE);
            n->left    = $3;
                        n->right   = $5;
            n->extra   = $7;
            $$ = n;
        }
    ;



for_stmt
    : FOR '(' expr ';' condition ';' expr ')' stmt
        {
            ASTNode *n = make_node(NODE_FOR);
            n->left    = $3;
            n->right   = $5;
            n->extra   = $7;
            n->extra2  = $9;
            $$ = n;
        }
    ;


while_stmt
    : WHILE '(' condition ')' stmt
        {
            ASTNode *n = make_node(NODE_WHILE);
            n->left    = $3;
            n->right   = $5;
            $$ = n;
        }
    ;


return_stmt
    : RETURN expr ';'
        {
            ASTNode *n = make_node(NODE_RETURN);
            n->left    = $2;
            $$ = n;
        }
    | RETURN ';'
        {
            ASTNode *n = make_node(NODE_RETURN);
            n->left    = NULL;
            $$ = n;
        }
    ;



condition
    : and_cond
        { $$ = $1; }
    | condition OR and_cond
        { $$ = make_binop("||", $1, $3); }
    ;

and_cond
    : cmp_cond
        { $$ = $1; }
    | and_cond AND cmp_cond
        { $$ = make_binop("&&", $1, $3); }
    ;

cmp_cond
    : expr EQ expr { $$ = make_binop("==", $1, $3); }
    | expr NE expr { $$ = make_binop("!=", $1, $3); }
    | expr LT expr { $$ = make_binop("<",  $1, $3); }
    | expr GT expr { $$ = make_binop(">",  $1, $3); }
    | expr LE expr { $$ = make_binop("<=", $1, $3); }
    | expr GE expr { $$ = make_binop(">=", $1, $3); }
    ;

expr
    : assign_expr
        { $$ = $1; }
    ;

assign_expr
    : add_expr
        { $$ = $1; }
    | unary_expr '=' assign_expr
        { $$ = make_assign($1, $3); }
    ;

add_expr
    : mul_expr
        { $$ = $1; }
    | add_expr '+' mul_expr
        { $$ = make_binop("+", $1, $3); }
    | add_expr '-' mul_expr
        { $$ = make_binop("-", $1, $3); }
    | add_expr LSHIFT mul_expr
        { $$ = make_binop("<<", $1, $3); }
    | add_expr RSHIFT mul_expr
        { $$ = make_binop(">>", $1, $3); }
    ;

mul_expr
    : unary_expr
        { $$ = $1; }
    | mul_expr '*' unary_expr
        { $$ = make_binop("*", $1, $3); }
    | mul_expr '/' unary_expr
        { $$ = make_binop("/", $1, $3); }
    ;

unary_expr
    : postfix_expr
        { $$ = $1; }
    | '-' unary_expr %prec UMINUS
        { $$ = make_unop("-", $2); }
    | '&' unary_expr %prec UADDR
        { $$ = make_unop("&", $2); }
    | '*' unary_expr %prec UDEREF
        { $$ = make_unop("*", $2); }
    | INCR unary_expr
        { $$ = make_unop("pre++", $2); }
    | DECR unary_expr
        { $$ = make_unop("pre--", $2); }
    | SIZEOF '(' IDENT ')'
        {
            ASTNode *n = make_node(NODE_SIZEOF);
            n->left    = make_ident($3);
            free($3);
            $$ = n;
        }
    | SIZEOF '(' INT ')'
        {
            ASTNode *n = make_node(NODE_SIZEOF);
            n->left    = make_int_const(4);
            n->type    = TYPE_INT;
            $$ = n;
        }
    | SIZEOF '(' VOID '*' ')'
        {
            ASTNode *n = make_node(NODE_SIZEOF);
            n->left    = make_int_const(4);
            n->type    = TYPE_VOID_PTR;
            $$ = n;
        }
    | SIZEOF '(' INT '*' ')'
        {
            ASTNode *n = make_node(NODE_SIZEOF);
            n->left    = make_int_const(4);
            n->type    = TYPE_INT_PTR;
            $$ = n;
        }
    | SIZEOF '(' STRUCT IDENT ')'
        {
            ASTNode *n = make_node(NODE_SIZEOF);
            n->left    = make_ident($4);
            n->ival    = 1;            /* 1 = taille d'une struct par valeur */
            n->type    = TYPE_INT;
            free($4);
            $$ = n;
        }
    | SIZEOF '(' STRUCT IDENT '*' ')'
        {
            ASTNode *n = make_node(NODE_SIZEOF);
            n->left    = make_ident($4);
            n->type    = TYPE_STRUCT_PTR;
            free($4);
            $$ = n;
        }
    ;

postfix_expr
    : primary_expr
        { $$ = $1; }
    | postfix_expr ARROW IDENT
        {
            $$ = make_arrow($1, $3);
            free($3);
        }
    | postfix_expr '(' arg_list ')'
        {
            ASTNode *n = make_node(NODE_CALL);
            n->left    = $1;
            n->right   = $3;
            $$ = n;
        }

    | postfix_expr INCR
        {
            $$ = make_unop("++", $1);
        }
    | postfix_expr DECR
        {
            $$ = make_unop("--", $1);
        }
    ;

primary_expr
    : INT_CONST
        { $$ = make_int_const($1); }
    | IDENT
        { $$ = make_ident($1); free($1); }
    | '(' expr ')'
        { $$ = $2; }
    ;

arg_list
    : /* vide */
        { $$ = NULL; }
    | arg_list_ne
        { $$ = $1; }
    ;

arg_list_ne
    : expr
        { $$ = $1; }
    | arg_list_ne ',' expr
        { $$ = append_list($1, $3); }
    ;

%%



void yyerror(const char *msg) {
    fprintf(stderr, "Erreur syntaxe ligne %d : %s\n",
            line_num, msg);
}


int main(int argc, char *argv[]) {
    FILE *input  = NULL;
    FILE *output = NULL;

    if (argc < 2) {
        fprintf(stderr,
            "Usage: %s <fichier_frontend.c> [fichier_backend.c]\n",
            argv[0]);
        return 1;
    }

    input = fopen(argv[1], "r");
    if (!input) {
        fprintf(stderr,
            "Erreur : impossible d'ouvrir '%s'\n", argv[1]);
        return 1;
    }

    if (argc >= 3) {
        output = fopen(argv[2], "w");
        if (!output) {
            fprintf(stderr,
                "Erreur : impossible d'ouvrir '%s' en écriture\n",
                argv[2]);
            fclose(input);
            return 1;
        }
    } else {
        output = stdout;
    }

    extern FILE *yyin;
    yyin = input;

    symtable = symtable_create();
    codegen  = codegen_create(symtable, output);

    int ret = yyparse();

    int erreur = (ret != 0) || lex_error ||
                 codegen->error_compil || symtable_errors > 0;

    if (erreur) {
        if (lex_error)
            fprintf(stderr, "Compilation échouée (erreurs lexicales).\n");
        else if (codegen->error_compil || symtable_errors > 0)
            fprintf(stderr, "Compilation échouée (erreurs sémantiques).\n");
        else
            fprintf(stderr, "Compilation échouée.\n");
        ret = 1;
    } else {
        fprintf(stderr, "Compilation réussie.\n");
    }

    codegen_destroy(codegen);
    symtable_destroy(symtable);

    fclose(input);
    if (output != stdout) {
        fclose(output);
        if (erreur) remove(argv[2]);   /* pas de fichier de sortie partiel */
    }

    return ret;
}