#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "types.h"

// Function declarations
ASTNode *ast_new_node(ASTNodeType type, const char *value);
void ast_add_child(ASTNode *parent, ASTNode *child);
void ast_print(ASTNode *node, int depth, int is_last);
void ast_free(ASTNode *node);

ASTNode *ast_new_node(ASTNodeType type, const char *value) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = type;
    node->value = value ? strdup(value) : NULL;
    node->children = (ASTNode**)malloc(sizeof(ASTNode*) * 10);
    node->num_children = 0;
    node->capacity = 10;
    return node;
}

void ast_add_child(ASTNode *parent, ASTNode *child) {
    if (!parent || !child) return;
    if (parent->num_children >= parent->capacity) {
        parent->capacity *= 2;
        parent->children = (ASTNode**)realloc(parent->children, sizeof(ASTNode*) * parent->capacity);
    }
    parent->children[parent->num_children++] = child;
}

static const char *ast_type_name(ASTNodeType type) {
    switch (type) {
        case AST_PROGRAM: return "program";
        case AST_STMT_LIST: return "stmt_list";
        case AST_DECL_STMT: return "decl_stmt";
        case AST_ASSIGN_STMT: return "assign_stmt";
        case AST_IF_STMT: return "if_stmt";
        case AST_WHILE_STMT: return "while_stmt";
        case AST_FOR_STMT: return "for_stmt";
        case AST_BLOCK: return "block";
        case AST_EXPR: return "expr";
        case AST_ID_LIST: return "id_list";
        case AST_ID: return "ID";
        case AST_NUMBER: return "NUMBER";
        case AST_BINOP: return "binop";
        case AST_UNOP: return "unop";
        default: return "unknown";
    }
}

void ast_print(ASTNode *node, int depth, int is_last) {
    if (!node) return;
    
    // Print indentation
    for (int i = 0; i < depth; i++) {
        if (i == depth - 1) {
            fprintf(stderr, is_last ? "└── " : "├── ");
        } else {
            fprintf(stderr, "│   ");
        }
    }
    
    // Print node
    if (node->type == AST_ID) {
        fprintf(stderr, "ID: %s\n", node->value);
    } else if (node->type == AST_NUMBER) {
        fprintf(stderr, "NUMBER(%s)\n", node->value);
    } else if (node->type == AST_BINOP) {
        fprintf(stderr, "expr → expr %s expr\n", node->value);
    } else {
        fprintf(stderr, "%s\n", ast_type_name(node->type));
    }
    
    // Print children
    for (int i = 0; i < node->num_children; i++) {
        ast_print(node->children[i], depth + 1, i == node->num_children - 1);
    }
}

void ast_free(ASTNode *node) {
    if (!node) return;
    for (int i = 0; i < node->num_children; i++) {
        ast_free(node->children[i]);
    }
    free(node->children);
    free(node->value);
    free(node);
}
