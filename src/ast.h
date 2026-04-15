#ifndef AST_H
#define AST_H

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

ASTNode *ast_new_node(ASTNodeType type, const char *value);
void ast_add_child(ASTNode *parent, ASTNode *child);
void ast_print(ASTNode *node, int depth, int is_last);
void ast_free(ASTNode *node);

#endif // AST_H
