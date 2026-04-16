%{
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

%}

%union {
    char *sval;
    struct AssignExpr *anode;
    ASTNode *ast;
}

%token <sval> NUMBER ID
%token INT FLOAT DOUBLE IF ELSE WHILE FOR
%token ASSIGN EQ NEQ LT GT PLUS MINUS STAR SLASH
%token LPAREN RPAREN LBRACE RBRACE SEMICOLON COMMA

%type <sval> expr raw_expr raw_bool_expr for_cond
%type <anode> assign_expr for_init for_update
%type <ast> program stmt_list stmt decl_stmt id_list assign_stmt if_stmt if_tail while_stmt for_stmt block

%left EQ NEQ
%left LT GT
%left PLUS MINUS
%left STAR SLASH

%%


program
    : stmt_list {
        ast_root = ast_new_node(AST_PROGRAM, NULL);
        if ($1) ast_add_child(ast_root, $1);
        $$ = ast_root;
    }
    ;

stmt_list
    : stmt_list stmt {
        if (!$1) {
            $1 = ast_new_node(AST_STMT_LIST, NULL);
        }
        if ($2) ast_add_child($1, $2);
        $$ = $1;
    }
    | /* empty */ {
        $$ = ast_new_node(AST_STMT_LIST, NULL);
    }
    ;

stmt
    : decl_stmt { $$ = $1; }
    | assign_stmt { $$ = $1; }
    | if_stmt { $$ = $1; }
    | while_stmt { $$ = $1; }
    | for_stmt { $$ = $1; }
    | block { $$ = $1; }
    ;

decl_stmt
    : INT { current_decl_type = TYPE_INT; } id_list SEMICOLON {
        ASTNode *decl = ast_new_node(AST_DECL_STMT, NULL);
        ast_add_child(decl, $3);
        $$ = decl;
    }
    | FLOAT { current_decl_type = TYPE_FLOAT; } id_list SEMICOLON {
        ASTNode *decl = ast_new_node(AST_DECL_STMT, NULL);
        ast_add_child(decl, $3);
        $$ = decl;
    }
    | DOUBLE { current_decl_type = TYPE_DOUBLE; } id_list SEMICOLON {
        ASTNode *decl = ast_new_node(AST_DECL_STMT, NULL);
        ast_add_child(decl, $3);
        $$ = decl;
    }
    ;

id_list
    : id_list COMMA ID {
        declare_var($3, current_decl_type);
        ASTNode *id = ast_new_node(AST_ID, $3);
        ast_add_child($1, id);
        $$ = $1;
    }
    | ID {
        declare_var($1, current_decl_type);
        ASTNode *list = ast_new_node(AST_ID_LIST, NULL);
        ASTNode *id = ast_new_node(AST_ID, $1);
        ast_add_child(list, id);
        $$ = list;
    }
    ;

assign_stmt
    : ID ASSIGN expr SEMICOLON {
          check_var($1);
          DataType lhs_type = get_var_type($1);
          DataType rhs_type = infer_expr_type($3);
          check_type_compatibility(rhs_type, lhs_type, "assignment");
          tac_emit_assign($1, $3, NULL, NULL);
          ASTNode *assign = ast_new_node(AST_ASSIGN_STMT, NULL);
          ASTNode *id = ast_new_node(AST_ID, $1);
          ASTNode *expr = ast_new_node(AST_EXPR, $3);
          ast_add_child(assign, id);
          ast_add_child(assign, expr);
          $$ = assign;
      }
    ;

assign_expr
    : ID ASSIGN expr {
          check_var($1);
          $$ = make_assign_node($1, $3);
      }
    ;

raw_expr
    : ID { check_var($1); $$ = $1; }
    | NUMBER { $$ = $1; }
    | raw_expr PLUS raw_expr {
          char *temp = malloc(128);
          snprintf(temp, 128, "%s + %s", $1, $3);
          $$ = temp;
      }
    | raw_expr MINUS raw_expr {
          char *temp = malloc(128);
          snprintf(temp, 128, "%s - %s", $1, $3);
          $$ = temp;
      }
    | raw_expr STAR raw_expr {
          char *temp = malloc(128);
          snprintf(temp, 128, "%s * %s", $1, $3);
          $$ = temp;
      }
    | raw_expr SLASH raw_expr {
          char *temp = malloc(128);
          snprintf(temp, 128, "%s / %s", $1, $3);
          $$ = temp;
      }
    | LPAREN raw_expr RPAREN { $$ = $2; }
    ;

if_stmt
    : IF LPAREN expr RPAREN
      { marker_stack[marker_top] = tac_mark(); marker_begin[marker_top] = new_label(); marker_exit[marker_top] = new_label(); marker_top++; }
      block
      {
          // Emit if-not-goto for the condition
          emit_if_goto_for_expr($3, marker_begin[marker_top - 1]);
          tac_emit_goto(marker_exit[marker_top - 1]);
          tac_emit_label(marker_begin[marker_top - 1]);
      }
      if_tail
      {
          ASTNode *if_node = ast_new_node(AST_IF_STMT, NULL);
          ASTNode *expr = ast_new_node(AST_EXPR, $3);
          ast_add_child(if_node, expr);
          ast_add_child(if_node, $6);
          if ($8) ast_add_child(if_node, $8);
          $$ = if_node;
      }
    ;

