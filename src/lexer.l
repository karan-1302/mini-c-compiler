%{
#include "types.h"
#include "parser.tab.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
%}

%x COMMENT

%%

"/*"            { BEGIN(COMMENT); }
<COMMENT>"*/"   { BEGIN(INITIAL); }
<COMMENT>.      { /* skip comment content */ }
<COMMENT>\n     { /* skip newlines in comments */ }

"//".*          { /* skip line comments */ }

"int"           { return INT; }
"float"         { return FLOAT; }
"double"        { return DOUBLE; }
"if"            { return IF; }
"else"          { return ELSE; }
"while"         { return WHILE; }
"for"           { return FOR; }

[0-9]+           { yylval.sval = strdup(yytext); return NUMBER; }
[0-9]+\.[0-9]+   { yylval.sval = strdup(yytext); return NUMBER; }
[a-zA-Z_][a-zA-Z0-9_]* { yylval.sval = strdup(yytext); return ID; }

"=="            { return EQ; }
"!="            { return NEQ; }
"="             { return ASSIGN; }
"<"             { return LT; }
">"             { return GT; }
"+"             { return PLUS; }
"-"             { return MINUS; }
"*"             { return STAR; }
"/"             { return SLASH; }
"("             { return LPAREN; }
")"             { return RPAREN; }
"{"             { return LBRACE; }
"}"             { return RBRACE; }
";"             { return SEMICOLON; }
","             { return COMMA; }

[ \t\r\n]+    { /* skip whitespace */ }
.                { fprintf(stderr, "Unknown character: %s\n", yytext); }

%%

int yywrap() { return 1; }
