/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C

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

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.3"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Using locations.  */
#define YYLSP_NEEDED 0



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




/* Copy the first part of user declarations.  */
#line 1 "src/parser.y"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"

// Function declarations from ast.c
ASTNode *ast_new_node(ASTNodeType type, const char *value);
void ast_add_child(ASTNode *parent, ASTNode *child);
void ast_print(ASTNode *node, int depth, int is_last);
void ast_free(ASTNode *node);

// Function declarations from semantic.c
void init_semantic(void);
void declare_var(const char *name, DataType type);
void check_var(const char *name);
DataType get_var_type(const char *name);
DataType infer_expr_type(const char *expr_str);
char *new_label(void);
void print_symbol_table(void);
int has_semantic_errors(void);
void check_type_compatibility(DataType type1, DataType type2, const char *context);
void report_type_issues(void);

// Function declarations from tac.c
void tac_init(void);
void tac_dump(void);
int tac_count(void);
const Tac *tac_get(int index);
void tac_emit_assign(const char *dest, const char *op1, const char *op, const char *op2);
void tac_emit_label(const char *label);
void tac_emit_goto(const char *label);
void tac_emit_if_goto(const char *op1, const char *op, const char *op2, const char *label);
void tac_emit_if_not_goto(const char *cond, const char *label);
int tac_mark(void);
void tac_insert_at(int index, Tac *node);
Tac *tac_new_label(const char *label);
Tac *tac_new_assign(const char *dest, const char *op1, const char *op, const char *op2);

// Function declarations from optimizer.c
void tac_optimize(void);

// Function declarations from codegen.c
void codegen_generate(void);

void yyerror(const char *s) { fprintf(stderr, "Parse error: %s\n", s); }
int yylex(void);
extern FILE *yyin;

int temp_count = 1;
char *new_temp(void) {
    char buf[16];
    snprintf(buf, sizeof(buf), "t%d", temp_count++);
    return strdup(buf);
}

typedef struct AssignExpr {
    char *lhs;
    char *rhs;
} AssignExpr;

static AssignExpr *make_assign_node(char *lhs, char *rhs) {
    AssignExpr *n = (AssignExpr*)malloc(sizeof(AssignExpr));
    n->lhs = lhs ? strdup(lhs) : NULL;
    n->rhs = rhs ? strdup(rhs) : NULL;
    return n;
}

static int marker_stack[32];
static char *marker_begin[32];
static char *marker_exit[32];
static int marker_top = 0;

// Global AST root
ASTNode *ast_root = NULL;

// Global variable to track current declaration type
static DataType current_decl_type = TYPE_INT;

// Helper to emit if-goto for relational expressions
static void emit_if_goto_for_expr(const char *expr_str, const char *label) {
    // Parse expression like "t1" (which is a temp holding a relational result)
    // or direct relational like "a > b"
    // For now, emit: if not expr_str goto label
    tac_emit_if_not_goto(expr_str, label);
}

#include <stdarg.h>
#include <ctype.h>

#define YYDEBUG 0



/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif

#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 95 "src/parser.y"
{
    char *sval;
    struct AssignExpr *anode;
    ASTNode *ast;
}
/* Line 193 of yacc.c.  */
#line 248 "src/parser.tab.c"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif



/* Copy the second part of user declarations.  */


/* Line 216 of yacc.c.  */
#line 261 "src/parser.tab.c"

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#elif (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
typedef signed char yytype_int8;
#else
typedef short int yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(e) ((void) (e))
#else
# define YYUSE(e) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(n) (n)
#else
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static int
YYID (int i)
#else
static int
YYID (i)
    int i;
#endif
{
  return i;
}
#endif

#if ! defined yyoverflow || YYERROR_VERBOSE

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     ifndef _STDLIB_H
#      define _STDLIB_H 1
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (YYID (0))
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined _STDLIB_H \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef _STDLIB_H
#    define _STDLIB_H 1
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss;
  YYSTYPE yyvs;
  };

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (YYID (0))
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack)					\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack, Stack, yysize);				\
	Stack = &yyptr->Stack;						\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (YYID (0))

