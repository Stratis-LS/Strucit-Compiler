%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "structfe.tab.h"

int line_num = 1;
int lex_error = 0;
%}

%option noyywrap
%option nounput
%option noinput
%x COMMENT


ID          [a-zA-Z_][a-zA-Z0-9_]*
INT_CONST   [0-9]+
WS          [ \t\r]+

%%

"/*"            { BEGIN(COMMENT); }
<COMMENT>"*/"    { BEGIN(INITIAL); }
<COMMENT>"\n"    { line_num++; }
<COMMENT>.       { /* ignore */ }
<COMMENT><<EOF>> {
    fprintf(stderr, "Erreur lexicale ligne %d : commentaire non ferme\n", line_num);
    lex_error = 1;
    return 0;
}

"\n"        { line_num++; }
{WS}        { }

"extern"    { return EXTERN;  }
"int"       { return INT;     }
"void"      { return VOID;    }
"for"       { return FOR;     }
"while"     { return WHILE;   }
"if"        { return IF;      }
"else"      { return ELSE;    }
"return"    { return RETURN;  }
"struct"    { return STRUCT;  }
"sizeof"    { return SIZEOF;  }

"<="        { return LE;  }
">="        { return GE;  }
"=="        { return EQ;  }
"!="        { return NE;  }
"<"         { return LT;  }
">"         { return GT;  }
"&&"        { return AND; }
"||"        { return OR;  }
"->"        { return ARROW; }
"++"        { return INCR; }
"--"        { return DECR; }
"<<"    { return LSHIFT; }
">>"    { return RSHIFT; }

"+"         { return '+'; }
"-"         { return '-'; }
"*"         { return '*'; }
"/"         { return '/'; }
"="         { return '='; }
"&"         { return '&'; }
"("         { return '('; }
")"         { return ')'; }
"{"         { return '{'; }
"}"         { return '}'; }
"["         { return '['; }
"]"         { return ']'; }
";"         { return ';'; }
","         { return ','; }

{INT_CONST} {
                yylval.ival = atoi(yytext);
                return INT_CONST;
            }

{ID}        {
                yylval.sval = strdup(yytext);
                return IDENT;
            }

.           {
                fprintf(stderr,
                    "Erreur lexicale ligne %d : caractère '%s' inconnu\n",
                    line_num, yytext);
                lex_error = 1;
            }

%%