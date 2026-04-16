#ifndef TYPES_H
#define TYPES_H

// Data types
typedef enum {
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_DOUBLE,
    TYPE_UNKNOWN
} DataType;

// AST Node types
typedef enum {
    AST_PROGRAM,
    AST_STMT_LIST,
    AST_DECL_STMT,
    AST_ASSIGN_STMT,
    AST_IF_STMT,
    AST_WHILE_STMT,
    AST_FOR_STMT,
    AST_BLOCK,
    AST_EXPR,
    AST_ID_LIST,
    AST_ID,
    AST_NUMBER,
    AST_BINOP,
    AST_UNOP
} ASTNodeType;

typedef struct ASTNode {
    ASTNodeType type;
    char *value;
    struct ASTNode **children;
    int num_children;
    int capacity;
} ASTNode;

// TAC types and structures
typedef enum {
    TAC_ASSIGN,
    TAC_LABEL,
    TAC_GOTO,
    TAC_IF_GOTO,      // Direct if-goto (no boolean temp)
    TAC_IF_NOT_GOTO   // if not condition goto label
} TACType;

typedef struct Tac {
    TACType type;
    char *dest;        // For ASSIGN: destination variable
    char *op1;         // For ASSIGN: left operand or condition
    char *op;          // For ASSIGN: operator (+, -, *, /, <, >, ==, !=, etc.)
    char *op2;         // For ASSIGN: right operand
    char *label;       // For LABEL, GOTO, IF_GOTO, IF_NOT_GOTO
} Tac;

#endif // TYPES_H