if_tail
    : ELSE block
      {
          tac_emit_label(marker_exit[marker_top - 1]);
          marker_top--;
          $$ = $2;
      }
    | /* empty */
      {
          tac_emit_label(marker_exit[marker_top - 1]);
          marker_top--;
          $$ = NULL;
      }
    ;

while_stmt
    : WHILE LPAREN raw_bool_expr RPAREN
      { marker_begin[marker_top] = new_label(); marker_exit[marker_top] = new_label(); marker_stack[marker_top++] = tac_mark(); }
      block
      {
          int loop_marker = marker_stack[--marker_top];
          tac_insert_at(loop_marker, tac_new_label(marker_begin[marker_top]));
          tac_emit_if_not_goto($3, marker_exit[marker_top]);
          tac_emit_goto(marker_begin[marker_top]);
          tac_emit_label(marker_exit[marker_top]);
          
          ASTNode *while_node = ast_new_node(AST_WHILE_STMT, NULL);
          ASTNode *expr = ast_new_node(AST_EXPR, $3);
          ast_add_child(while_node, expr);
          ast_add_child(while_node, $6);
          $$ = while_node;
      }
    ;

for_stmt
    : FOR LPAREN for_init SEMICOLON for_cond SEMICOLON for_update RPAREN
      { marker_stack[marker_top++] = tac_mark(); }
      block
      {
          int for_body_marker = marker_stack[--marker_top];
          if ($3) {
              tac_emit_assign($3->lhs, $3->rhs, NULL, NULL);
          }
          char *Lbegin = new_label();
          char *Lexit  = new_label();
          tac_insert_at(for_body_marker, tac_new_label(Lbegin));
          if ($5) {
              tac_emit_if_not_goto($5, Lexit);
          }
          if ($7) {
              tac_emit_assign($7->lhs, $7->rhs, NULL, NULL);
          }
          tac_emit_goto(Lbegin);
          tac_emit_label(Lexit);
          
          ASTNode *for_node = ast_new_node(AST_FOR_STMT, NULL);
          ast_add_child(for_node, $10);
          $$ = for_node;
      }
    ;

for_init
    : assign_expr { $$ = $1; }
    | /* empty */ { $$ = NULL; }
    ;

for_cond
    : raw_bool_expr { $$ = $1; }
    | /* empty */ { $$ = NULL; }
    ;

for_update
    : ID ASSIGN raw_expr {
          check_var($1);
          $$ = make_assign_node($1, $3);
      }
    | /* empty */ { $$ = NULL; }
    ;

block
    : LBRACE stmt_list RBRACE {
        ASTNode *block = ast_new_node(AST_BLOCK, NULL);
        if ($2) ast_add_child(block, $2);
        $$ = block;
    }
    ;

expr
    : ID { check_var($1); $$ = $1; }
    | NUMBER { $$ = $1; }
    | expr PLUS expr {
          char *temp = new_temp();
          tac_emit_assign(temp, $1, "+", $3);
          $$ = temp;
      }
    | expr MINUS expr {
          char *temp = new_temp();
          tac_emit_assign(temp, $1, "-", $3);
          $$ = temp;
      }
    | expr STAR expr {
          char *temp = new_temp();
          tac_emit_assign(temp, $1, "*", $3);
          $$ = temp;
      }
    | expr SLASH expr {
          char *temp = new_temp();
          tac_emit_assign(temp, $1, "/", $3);
          $$ = temp;
      }
    | expr LT expr {
          char *temp = new_temp();
          tac_emit_assign(temp, $1, "<", $3);
          $$ = temp;
      }
    | expr GT expr {
          char *temp = new_temp();
          tac_emit_assign(temp, $1, ">", $3);
          $$ = temp;
      }
    | expr EQ expr {
          char *temp = new_temp();
          tac_emit_assign(temp, $1, "==", $3);
          $$ = temp;
      }
    | expr NEQ expr {
          char *temp = new_temp();
          tac_emit_assign(temp, $1, "!=", $3);
          $$ = temp;
      }
    | LPAREN expr RPAREN { $$ = $2; }
    ;

raw_bool_expr
    : raw_expr { $$ = $1; }
    | raw_expr LT raw_expr {
          char *temp = malloc(128);
          snprintf(temp, 128, "(%s < %s)", $1, $3);
          $$ = temp;
      }
    | raw_expr GT raw_expr {
          char *temp = malloc(128);
          snprintf(temp, 128, "(%s > %s)", $1, $3);
          $$ = temp;
      }
    | raw_expr EQ raw_expr {
          char *temp = malloc(128);
          snprintf(temp, 128, "(%s == %s)", $1, $3);
          $$ = temp;
      }
    | raw_expr NEQ raw_expr {
          char *temp = malloc(128);
          snprintf(temp, 128, "(%s != %s)", $1, $3);
          $$ = temp;
      }
    | LPAREN raw_bool_expr RPAREN { $$ = $2; }
    ;

%%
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

