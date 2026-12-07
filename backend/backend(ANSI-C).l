%option noyywrap
%option yylineno
%option noinput
%option nounput

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structbe.tab.h"
int lex_error = 0;
%}

%x COMMENTAIRE

LETTER      [a-zA-Z_]
DIGIT       [0-9]
IDENT       {LETTER}({LETTER}|{DIGIT}|_)*

%%

"/*"                { BEGIN(COMMENTAIRE); }
<COMMENTAIRE>"*/"   { BEGIN(INITIAL); }
<COMMENTAIRE>.      ;
<COMMENTAIRE>\n     ;
<COMMENTAIRE><<EOF>> { fprintf(stderr, "Erreur lexicale ligne %d : commentaire non ferme\n", yylineno); lex_error = 1; yyterminate(); }

"extern"        { return EXTERN; }
"int"           { return INT;    }
"void"          { return VOID;   }
"goto"          { return GOTO;   }
"if"            { return IF;     }
"return"        { return RETURN; }

"<<="   { return LSHIFT; }
">>="   { return RSHIFT; }
"<<"    { return LSHIFT; }
">>"    { return RSHIFT; }
"++"    { return INCR; }
"--"    { return DECR; }
"<="    { return LE; }
">="    { return GE; }
"<"     { return LT; }
">"     { return GT; }
"=="    { return EQ; }
"!="    { return NE; }

"+"     { return '+'; }
"-"     { return '-'; }
"*"     { return '*'; }
"/"     { return '/'; }
"&"     { return '&'; }
"="     { return '='; }

{DIGIT}+    { yylval.ival = atoi(yytext); return INT_CONST; }

{IDENT}":"  {
    int len = yyleng - 1;
    yylval.sval = (char*)malloc(len + 1);
    strncpy(yylval.sval, yytext, len);
    yylval.sval[len] = '\0';
    return LABEL_DEF;
}

{IDENT}     { yylval.sval = strdup(yytext); return IDENT; }

"("     { return '('; }
")"     { return ')'; }
"{"     { return '{'; }
"}"     { return '}'; }
";"     { return ';'; }
","     { return ','; }

[ \t\r\n]+  ;

.   { fprintf(stderr, "Caractere invalide: %c. Ligne %d\n", yytext[0], yylineno); lex_error = 1; }

%%
