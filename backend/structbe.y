%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int  yylex(void);
extern int  yylineno;
extern int  lex_error;
void        yyerror(const char *msg);
%}

%union {
    int   ival;
    char *sval;
}

/* Liberation des chaines abandonnees apres une erreur de syntaxe */
%destructor { free($$); } <sval>

/* Tokens avec valeur */
%token <sval>  IDENT      /* identifiant : x, _t1, malloc, ... */
%token <sval>  LABEL_DEF  /* definition de label : Lfor1:  Ltest2: */
%token <ival>  INT_CONST  /* constante entiere : 0, 4, 100 */

/* Mots-cles sans valeur */
%token  EXTERN             /* extern */
%token  INT                /* int */
%token  VOID               /* void */
%token  GOTO               /* goto  -- nouveau par rapport au frontend */
%token  IF                 /* if   -- suivi de goto dans le backend */
%token  RETURN             /* return */

/* Operateurs de comparaison */
%token  LE GE EQ NE LT GT /* <= >= == != < > */
%token  LSHIFT RSHIFT         /* << >> */
%token  INCR DECR              /* ++ -- */

/* PRIORITES DES OPERATEURS (de la moins prioritaire a la plus prioritaire) */
%right '='
%left  LSHIFT RSHIFT
%left  '+' '-'
%left  '*' '/'
%right UMINUS UADDR UDEREF
%right UINCR UDECR

%%

program
    : decl_list
        {
            printf("Analyse syntaxique OK\n");
        }
    ;

decl_list
    : /* vide */
    | decl_list decl
    ;

decl
    : extern_decl      /* ex: extern void *malloc(int size); */
    | func_decl        /* ex: void *allouer(void *p) { ... } */
    | var_decl ';'     /* ex: int x;  ou  void *p; */
    ;

extern_decl
    : EXTERN INT IDENT '(' param_list ')' ';'
        { free($3); }
    | EXTERN VOID IDENT '(' param_list ')' ';'
        { free($3); }
    | EXTERN VOID '*' IDENT '(' param_list ')' ';'
        { free($4); }
    | EXTERN INT IDENT ';'
        { free($3); }
    | EXTERN VOID '*' IDENT ';'
        { free($4); }
    ;

func_decl
    : INT IDENT '(' param_list ')' block
        { free($2); }
    | VOID IDENT '(' param_list ')' block
        { free($2); }
    | VOID '*' IDENT '(' param_list ')' block
        { free($3); }
    ;

param_list
    : /* vide */
    | param_list_ne
    ;

param_list_ne
    : param
    | param_list_ne ',' param
    ;

param
    : INT IDENT     { free($2); }    /* int x */
    | VOID '*' IDENT { free($3); }   /* void *p */
    ;

var_decl
    : INT IDENT      { free($2); }   /* int x;     */
    | VOID '*' IDENT { free($3); }   /* void *ptr; */
    ;

block
    : '{' mixed_list '}'
    ;

mixed_list
    : /* vide */
    | mixed_list mixed_item
    ;

mixed_item
    : var_decl ';'   /* declaration de variable : int _t1;  ou  void *_t2; */
    | stmt           /* instruction quelconque */
    ;

stmt
    : expr ';'
    | IF '(' condition ')' GOTO IDENT ';'
        {
            free($6);
        }
    | GOTO IDENT ';'
        {
            free($2);
        }
    | RETURN expr ';'
    | RETURN ';'
    | block
    | LABEL_DEF
        {
            free($1);
        }
    ;

condition
    : expr EQ expr   /* expr == expr */
    | expr NE expr   /* expr != expr */
    | expr LT expr   /* expr <  expr */
    | expr GT expr   /* expr >  expr */
    | expr LE expr   /* expr <= expr */
    | expr GE expr   /* expr >= expr */
    ;

expr
    : assign_expr
    ;

assign_expr
    : add_expr
    | unary_expr '=' add_expr
    ;

add_expr
    : mul_expr
    | add_expr '+' mul_expr      /* addition */
    | add_expr '-' mul_expr      /* soustraction */
    | add_expr LSHIFT mul_expr   /* decalage gauche << */
    | add_expr RSHIFT mul_expr   /* decalage droit  >> */
    ;

mul_expr
    : unary_expr
    | mul_expr '*' unary_expr   /* multiplication */
    | mul_expr '/' unary_expr   /* division */
    ;

unary_expr
    : postfix_expr
    | '-' unary_expr  %prec UMINUS
    | '&' unary_expr  %prec UADDR
    | '*' unary_expr  %prec UDEREF
    | INCR unary_expr  %prec UINCR
    | DECR unary_expr  %prec UDECR
    ;
postfix_expr
    : primary_expr
    | postfix_expr '(' arg_list ')'
    | postfix_expr INCR
    | postfix_expr DECR
    ;

primary_expr
    : INT_CONST        /* constante entiere : 0, 4, 100 */
    | IDENT { free($1); }  /* identifiant : x, _t1, allouer, ... */
    | '(' expr ')'         /* expression parenthesee */
    ;

arg_list
    : /* vide */
    | arg_list_ne
    ;

arg_list_ne
    : expr
    | arg_list_ne ',' expr
    ;

%%

void yyerror(const char *msg) {
    fprintf(stderr,
        "Erreur syntaxique ligne %d : %s\n",
        yylineno, msg);
}

int main(int argc, char *argv[]) {
    extern FILE *yyin;

    if (argc < 2) {
        fprintf(stderr,
            "Usage : %s <fichier_backend.c>\n", argv[0]);
        return 1;
    }

    yyin = fopen(argv[1], "r");
    if (!yyin) {
        fprintf(stderr,
            "Erreur : impossible d'ouvrir '%s'\n", argv[1]);
        return 1;
    }

    int ret = yyparse();

    if (lex_error) ret = 1;

    fclose(yyin);

    if (ret == 0)
        fprintf(stderr, "Analyse reussie.\n");
    else
        fprintf(stderr, "Analyse echouee.\n");

    return ret;
}