#endif

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   155

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  27
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  26
/* YYNRULES -- Number of rules.  */
#define YYNRULES  60
/* YYNRULES -- Number of states.  */
#define YYNSTATES  114

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   281

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint8 yyprhs[] =
{
       0,     0,     3,     5,     8,     9,    11,    13,    15,    17,
      19,    21,    22,    27,    28,    33,    34,    39,    43,    45,
      50,    54,    56,    58,    62,    66,    70,    74,    78,    79,
      80,    89,    92,    93,    94,   101,   102,   113,   115,   116,
     118,   119,   123,   124,   128,   130,   132,   136,   140,   144,
     148,   152,   156,   160,   164,   168,   170,   174,   178,   182,
     186
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int8 yyrhs[] =
{
      28,     0,    -1,    29,    -1,    29,    30,    -1,    -1,    31,
      -1,    36,    -1,    39,    -1,    43,    -1,    45,    -1,    50,
      -1,    -1,     5,    32,    35,    25,    -1,    -1,     6,    33,
      35,    25,    -1,    -1,     7,    34,    35,    25,    -1,    35,
      26,     4,    -1,     4,    -1,     4,    12,    51,    25,    -1,
       4,    12,    51,    -1,     4,    -1,     3,    -1,    38,    17,
      38,    -1,    38,    18,    38,    -1,    38,    19,    38,    -1,
      38,    20,    38,    -1,    21,    38,    22,    -1,    -1,    -1,
       8,    21,    51,    22,    40,    50,    41,    42,    -1,     9,
      50,    -1,    -1,    -1,    10,    21,    52,    22,    44,    50,
      -1,    -1,    11,    21,    47,    25,    48,    25,    49,    22,
      46,    50,    -1,    37,    -1,    -1,    52,    -1,    -1,     4,
      12,    38,    -1,    -1,    23,    29,    24,    -1,     4,    -1,
       3,    -1,    51,    17,    51,    -1,    51,    18,    51,    -1,
      51,    19,    51,    -1,    51,    20,    51,    -1,    51,    15,
      51,    -1,    51,    16,    51,    -1,    51,    13,    51,    -1,
      51,    14,    51,    -1,    21,    51,    22,    -1,    38,    -1,
      38,    15,    38,    -1,    38,    16,    38,    -1,    38,    13,
      38,    -1,    38,    14,    38,    -1,    21,    52,    22,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   119,   119,   127,   134,   140,   141,   142,   143,   144,
     145,   149,   149,   154,   154,   159,   159,   167,   173,   183,
     199,   206,   207,   208,   213,   218,   223,   228,   233,   235,
     232,   253,   260,   269,   268,   288,   287,   314,   315,   319,
     320,   324,   328,   332,   340,   341,   342,   347,   352,   357,
     362,   367,   372,   377,   382,   386,   387,   392,   397,   402,
     407
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "NUMBER", "ID", "INT", "FLOAT", "DOUBLE",
  "IF", "ELSE", "WHILE", "FOR", "ASSIGN", "EQ", "NEQ", "LT", "GT", "PLUS",
  "MINUS", "STAR", "SLASH", "LPAREN", "RPAREN", "LBRACE", "RBRACE",
  "SEMICOLON", "COMMA", "$accept", "program", "stmt_list", "stmt",
  "decl_stmt", "@1", "@2", "@3", "id_list", "assign_stmt", "assign_expr",
  "raw_expr", "if_stmt", "@4", "@5", "if_tail", "while_stmt", "@6",
  "for_stmt", "@7", "for_init", "for_cond", "for_update", "block", "expr",
  "raw_bool_expr", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    27,    28,    29,    29,    30,    30,    30,    30,    30,
      30,    32,    31,    33,    31,    34,    31,    35,    35,    36,
      37,    38,    38,    38,    38,    38,    38,    38,    40,    41,
      39,    42,    42,    44,    43,    46,    45,    47,    47,    48,
      48,    49,    49,    50,    51,    51,    51,    51,    51,    51,
      51,    51,    51,    51,    51,    52,    52,    52,    52,    52,
      52
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     1,     2,     0,     1,     1,     1,     1,     1,
       1,     0,     4,     0,     4,     0,     4,     3,     1,     4,
       3,     1,     1,     3,     3,     3,     3,     3,     0,     0,
       8,     2,     0,     0,     6,     0,    10,     1,     0,     1,
       0,     3,     0,     3,     1,     1,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     1,     3,     3,     3,     3,
       3
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint8 yydefact[] =
{
       4,     0,     2,     1,     0,    11,    13,    15,     0,     0,
       0,     4,     3,     5,     6,     7,     8,     9,    10,     0,
       0,     0,     0,     0,     0,    38,     0,    45,    44,     0,
       0,    18,     0,     0,     0,     0,    22,    21,     0,    55,
       0,     0,    37,     0,    43,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    19,    12,     0,    14,    16,    28,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,    40,    54,    52,    53,    50,    51,    46,    47,
      48,    49,    17,     0,    27,    60,     0,    58,    59,    56,
      57,    23,    24,    25,    26,     0,    20,     0,    39,    29,
       0,    34,    42,    32,     0,     0,     0,    30,     0,    35,
      31,    41,     0,    36
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int8 yydefgoto[] =
{
      -1,     1,     2,    12,    13,    20,    21,    22,    32,    14,
      42,    39,    15,    83,   103,   107,    16,    95,    17,   112,
      43,    97,   105,    18,    30,    40
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -42
static const yytype_int16 yypact[] =
{
     -42,    10,    39,   -42,     7,   -42,   -42,   -42,    20,    32,
      51,   -42,   -42,   -42,   -42,   -42,   -42,   -42,   -42,    48,
      94,    94,    94,    48,    52,   104,    -3,   -42,   -42,    48,
      64,   -42,    -8,    35,    38,    77,   -42,   -42,    52,   107,
      46,   106,   -42,   122,   -42,    87,    48,    48,    48,    48,
      48,    48,    48,    48,   -42,   -42,   142,   -42,   -42,   -42,
      97,   126,    55,    55,    55,    55,    55,    55,    55,    55,
     -42,    48,    52,   -42,   121,   121,    68,    68,     3,     3,
     -42,   -42,   -42,   127,   -42,   -42,    55,   125,   125,   125,
     125,    47,    47,   -42,   -42,   127,   115,   124,   -42,   -42,
      -6,   -42,   147,   143,   141,   132,   127,   -42,    55,   -42,
     -42,   125,   127,   -42
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
     -42,   -42,   144,   -42,   -42,   -42,   -42,   -42,    53,   -42,
     -42,   -38,   -42,   -42,   -42,   -42,   -42,   -42,   -42,   -42,
     -42,   -42,   -42,   -41,   -14,   -32
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -1
static const yytype_uint8 yytable[] =
{
      60,     4,     5,     6,     7,     8,    61,     9,    10,    35,
       3,    66,    67,    68,    69,    45,    84,    55,    56,    19,
      11,    44,    52,    53,    87,    88,    89,    90,    91,    92,
      93,    94,    74,    75,    76,    77,    78,    79,    80,    81,
      98,    23,    99,     4,     5,     6,     7,     8,   100,     9,
      10,    27,    28,    24,   101,    36,    37,    96,    36,    37,
      57,    56,    11,    58,    56,   110,    68,    69,    70,    29,
     111,   113,    25,    38,    33,    34,    86,    46,    47,    48,
      49,    50,    51,    52,    53,    50,    51,    52,    53,    54,
      46,    47,    48,    49,    50,    51,    52,    53,    31,    59,
      46,    47,    48,    49,    50,    51,    52,    53,    41,    73,
      62,    63,    64,    65,    66,    67,    68,    69,    71,    84,
      62,    63,    64,    65,    66,    67,    68,    69,    46,    47,
      48,    49,    50,    51,    52,    53,    48,    49,    50,    51,
      52,    53,    66,    67,    68,    69,    82,    72,    85,   102,
      11,   104,   106,   108,   109,    26
};

static const yytype_uint8 yycheck[] =
{
      38,     4,     5,     6,     7,     8,    38,    10,    11,    23,
       0,    17,    18,    19,    20,    29,    22,    25,    26,    12,
      23,    24,    19,    20,    62,    63,    64,    65,    66,    67,
      68,    69,    46,    47,    48,    49,    50,    51,    52,    53,
      72,    21,    83,     4,     5,     6,     7,     8,    86,    10,
      11,     3,     4,    21,    95,     3,     4,    71,     3,     4,
      25,    26,    23,    25,    26,   106,    19,    20,    22,    21,
     108,   112,    21,    21,    21,    22,    21,    13,    14,    15,
      16,    17,    18,    19,    20,    17,    18,    19,    20,    25,
      13,    14,    15,    16,    17,    18,    19,    20,     4,    22,
      13,    14,    15,    16,    17,    18,    19,    20,     4,    22,
      13,    14,    15,    16,    17,    18,    19,    20,    12,    22,
      13,    14,    15,    16,    17,    18,    19,    20,    13,    14,
      15,    16,    17,    18,    19,    20,    15,    16,    17,    18,
      19,    20,    17,    18,    19,    20,     4,    25,    22,    25,
      23,     4,     9,    12,    22,    11
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,    28,    29,     0,     4,     5,     6,     7,     8,    10,
      11,    23,    30,    31,    36,    39,    43,    45,    50,    12,
      32,    33,    34,    21,    21,    21,    29,     3,     4,    21,
      51,     4,    35,    35,    35,    51,     3,     4,    21,    38,
      52,     4,    37,    47,    24,    51,    13,    14,    15,    16,
      17,    18,    19,    20,    25,    25,    26,    25,    25,    22,
      38,    52,    13,    14,    15,    16,    17,    18,    19,    20,
      22,    12,    25,    22,    51,    51,    51,    51,    51,    51,
      51,    51,     4,    40,    22,    22,    21,    38,    38,    38,
      38,    38,    38,    38,    38,    44,    51,    48,    52,    50,
      38,    50,    25,    41,     4,    49,     9,    42,    12,    22,
      50,    38,    46,    50
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK (1);						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (YYID (N))                                                    \
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (YYID (0))
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
	      (Loc).first_line, (Loc).first_column,	\
	      (Loc).last_line,  (Loc).last_column)
# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (YYID (0))

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)			  \
do {									  \
  if (yydebug)								  \
    {									  \
      YYFPRINTF (stderr, "%s ", Title);					  \
      yy_symbol_print (stderr,						  \
		  Type, Value); \
      YYFPRINTF (stderr, "\n");						  \
    }									  \
} while (YYID (0))


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (!yyvaluep)
    return;
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# else
  YYUSE (yyoutput);
# endif
  switch (yytype)
    {
      default:
	break;
    }
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  yy_symbol_value_print (yyoutput, yytype, yyvaluep);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_stack_print (yytype_int16 *bottom, yytype_int16 *top)
#else
static void
yy_stack_print (bottom, top)
    yytype_int16 *bottom;
    yytype_int16 *top;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (; bottom <= top; ++bottom)
    YYFPRINTF (stderr, " %d", *bottom);
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (YYID (0))


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_reduce_print (YYSTYPE *yyvsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yyrule)
    YYSTYPE *yyvsp;
    int yyrule;
#endif
{
  int yynrhs = yyr2[yyrule];
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
	     yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      fprintf (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr, yyrhs[yyprhs[yyrule] + yyi],
		       &(yyvsp[(yyi + 1) - (yynrhs)])
		       		       );
      fprintf (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, Rule); \
} while (YYID (0))

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static YYSIZE_T
yystrlen (const char *yystr)
#else
static YYSIZE_T
yystrlen (yystr)
    const char *yystr;
#endif
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static char *
yystpcpy (char *yydest, const char *yysrc)
#else
static char *
yystpcpy (yydest, yysrc)
    char *yydest;
    const char *yysrc;
#endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
      char const *yyp = yystr;

      for (;;)
	switch (*++yyp)
	  {
	  case '\'':
	  case ',':
	    goto do_not_strip_quotes;

	  case '\\':
	    if (*++yyp != '\\')
	      goto do_not_strip_quotes;
	    /* Fall through.  */
	  default:
	    if (yyres)
	      yyres[yyn] = *yyp;
	    yyn++;
	    break;

	  case '"':
	    if (yyres)
	      yyres[yyn] = '\0';
	    return yyn;
	  }
    do_not_strip_quotes: ;
    }

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into YYRESULT an error message about the unexpected token
   YYCHAR while in state YYSTATE.  Return the number of bytes copied,
   including the terminating null byte.  If YYRESULT is null, do not
   copy anything; just return the number of bytes that would be
   copied.  As a special case, return 0 if an ordinary "syntax error"
   message will do.  Return YYSIZE_MAXIMUM if overflow occurs during
   size calculation.  */
static YYSIZE_T
yysyntax_error (char *yyresult, int yystate, int yychar)
{
  int yyn = yypact[yystate];

  if (! (YYPACT_NINF < yyn && yyn <= YYLAST))
    return 0;
  else
    {
      int yytype = YYTRANSLATE (yychar);
      YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
      YYSIZE_T yysize = yysize0;
      YYSIZE_T yysize1;
      int yysize_overflow = 0;
      enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
      char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
      int yyx;

# if 0
      /* This is so xgettext sees the translatable formats that are
	 constructed on the fly.  */
      YY_("syntax error, unexpected %s");
      YY_("syntax error, unexpected %s, expecting %s");
      YY_("syntax error, unexpected %s, expecting %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
# endif
      char *yyfmt;
      char const *yyf;
      static char const yyunexpected[] = "syntax error, unexpected %s";
      static char const yyexpecting[] = ", expecting %s";
      static char const yyor[] = " or %s";
      char yyformat[sizeof yyunexpected
		    + sizeof yyexpecting - 1
		    + ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
		       * (sizeof yyor - 1))];
      char const *yyprefix = yyexpecting;

      /* Start YYX at -YYN if negative to avoid negative indexes in
	 YYCHECK.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;

      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yycount = 1;

      yyarg[0] = yytname[yytype];
      yyfmt = yystpcpy (yyformat, yyunexpected);

      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	  {
	    if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
	      {
		yycount = 1;
		yysize = yysize0;
		yyformat[sizeof yyunexpected - 1] = '\0';
		break;
	      }
	    yyarg[yycount++] = yytname[yyx];
	    yysize1 = yysize + yytnamerr (0, yytname[yyx]);
	    yysize_overflow |= (yysize1 < yysize);
	    yysize = yysize1;
	    yyfmt = yystpcpy (yyfmt, yyprefix);
	    yyprefix = yyor;
	  }

      yyf = YY_(yyformat);
      yysize1 = yysize + yystrlen (yyf);
      yysize_overflow |= (yysize1 < yysize);
      yysize = yysize1;

      if (yysize_overflow)
	return YYSIZE_MAXIMUM;

      if (yyresult)
	{
	  /* Avoid sprintf, as that infringes on the user's name space.
	     Don't have undefined behavior even if the translation
	     produced a string with the wrong number of "%s"s.  */
	  char *yyp = yyresult;
	  int yyi = 0;
	  while ((*yyp = *yyf) != '\0')
	    {
	      if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		{
		  yyp += yytnamerr (yyp, yyarg[yyi++]);
		  yyf += 2;
		}
	      else
		{
		  yyp++;
		  yyf++;
		}
	    }
	}
      return yysize;
    }
}
#endif /* YYERROR_VERBOSE */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep)
#else
static void
yydestruct (yymsg, yytype, yyvaluep)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
#endif
{
  YYUSE (yyvaluep);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
	break;
    }
}


/* Prevent warnings from -Wmissing-prototypes.  */

#ifdef YYPARSE_PARAM
#if defined __STDC__ || defined __cplusplus
int yyparse (void *YYPARSE_PARAM);
#else
int yyparse ();
#endif
#else /* ! YYPARSE_PARAM */
#if defined __STDC__ || defined __cplusplus
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */



/* The look-ahead symbol.  */
int yychar;

/* The semantic value of the look-ahead symbol.  */
YYSTYPE yylval;

/* Number of syntax errors so far.  */
int yynerrs;



/*----------.
| yyparse.  |
`----------*/

#ifdef YYPARSE_PARAM
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void *YYPARSE_PARAM)
#else
int
yyparse (YYPARSE_PARAM)
    void *YYPARSE_PARAM;
