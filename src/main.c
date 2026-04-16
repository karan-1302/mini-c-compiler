#include <stdio.h>
#include <stdlib.h>
#include "types.h"
#include "parser.tab.h"

// Function declarations from ast.c
void ast_print(ASTNode *node, int depth, int is_last);

// Function declarations from semantic.c
void init_semantic(void);
void print_symbol_table(void);
int has_semantic_errors(void);
void report_type_issues(void);

// Function declarations from tac.c
void tac_init(void);
void tac_dump(void);
int tac_count(void);

// Function declarations from optimizer.c
void tac_optimize(void);

// Function declarations from codegen.c
void codegen_generate(void);

extern int yylex(void);
extern FILE *yyin;
extern char *yytext;
void yyrestart(FILE *);
extern int yyparse(void);
int yydebug = 0;

// Global flags to prevent duplicate printing
static int phase2_printed = 0;
static int phase3_printed = 0;

static const char *token_name(int token) {
    switch (token) {
        case NUMBER: return "NUMBER";
        case ID: return "ID";
        case INT: return "INT";
        case IF: return "IF";
        case ELSE: return "ELSE";
        case WHILE: return "WHILE";
        case FOR: return "FOR";
        case ASSIGN: return "ASSIGN";
        case EQ: return "EQ";
        case NEQ: return "NEQ";
        case LT: return "LT";
        case GT: return "GT";
        case PLUS: return "PLUS";
        case MINUS: return "MINUS";
        case STAR: return "STAR";
        case SLASH: return "SLASH";
        case LPAREN: return "LPAREN";
        case RPAREN: return "RPAREN";
        case LBRACE: return "LBRACE";
        case RBRACE: return "RBRACE";
        case SEMICOLON: return "SEMICOLON";
        case COMMA: return "COMMA";
        default: return "UNKNOWN";
    }
}

// Print ASCII parse tree
void print_parse_tree_header(void) {
    extern ASTNode *ast_root;
    fprintf(stderr, "\n[Phase 2] Syntax Analysis: parsing...\n");
    fprintf(stderr, "  Parse Tree:\n");
    if (ast_root) {
        ast_print(ast_root, 0, 1);
    }
}

void print_semantic_header(void) {
    fprintf(stderr, "\n[Phase 3] Semantic Analysis: checking...\n\n");
}

int main(int argc, char **argv) {
    const char *input = NULL;
    if (argc > 1) {
        input = argv[1];
    } else {
        fprintf(stderr, "Usage: %s <source.toyc>\n", argv[0]);
        return 1;
    }

    yyin = fopen(input, "r");
    if (!yyin) {
        perror("fopen");
        return 1;
    }

    fprintf(stderr, "\n[Phase 1] Lexical Analysis: tokenizing...\n\n");
    int token;
    while ((token = yylex()) != 0) {
        // Tokenize but don't print individual tokens
    }
    fclose(yyin);

    yyin = fopen(input, "r");
    if (!yyin) {
        perror("fopen");
        return 1;
    }
    yyrestart(yyin);

    yydebug = 0;
    init_semantic();
    tac_init();
    int parse_result = yyparse();

    if (parse_result != 0) {
        fprintf(stderr, "\nParsing failed with status %d\n", parse_result);
        return parse_result;
    }

    // Print Phase 2 and 3 headers with results
    print_parse_tree_header();
    fprintf(stderr, "\n[Phase 2] Syntax Analysis: completed\n\n");
    print_semantic_header();
    print_symbol_table();
    report_type_issues();
    
    if (has_semantic_errors()) {
        fprintf(stderr, "  Semantic analysis FAILED\n");
        return 1;
    } else {
        fprintf(stderr, "  Semantic analysis PASSED\n");
    }

    printf("\n[Phase 4] Intermediate Code (TAC):\n");
    printf("--- Before Optimization ---\n");
    tac_dump();

    printf("\n[Phase 5] Optimization:\n");
    // printf("--- Constant Propagation & CSE Pass ---\n");
    tac_optimize();
    // printf("--- After Optimization ---\n");
    tac_dump();

    printf("\n[Phase 6] Code Generation:\n");
    codegen_generate();

    fclose(yyin);
    return 0;
}
