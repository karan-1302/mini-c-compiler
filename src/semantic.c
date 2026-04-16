#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include "types.h"

// Symbol table structure with type information
typedef struct Sym {
    char *name;
    DataType type;
    struct Sym *next;
} Sym;

// Type checking issue structure
typedef struct TypeIssue {
    char *message;
    struct TypeIssue *next;
} TypeIssue;

// Function declarations
void init_semantic(void);
void declare_var(const char *name, DataType type);
void check_var(const char *name);
DataType get_var_type(const char *name);
char *new_label(void);
void print_symbol_table(void);
int has_semantic_errors(void);
void check_type_compatibility(DataType type1, DataType type2, const char *context);
void report_type_issues(void);

static Sym *sym_table = NULL;
static int label_counter = 0;
static int semantic_error_count = 0;
static TypeIssue *type_issues = NULL;

// Helper function to convert DataType to string
static const char *type_to_string(DataType type) {
    switch (type) {
        case TYPE_INT: return "int";
        case TYPE_FLOAT: return "float";
        case TYPE_DOUBLE: return "double";
        case TYPE_UNKNOWN: return "unknown";
        default: return "unknown";
    }
}

void init_semantic(void) {
    Sym *current = sym_table;
    while (current) {
        Sym *next = current->next;
        free(current->name);
        free(current);
        current = next;
    }
    sym_table = NULL;
    
    // Clear type issues
    TypeIssue *issue = type_issues;
    while (issue) {
        TypeIssue *next = issue->next;
        free(issue->message);
        free(issue);
        issue = next;
    }
    type_issues = NULL;
    
    semantic_error_count = 0;
}

void declare_var(const char *name, DataType type) {
    Sym *s = sym_table;
    while (s) {
        if (strcmp(s->name, name) == 0) {
            fprintf(stderr, "  ERROR: '%s' already declared\n", name);
            semantic_error_count++;
            return;
        }
        s = s->next;
    }
    s = (Sym*)malloc(sizeof(Sym));
    s->name = strdup(name);
    s->type = type;
    s->next = sym_table;
    sym_table = s;
}

void check_var(const char *name) {
    Sym *s = sym_table;
    while (s) {
        if (strcmp(s->name, name) == 0) return;
        s = s->next;
    }
    fprintf(stderr, "  ERROR: '%s' undeclared\n", name);
    semantic_error_count++;
}

DataType get_var_type(const char *name) {
    Sym *s = sym_table;
    while (s) {
        if (strcmp(s->name, name) == 0) {
            return s->type;
        }
        s = s->next;
    }
    return TYPE_UNKNOWN;
}

void check_type_compatibility(DataType type1, DataType type2, const char *context) {
    // Allow implicit conversions from int to float/double
    // Allow implicit conversions from float to double
    // Disallow conversions from float/double to int (potential data loss)
    
    if (type1 == type2) {
        return; // Same type, always compatible
    }
    
    // Allow int -> float, int -> double, float -> double
    if ((type1 == TYPE_INT && (type2 == TYPE_FLOAT || type2 == TYPE_DOUBLE)) ||
        (type1 == TYPE_FLOAT && type2 == TYPE_DOUBLE)) {
        return; // Implicit conversion allowed
    }
    
    // Disallow float/double -> int (potential data loss)
    if ((type1 == TYPE_FLOAT || type1 == TYPE_DOUBLE) && type2 == TYPE_INT) {
        char buf[256];
        snprintf(buf, sizeof(buf), "  WARNING: %s - implicit conversion from %s to %s may lose precision",
                context, type_to_string(type1), type_to_string(type2));
        
        // Add to type issues list
        TypeIssue *issue = (TypeIssue*)malloc(sizeof(TypeIssue));
        issue->message = strdup(buf);
        issue->next = type_issues;
        type_issues = issue;
        return;
    }
    
    // Disallow double -> float (potential data loss)
    if (type1 == TYPE_DOUBLE && type2 == TYPE_FLOAT) {
        char buf[256];
        snprintf(buf, sizeof(buf), "  WARNING: %s - implicit conversion from %s to %s may lose precision",
                context, type_to_string(type1), type_to_string(type2));
        
        // Add to type issues list
        TypeIssue *issue = (TypeIssue*)malloc(sizeof(TypeIssue));
        issue->message = strdup(buf);
        issue->next = type_issues;
        type_issues = issue;
        return;
    }
    
    // Unknown type compatibility
    if (type1 == TYPE_UNKNOWN || type2 == TYPE_UNKNOWN) {
        return;
    }
}

void print_symbol_table(void) {
    fprintf(stderr, "  Symbol Table:\n");
    if (sym_table == NULL) {
        fprintf(stderr, "    (empty)\n");
        return;
    }
    Sym *s = sym_table;
    while (s) {
        fprintf(stderr, "    %s : %s\n", s->name, type_to_string(s->type));
        s = s->next;
    }
}

int has_semantic_errors(void) {
    return semantic_error_count > 0;
}

char *new_label(void) {
    char buf[32];
    snprintf(buf, sizeof(buf), "L%d", label_counter++);
    return strdup(buf);
}

// Infer the type of an expression
DataType infer_expr_type(const char *expr_str) {
    if (!expr_str) return TYPE_UNKNOWN;
    
    // Check if it's a variable
    DataType var_type = get_var_type(expr_str);
    if (var_type != TYPE_UNKNOWN) {
        return var_type;
    }
    
    // Check if it's a number (integer or float)
    int has_dot = 0;
    int is_number = 1;
    
    if (*expr_str == '+' || *expr_str == '-') expr_str++;
    
    for (int i = 0; expr_str[i]; i++) {
        if (expr_str[i] == '.') {
            if (has_dot) {
                is_number = 0;
                break;
            }
            has_dot = 1;
        } else if (!isdigit((unsigned char)expr_str[i])) {
            is_number = 0;
            break;
        }
    }
    
    if (is_number) {
        return has_dot ? TYPE_FLOAT : TYPE_INT;
    }
    
    // For complex expressions (with operators), assume int for now
    // In a real compiler, we'd recursively analyze the expression tree
    return TYPE_INT;
}

// Report all collected type issues
void report_type_issues(void) {
    TypeIssue *issue = type_issues;
    while (issue) {
        fprintf(stderr, "%s\n", issue->message);
        issue = issue->next;
    }
}