#endif
#else /* ! YYPARSE_PARAM */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void)
#else
int
yyparse ()

#endif
#endif
{
  
  int yystate;
  int yyn;
  int yyresult;
  /* Number of tokens to shift before error messages enabled.  */
  int yyerrstatus;
  /* Look-ahead token as an internal (translated) token number.  */
  int yytoken = 0;
#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

  /* Three stacks and their tools:
     `yyss': related to states,
     `yyvs': related to semantic values,
     `yyls': related to locations.

     Refer to the stacks thru separate pointers, to allow yyoverflow
     to reallocate them elsewhere.  */

  /* The state stack.  */
  yytype_int16 yyssa[YYINITDEPTH];
  yytype_int16 *yyss = yyssa;
  yytype_int16 *yyssp;

  /* The semantic value stack.  */
  YYSTYPE yyvsa[YYINITDEPTH];
  YYSTYPE *yyvs = yyvsa;
  YYSTYPE *yyvsp;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  YYSIZE_T yystacksize = YYINITDEPTH;

  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;


  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY;		/* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */

  yyssp = yyss;
  yyvsp = yyvs;

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack.  Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	yytype_int16 *yyss1 = yyss;


	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),

		    &yystacksize);

	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	yytype_int16 *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss);
	YYSTACK_RELOCATE (yyvs);

