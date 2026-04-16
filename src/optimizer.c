#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include "types.h"

// Forward declarations for TAC accessor functions
int tac_get_count(void);
Tac *tac_get_mutable(int index);

// Helper function to check if a string is a number
static int is_number(const char *s) {
    if (!s || *s == '\0') return 0;
    if (*s == '+' || *s == '-') s++;
    if (!*s) return 0;
    while (*s) {
        if (!isdigit((unsigned char)*s)) return 0;
        s++;
    }
    return 1;
}

// Helper function to create a normalized expression string for comparison
static char *normalize_expr(const char *op1, const char *op, const char *op2) {
    if (!op) {
        // Simple assignment
        return strdup(op1 ? op1 : "");
    }
    
    // For commutative operators, normalize operand order
    int is_commutative = (strcmp(op, "+") == 0 || strcmp(op, "*") == 0);
    
    if (is_commutative && op1 && op2) {
        // Compare operands lexicographically to normalize order
        if (strcmp(op1, op2) > 0) {
            // Swap operands for commutative operators
            char buf[256];
            snprintf(buf, sizeof(buf), "%s %s %s", op2, op, op1);
            return strdup(buf);
        }
    }
    
    char buf[256];
    snprintf(buf, sizeof(buf), "%s %s %s", op1 ? op1 : "", op ? op : "", op2 ? op2 : "");
    return strdup(buf);
}

// Optimization: Constant Propagation and Common Subexpression Elimination
void tac_optimize(void) {
    // Track known constant values
    typedef struct {
        char *var;
        char *value;
    } ConstValue;
    
    // Track common sub-expressions
    typedef struct {
        char *expr;        // Normalized expression
        char *result_var;  // Variable holding the result
    } CSEEntry;
    
    ConstValue *constants = (ConstValue*)malloc(sizeof(ConstValue) * 100);
    int const_count = 0;
    
    CSEEntry *cse_table = (CSEEntry*)malloc(sizeof(CSEEntry) * 100);
    int cse_count = 0;
    
    int tac_count = tac_get_count();
    
    // ===== PASS 1: Identify constants =====
    for (int i = 0; i < tac_count; ++i) {
        Tac *t = tac_get_mutable(i);
        if (t->type == TAC_ASSIGN && t->op == NULL) {
            // Check if op1 is a constant (all digits)
            if (t->op1 && is_number(t->op1)) {
                // Store this constant
                constants[const_count].var = strdup(t->dest);
                constants[const_count].value = strdup(t->op1);
                const_count++;
            }
        }
    }
    
    // ===== PASS 2: Constant Propagation =====
    for (int i = 0; i < tac_count; ++i) {
        Tac *t = tac_get_mutable(i);
        if (t->type == TAC_ASSIGN && t->op != NULL) {
            // Check if operands are known constants
            for (int j = 0; j < const_count; j++) {
                if (t->op1 && strcmp(t->op1, constants[j].var) == 0) {
                    free(t->op1);
                    t->op1 = strdup(constants[j].value);
                }
                if (t->op2 && strcmp(t->op2, constants[j].var) == 0) {
                    free(t->op2);
                    t->op2 = strdup(constants[j].value);
                }
            }
        }
    }
    
    // ===== PASS 3: Common Sub-Expression Elimination =====
    for (int i = 0; i < tac_count; ++i) {
        Tac *t = tac_get_mutable(i);
        
        if (t->type == TAC_ASSIGN && t->op != NULL) {
            // Create normalized expression
            char *normalized = normalize_expr(t->op1, t->op, t->op2);
            
            // Check if we've seen this expression before
            int found = 0;
            for (int j = 0; j < cse_count; j++) {
                if (strcmp(cse_table[j].expr, normalized) == 0) {
                    // Found a common sub-expression!
                    // Replace current assignment with assignment from previous result
                    free(t->op1);
                    free(t->op);
                    free(t->op2);
                    t->op1 = strdup(cse_table[j].result_var);
                    t->op = NULL;
                    t->op2 = NULL;
                    found = 1;
                    break;
                }
            }
            
            // If not found, add to CSE table
            if (!found && cse_count < 100) {
                cse_table[cse_count].expr = normalized;
                cse_table[cse_count].result_var = strdup(t->dest);
                cse_count++;
            } else if (found) {
                free(normalized);
            }
        }
    }
    
    // ===== PASS 4: Dead Code Elimination (remove unused temporaries) =====
    // Track which variables are used
    typedef struct {
        char *var;
        int used;
    } VarUsage;
    
    VarUsage *var_usage = (VarUsage*)malloc(sizeof(VarUsage) * 100);
    int var_count = 0;
    
    // Mark all variables that are used as operands
    for (int i = 0; i < tac_count; ++i) {
        Tac *t = tac_get_mutable(i);
        
        if (t->type == TAC_ASSIGN) {
            if (t->op1) {
                // Check if this variable is already in usage table
                int found = 0;
                for (int j = 0; j < var_count; j++) {
                    if (strcmp(var_usage[j].var, t->op1) == 0) {
                        var_usage[j].used = 1;
                        found = 1;
                        break;
                    }
                }
                if (!found && var_count < 100) {
                    var_usage[var_count].var = strdup(t->op1);
                    var_usage[var_count].used = 1;
                    var_count++;
                }
            }
            if (t->op2) {
                int found = 0;
                for (int j = 0; j < var_count; j++) {
                    if (strcmp(var_usage[j].var, t->op2) == 0) {
                        var_usage[j].used = 1;
                        found = 1;
                        break;
                    }
                }
                if (!found && var_count < 100) {
                    var_usage[var_count].var = strdup(t->op2);
                    var_usage[var_count].used = 1;
                    var_count++;
                }
            }
        }
    }
    
    // Clean up
    for (int i = 0; i < const_count; i++) {
        free(constants[i].var);
        free(constants[i].value);
    }
    free(constants);
    
    for (int i = 0; i < cse_count; i++) {
        free(cse_table[i].expr);
        free(cse_table[i].result_var);
    }
    free(cse_table);
    
    for (int i = 0; i < var_count; i++) {
        free(var_usage[i].var);
    }
    free(var_usage);
}
