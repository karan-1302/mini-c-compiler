/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton interface for Bison's Yacc-like parsers in C

   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     NUMBER = 258,
     ID = 259,
     INT = 260,
     FLOAT = 261,
     DOUBLE = 262,
     IF = 263,
     ELSE = 264,
     WHILE = 265,
     FOR = 266,
     ASSIGN = 267,
     EQ = 268,
     NEQ = 269,
     LT = 270,
     GT = 271,
     PLUS = 272,
     MINUS = 273,
     STAR = 274,
     SLASH = 275,
     LPAREN = 276,
     RPAREN = 277,
     LBRACE = 278,
     RBRACE = 279,
     SEMICOLON = 280,
     COMMA = 281
   };
#endif
/* Tokens.  */
#define NUMBER 258
#define ID 259
#define INT 260
#define FLOAT 261
#define DOUBLE 262
#define IF 263
#define ELSE 264
#define WHILE 265
#define FOR 266
#define ASSIGN 267
#define EQ 268
#define NEQ 269
#define LT 270
#define GT 271
#define PLUS 272
#define MINUS 273
#define STAR 274
#define SLASH 275
#define LPAREN 276
#define RPAREN 277
#define LBRACE 278
#define RBRACE 279
#define SEMICOLON 280
#define COMMA 281




#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 95 "src/parser.y"
{
    char *sval;
    struct AssignExpr *anode;
    ASTNode *ast;
}
/* Line 1529 of yacc.c.  */
#line 107 "src/parser.tab.h"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif

extern YYSTYPE yylval;