#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;


      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  goto yybackup;

/*-----------.
| yybackup.  |
`-----------*/
yybackup:

  /* Do appropriate processing given the current state.  Read a
     look-ahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to look-ahead token.  */
  yyn = yypact[yystate];
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a look-ahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid look-ahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yyn == 0 || yyn == YYTABLE_NINF)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the look-ahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);

  /* Discard the shifted token unless it is eof.  */
  if (yychar != YYEOF)
    yychar = YYEMPTY;

  yystate = yyn;
  *++yyvsp = yylval;

  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 2:
#line 119 "src/parser.y"
    {
        ast_root = ast_new_node(AST_PROGRAM, NULL);
        if ((yyvsp[(1) - (1)].ast)) ast_add_child(ast_root, (yyvsp[(1) - (1)].ast));
        (yyval.ast) = ast_root;
    ;}
    break;

  case 3:
#line 127 "src/parser.y"
    {
        if (!(yyvsp[(1) - (2)].ast)) {
            (yyvsp[(1) - (2)].ast) = ast_new_node(AST_STMT_LIST, NULL);
        }
        if ((yyvsp[(2) - (2)].ast)) ast_add_child((yyvsp[(1) - (2)].ast), (yyvsp[(2) - (2)].ast));
        (yyval.ast) = (yyvsp[(1) - (2)].ast);
    ;}
    break;

  case 4:
#line 134 "src/parser.y"
    {
        (yyval.ast) = ast_new_node(AST_STMT_LIST, NULL);
    ;}
    break;

  case 5:
#line 140 "src/parser.y"
    { (yyval.ast) = (yyvsp[(1) - (1)].ast); ;}
    break;

  case 6:
#line 141 "src/parser.y"
    { (yyval.ast) = (yyvsp[(1) - (1)].ast); ;}
    break;

  case 7:
#line 142 "src/parser.y"
    { (yyval.ast) = (yyvsp[(1) - (1)].ast); ;}
    break;

  case 8:
#line 143 "src/parser.y"
    { (yyval.ast) = (yyvsp[(1) - (1)].ast); ;}
    break;

  case 9:
#line 144 "src/parser.y"
    { (yyval.ast) = (yyvsp[(1) - (1)].ast); ;}
    break;

  case 10:
#line 145 "src/parser.y"
    { (yyval.ast) = (yyvsp[(1) - (1)].ast); ;}
    break;

  case 11:
#line 149 "src/parser.y"
    { current_decl_type = TYPE_INT; ;}
    break;

  case 12:
#line 149 "src/parser.y"
    {
        ASTNode *decl = ast_new_node(AST_DECL_STMT, NULL);
        ast_add_child(decl, (yyvsp[(3) - (4)].ast));
        (yyval.ast) = decl;
    ;}
    break;

  case 13:
#line 154 "src/parser.y"
    { current_decl_type = TYPE_FLOAT; ;}
    break;

  case 14:
#line 154 "src/parser.y"
    {
        ASTNode *decl = ast_new_node(AST_DECL_STMT, NULL);
        ast_add_child(decl, (yyvsp[(3) - (4)].ast));
        (yyval.ast) = decl;
    ;}
    break;

  case 15:
#line 159 "src/parser.y"
    { current_decl_type = TYPE_DOUBLE; ;}
    break;

  case 16:
#line 159 "src/parser.y"
    {
        ASTNode *decl = ast_new_node(AST_DECL_STMT, NULL);
        ast_add_child(decl, (yyvsp[(3) - (4)].ast));
        (yyval.ast) = decl;
    ;}
    break;

  case 17:
#line 167 "src/parser.y"
    {
        declare_var((yyvsp[(3) - (3)].sval), current_decl_type);
        ASTNode *id = ast_new_node(AST_ID, (yyvsp[(3) - (3)].sval));
        ast_add_child((yyvsp[(1) - (3)].ast), id);
        (yyval.ast) = (yyvsp[(1) - (3)].ast);
    ;}
    break;

  case 18:
#line 173 "src/parser.y"
    {
        declare_var((yyvsp[(1) - (1)].sval), current_decl_type);
        ASTNode *list = ast_new_node(AST_ID_LIST, NULL);
        ASTNode *id = ast_new_node(AST_ID, (yyvsp[(1) - (1)].sval));
        ast_add_child(list, id);
        (yyval.ast) = list;
    ;}
    break;

  case 19:
#line 183 "src/parser.y"
    {
          check_var((yyvsp[(1) - (4)].sval));
          DataType lhs_type = get_var_type((yyvsp[(1) - (4)].sval));
          DataType rhs_type = infer_expr_type((yyvsp[(3) - (4)].sval));
          check_type_compatibility(rhs_type, lhs_type, "assignment");
          tac_emit_assign((yyvsp[(1) - (4)].sval), (yyvsp[(3) - (4)].sval), NULL, NULL);
          ASTNode *assign = ast_new_node(AST_ASSIGN_STMT, NULL);
          ASTNode *id = ast_new_node(AST_ID, (yyvsp[(1) - (4)].sval));
          ASTNode *expr = ast_new_node(AST_EXPR, (yyvsp[(3) - (4)].sval));
          ast_add_child(assign, id);
          ast_add_child(assign, expr);
          (yyval.ast) = assign;
      ;}
    break;

  case 20:
#line 199 "src/parser.y"
    {
          check_var((yyvsp[(1) - (3)].sval));
          (yyval.anode) = make_assign_node((yyvsp[(1) - (3)].sval), (yyvsp[(3) - (3)].sval));
      ;}
    break;

  case 21:
#line 206 "src/parser.y"
    { check_var((yyvsp[(1) - (1)].sval)); (yyval.sval) = (yyvsp[(1) - (1)].sval); ;}
    break;

  case 22:
#line 207 "src/parser.y"
    { (yyval.sval) = (yyvsp[(1) - (1)].sval); ;}
    break;

  case 23:
#line 208 "src/parser.y"
    {
          char *temp = malloc(128);
          snprintf(temp, 128, "%s + %s", (yyvsp[(1) - (3)].sval), (yyvsp[(3) - (3)].sval));
          (yyval.sval) = temp;
      ;}
    break;

  case 24:
#line 213 "src/parser.y"
    {
          char *temp = malloc(128);
          snprintf(temp, 128, "%s - %s", (yyvsp[(1) - (3)].sval), (yyvsp[(3) - (3)].sval));
          (yyval.sval) = temp;
      ;}
    break;

  case 25:
#line 218 "src/parser.y"
    {
          char *temp = malloc(128);
          snprintf(temp, 128, "%s * %s", (yyvsp[(1) - (3)].sval), (yyvsp[(3) - (3)].sval));
          (yyval.sval) = temp;
      ;}
    break;

  case 26:
#line 223 "src/parser.y"
    {
          char *temp = malloc(128);
          snprintf(temp, 128, "%s / %s", (yyvsp[(1) - (3)].sval), (yyvsp[(3) - (3)].sval));
          (yyval.sval) = temp;
      ;}
    break;

  case 27:
#line 228 "src/parser.y"
    { (yyval.sval) = (yyvsp[(2) - (3)].sval); ;}
    break;

  case 28:
#line 233 "src/parser.y"
    { marker_stack[marker_top] = tac_mark(); marker_begin[marker_top] = new_label(); marker_exit[marker_top] = new_label(); marker_top++; ;}
    break;

  case 29:
#line 235 "src/parser.y"
    {
          // Emit if-not-goto for the condition
          emit_if_goto_for_expr((yyvsp[(3) - (6)].sval), marker_begin[marker_top - 1]);
          tac_emit_goto(marker_exit[marker_top - 1]);
          tac_emit_label(marker_begin[marker_top - 1]);
      ;}
    break;

  case 30:
#line 242 "src/parser.y"
    {
          ASTNode *if_node = ast_new_node(AST_IF_STMT, NULL);
          ASTNode *expr = ast_new_node(AST_EXPR, (yyvsp[(3) - (8)].sval));
          ast_add_child(if_node, expr);
          ast_add_child(if_node, (yyvsp[(6) - (8)].ast));
          if ((yyvsp[(8) - (8)].ast)) ast_add_child(if_node, (yyvsp[(8) - (8)].ast));
          (yyval.ast) = if_node;
      ;}
    break;

  case 31:
#line 254 "src/parser.y"
    {
          tac_emit_label(marker_exit[marker_top - 1]);
          marker_top--;
          (yyval.ast) = (yyvsp[(2) - (2)].ast);
      ;}
    break;

  case 32:
#line 260 "src/parser.y"
    {
          tac_emit_label(marker_exit[marker_top - 1]);
          marker_top--;
          (yyval.ast) = NULL;
      ;}
    break;

  case 33:
#line 269 "src/parser.y"
    { marker_begin[marker_top] = new_label(); marker_exit[marker_top] = new_label(); marker_stack[marker_top++] = tac_mark(); ;}
    break;

  case 34:
#line 271 "src/parser.y"
    {
          int loop_marker = marker_stack[--marker_top];
          tac_insert_at(loop_marker, tac_new_label(marker_begin[marker_top]));
          tac_emit_if_not_goto((yyvsp[(3) - (6)].sval), marker_exit[marker_top]);
          tac_emit_goto(marker_begin[marker_top]);
          tac_emit_label(marker_exit[marker_top]);
          
          ASTNode *while_node = ast_new_node(AST_WHILE_STMT, NULL);
          ASTNode *expr = ast_new_node(AST_EXPR, (yyvsp[(3) - (6)].sval));
          ast_add_child(while_node, expr);
          ast_add_child(while_node, (yyvsp[(6) - (6)].ast));
          (yyval.ast) = while_node;
      ;}
    break;

  case 35:
#line 288 "src/parser.y"
    { marker_stack[marker_top++] = tac_mark(); ;}
    break;

  case 36:
#line 290 "src/parser.y"
    {
          int for_body_marker = marker_stack[--marker_top];
          if ((yyvsp[(3) - (10)].anode)) {
              tac_emit_assign((yyvsp[(3) - (10)].anode)->lhs, (yyvsp[(3) - (10)].anode)->rhs, NULL, NULL);
          }
          char *Lbegin = new_label();
          char *Lexit  = new_label();
          tac_insert_at(for_body_marker, tac_new_label(Lbegin));
          if ((yyvsp[(5) - (10)].sval)) {
              tac_emit_if_not_goto((yyvsp[(5) - (10)].sval), Lexit);
          }
          if ((yyvsp[(7) - (10)].anode)) {
              tac_emit_assign((yyvsp[(7) - (10)].anode)->lhs, (yyvsp[(7) - (10)].anode)->rhs, NULL, NULL);
          }
          tac_emit_goto(Lbegin);
          tac_emit_label(Lexit);
          
          ASTNode *for_node = ast_new_node(AST_FOR_STMT, NULL);
          ast_add_child(for_node, (yyvsp[(10) - (10)].ast));
          (yyval.ast) = for_node;
      ;}
    break;

  case 37:
#line 314 "src/parser.y"
    { (yyval.anode) = (yyvsp[(1) - (1)].anode); ;}
    break;

  case 38:
#line 315 "src/parser.y"
    { (yyval.anode) = NULL; ;}
    break;

  case 39:
#line 319 "src/parser.y"
    { (yyval.sval) = (yyvsp[(1) - (1)].sval); ;}
    break;

  case 40:
#line 320 "src/parser.y"
    { (yyval.sval) = NULL; ;}
    break;

  case 41:
#line 324 "src/parser.y"
    {
          check_var((yyvsp[(1) - (3)].sval));
          (yyval.anode) = make_assign_node((yyvsp[(1) - (3)].sval), (yyvsp[(3) - (3)].sval));
      ;}
    break;

  case 42:
#line 328 "src/parser.y"
    { (yyval.anode) = NULL; ;}
    break;

  case 43:
#line 332 "src/parser.y"
    {
        ASTNode *block = ast_new_node(AST_BLOCK, NULL);
        if ((yyvsp[(2) - (3)].ast)) ast_add_child(block, (yyvsp[(2) - (3)].ast));
        (yyval.ast) = block;
    ;}
    break;

  case 44:
#line 340 "src/parser.y"
    { check_var((yyvsp[(1) - (1)].sval)); (yyval.sval) = (yyvsp[(1) - (1)].sval); ;}
    break;

  case 45:
#line 341 "src/parser.y"
    { (yyval.sval) = (yyvsp[(1) - (1)].sval); ;}
    break;

  case 46:
#line 342 "src/parser.y"
    {
          char *temp = new_temp();
          tac_emit_assign(temp, (yyvsp[(1) - (3)].sval), "+", (yyvsp[(3) - (3)].sval));
          (yyval.sval) = temp;
      ;}
    break;

  case 47:
#line 347 "src/parser.y"
    {
          char *temp = new_temp();
          tac_emit_assign(temp, (yyvsp[(1) - (3)].sval), "-", (yyvsp[(3) - (3)].sval));
          (yyval.sval) = temp;
      ;}
    break;

  case 48:
#line 352 "src/parser.y"
    {
          char *temp = new_temp();
          tac_emit_assign(temp, (yyvsp[(1) - (3)].sval), "*", (yyvsp[(3) - (3)].sval));
          (yyval.sval) = temp;
      ;}
    break;

  case 49:
#line 357 "src/parser.y"
    {
          char *temp = new_temp();
          tac_emit_assign(temp, (yyvsp[(1) - (3)].sval), "/", (yyvsp[(3) - (3)].sval));
          (yyval.sval) = temp;
      ;}
    break;

  case 50:
#line 362 "src/parser.y"
    {
          char *temp = new_temp();
          tac_emit_assign(temp, (yyvsp[(1) - (3)].sval), "<", (yyvsp[(3) - (3)].sval));
          (yyval.sval) = temp;
      ;}
    break;

  case 51:
#line 367 "src/parser.y"
    {
          char *temp = new_temp();
          tac_emit_assign(temp, (yyvsp[(1) - (3)].sval), ">", (yyvsp[(3) - (3)].sval));
          (yyval.sval) = temp;
      ;}
    break;

  case 52:
#line 372 "src/parser.y"
    {
          char *temp = new_temp();
          tac_emit_assign(temp, (yyvsp[(1) - (3)].sval), "==", (yyvsp[(3) - (3)].sval));
          (yyval.sval) = temp;
      ;}
    break;

  case 53:
#line 377 "src/parser.y"
    {
          char *temp = new_temp();
          tac_emit_assign(temp, (yyvsp[(1) - (3)].sval), "!=", (yyvsp[(3) - (3)].sval));
          (yyval.sval) = temp;
      ;}
    break;

  case 54:
#line 382 "src/parser.y"
    { (yyval.sval) = (yyvsp[(2) - (3)].sval); ;}
    break;

  case 55:
#line 386 "src/parser.y"
    { (yyval.sval) = (yyvsp[(1) - (1)].sval); ;}
    break;

  case 56:
#line 387 "src/parser.y"
    {
          char *temp = malloc(128);
          snprintf(temp, 128, "(%s < %s)", (yyvsp[(1) - (3)].sval), (yyvsp[(3) - (3)].sval));
          (yyval.sval) = temp;
      ;}
    break;

  case 57:
#line 392 "src/parser.y"
    {
          char *temp = malloc(128);
          snprintf(temp, 128, "(%s > %s)", (yyvsp[(1) - (3)].sval), (yyvsp[(3) - (3)].sval));
          (yyval.sval) = temp;
      ;}
    break;

  case 58:
#line 397 "src/parser.y"
    {
          char *temp = malloc(128);
          snprintf(temp, 128, "(%s == %s)", (yyvsp[(1) - (3)].sval), (yyvsp[(3) - (3)].sval));
          (yyval.sval) = temp;
      ;}
    break;

  case 59:
#line 402 "src/parser.y"
    {
          char *temp = malloc(128);
          snprintf(temp, 128, "(%s != %s)", (yyvsp[(1) - (3)].sval), (yyvsp[(3) - (3)].sval));
          (yyval.sval) = temp;
      ;}
    break;

  case 60:
#line 407 "src/parser.y"
    { (yyval.sval) = (yyvsp[(2) - (3)].sval); ;}
    break;


/* Line 1267 of yacc.c.  */
#line 2028 "src/parser.tab.c"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;


  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
      {
	YYSIZE_T yysize = yysyntax_error (0, yystate, yychar);
	if (yymsg_alloc < yysize && yymsg_alloc < YYSTACK_ALLOC_MAXIMUM)
	  {
	    YYSIZE_T yyalloc = 2 * yysize;
	    if (! (yysize <= yyalloc && yyalloc <= YYSTACK_ALLOC_MAXIMUM))
	      yyalloc = YYSTACK_ALLOC_MAXIMUM;
	    if (yymsg != yymsgbuf)
	      YYSTACK_FREE (yymsg);
	    yymsg = (char *) YYSTACK_ALLOC (yyalloc);
	    if (yymsg)
	      yymsg_alloc = yyalloc;
	    else
	      {
		yymsg = yymsgbuf;
		yymsg_alloc = sizeof yymsgbuf;
	      }
	  }

	if (0 < yysize && yysize <= yymsg_alloc)
	  {
	    (void) yysyntax_error (yymsg, yystate, yychar);
	    yyerror (yymsg);
	  }
	else
	  {
	    yyerror (YY_("syntax error"));
	    if (yysize != 0)
	      goto yyexhaustedlab;
	  }
      }
#endif
    }



  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse look-ahead token after an
	 error, discard it.  */

      if (yychar <= YYEOF)
	{
	  /* Return failure if at end of input.  */
	  if (yychar == YYEOF)
	    YYABORT;
	}
      else
	{
	  yydestruct ("Error: discarding",
		      yytoken, &yylval);
	  yychar = YYEMPTY;
	}
    }

  /* Else will try to reuse look-ahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

  /* Do not reclaim the symbols of the rule which action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
	    {
	      yyn = yytable[yyn];
	      if (0 < yyn)
		break;
	    }
	}

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
	YYABORT;


      yydestruct ("Error: popping",
		  yystos[yystate], yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  *++yyvsp = yylval;


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#ifndef yyoverflow
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEOF && yychar != YYEMPTY)
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  /* Make sure YYID is used.  */
  return YYID (yyresult);
}


#line 410 "src/parser.y"

static const char *reduce_rule_name(int rule) {
    static const char *names[] = {
        "",
        "program : stmt_list",
        "stmt_list : stmt_list stmt",
        "stmt_list :",
        "stmt : decl_stmt",
        "stmt : assign_stmt",
        "stmt : if_stmt",
        "stmt : while_stmt",
        "stmt : for_stmt",
        "stmt : block",
        "decl_stmt : INT id_list SEMICOLON",
        "id_list : id_list COMMA ID",
        "id_list : ID",
        "assign_stmt : ID ASSIGN expr SEMICOLON",
        "assign_expr : ID ASSIGN expr",
        "raw_expr : ID",
        "raw_expr : NUMBER",
        "raw_expr : raw_expr PLUS raw_expr",
        "raw_expr : raw_expr MINUS raw_expr",
        "raw_expr : raw_expr STAR raw_expr",
        "raw_expr : raw_expr SLASH raw_expr",
        "raw_expr : LPAREN raw_expr RPAREN",
        "if_stmt : IF LPAREN expr RPAREN block if_tail",
        "if_tail : ELSE block",
        "if_tail :",
        "while_stmt : WHILE LPAREN raw_bool_expr RPAREN block",
        "for_stmt : FOR LPAREN for_init SEMICOLON for_cond SEMICOLON for_update RPAREN block",
        "for_init : assign_expr",
        "for_init :",
        "for_cond : raw_bool_expr",
        "for_cond :",
        "for_update : ID ASSIGN raw_expr",
        "for_update :",
        "block : LBRACE stmt_list RBRACE",
        "expr : ID",
        "expr : NUMBER",
        "expr : expr PLUS expr",
        "expr : expr MINUS expr",
        "expr : expr STAR expr",
        "expr : expr SLASH expr",
        "expr : expr LT expr",
        "expr : expr GT expr",
        "expr : expr EQ expr",
        "expr : expr NEQ expr",
        "expr : LPAREN expr RPAREN",
        "raw_bool_expr : raw_expr",
        "raw_bool_expr : raw_expr LT raw_expr",
        "raw_bool_expr : raw_expr GT raw_expr",
        "raw_bool_expr : raw_expr EQ raw_expr",
        "raw_bool_expr : raw_expr NEQ raw_expr",
        "raw_bool_expr : LPAREN raw_bool_expr RPAREN"
    };
    if (rule < 1 || rule >= (int)(sizeof(names) / sizeof(names[0]))) {
        return "unknown rule";
    }
    return names[rule];
}


