#include "tac.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>

static Tac **tac_list = NULL;
static int tac_count_value = 0;
static int tac_capacity = 0;

static char *dupstr(const char *s) {
    if (!s) return NULL;
    return strdup(s);
}

static void ensure_capacity(int minCapacity) {
    if (tac_capacity >= minCapacity) return;
    int new_capacity = tac_capacity > 0 ? tac_capacity * 2 : 16;
    while (new_capacity < minCapacity) new_capacity *= 2;
    tac_list = realloc(tac_list, sizeof(Tac*) * new_capacity);
    tac_capacity = new_capacity;
}

void tac_init(void) {
    for (int i = 0; i < tac_count_value; ++i) {
        free(tac_list[i]->dest);
        free(tac_list[i]->op1);
        free(tac_list[i]->op);
        free(tac_list[i]->op2);
        free(tac_list[i]->label);
        free(tac_list[i]);
    }
    free(tac_list);
    tac_list = NULL;
    tac_count_value = 0;
    tac_capacity = 0;
}

int tac_mark(void) {
    return tac_count_value;
}

void tac_insert_at(int index, Tac *node) {
    if (index < 0) index = 0;
    if (index > tac_count_value) index = tac_count_value;
    ensure_capacity(tac_count_value + 1);
    for (int i = tac_count_value; i > index; --i) {
        tac_list[i] = tac_list[i - 1];
    }
    tac_list[index] = node;
    tac_count_value++;
}

static Tac *tac_new(TACType type, const char *dest, const char *op1, 
                    const char *op, const char *op2, const char *label) {
    Tac *node = (Tac*)malloc(sizeof(Tac));
    node->type = type;
    node->dest = dupstr(dest);
    node->op1 = dupstr(op1);
    node->op = dupstr(op);
    node->op2 = dupstr(op2);
    node->label = dupstr(label);
    return node;
}

// ASSIGN: dest = op1 op op2
// If op is NULL, it's a simple assignment: dest = op1
Tac *tac_new_assign(const char *dest, const char *op1, const char *op, const char *op2) {
    return tac_new(TAC_ASSIGN, dest, op1, op, op2, NULL);
}

void tac_emit_assign(const char *dest, const char *op1, const char *op, const char *op2) {
    tac_insert_at(tac_count_value, tac_new_assign(dest, op1, op, op2));
}

Tac *tac_new_label(const char *label) {
    return tac_new(TAC_LABEL, NULL, NULL, NULL, NULL, label);
}

void tac_emit_label(const char *label) {
    tac_insert_at(tac_count_value, tac_new_label(label));
}

Tac *tac_new_goto(const char *label) {
    return tac_new(TAC_GOTO, NULL, NULL, NULL, NULL, label);
}

void tac_emit_goto(const char *label) {
    tac_insert_at(tac_count_value, tac_new_goto(label));
}

// Direct if-goto: if op1 op op2 goto label
Tac *tac_new_if_goto(const char *op1, const char *op, const char *op2, const char *label) {
    return tac_new(TAC_IF_GOTO, NULL, op1, op, op2, label);
}

void tac_emit_if_goto(const char *op1, const char *op, const char *op2, const char *label) {
    tac_insert_at(tac_count_value, tac_new_if_goto(op1, op, op2, label));
}

// if not condition goto label
Tac *tac_new_if_not_goto(const char *cond, const char *label) {
    return tac_new(TAC_IF_NOT_GOTO, NULL, cond, NULL, NULL, label);
}

void tac_emit_if_not_goto(const char *cond, const char *label) {
    tac_insert_at(tac_count_value, tac_new_if_not_goto(cond, label));
}

void tac_dump(void) {
    int line_counter = 100;
    for (int i = 0; i < tac_count_value; ++i) {
        Tac *t = tac_list[i];
        switch (t->type) {
            case TAC_ASSIGN:
                if (t->op == NULL) {
                    // Simple assignment: dest = op1
                    printf("%d: %s = %s\n", line_counter++, 
                           t->dest ? t->dest : "?", 
                           t->op1 ? t->op1 : "?");
                } else {
                    // Binary operation: dest = op1 op op2
                    printf("%d: %s = %s %s %s\n", line_counter++,
                           t->dest ? t->dest : "?",
                           t->op1 ? t->op1 : "?",
                           t->op ? t->op : "?",
                           t->op2 ? t->op2 : "?");
                }
                break;
            case TAC_LABEL:
                printf("%d: %s:\n", line_counter++, t->label ? t->label : "");
                break;
            case TAC_GOTO:
                printf("%d: goto %s\n", line_counter++, t->label ? t->label : "");
                break;
            case TAC_IF_GOTO:
                // Direct if-goto: if op1 op op2 goto label
                printf("%d: if %s %s %s goto %s\n", line_counter++,
                       t->op1 ? t->op1 : "?",
                       t->op ? t->op : "?",
                       t->op2 ? t->op2 : "?",
                       t->label ? t->label : "");
                break;
            case TAC_IF_NOT_GOTO:
                printf("%d: if not %s goto %s\n", line_counter++,
                       t->op1 ? t->op1 : "?",
                       t->label ? t->label : "");
                break;
        }
    }
}

int tac_count(void) {
    return tac_count_value;
}

const Tac *tac_get(int index) {
    if (index < 0 || index >= tac_count_value) return NULL;
    return tac_list[index];
}

void tac_replace_assign(int index, const char *dest, const char *op1, const char *op, const char *op2) {
    if (index < 0 || index >= tac_count_value) return;
    Tac *node = tac_list[index];
    if (node->type != TAC_ASSIGN) return;
    free(node->dest);
    free(node->op1);
    free(node->op);
    free(node->op2);
    node->dest = dupstr(dest);
    node->op1 = dupstr(op1);
    node->op = dupstr(op);
    node->op2 = dupstr(op2);
}

void tac_delete(int index) {
    if (index < 0 || index >= tac_count_value) return;
    free(tac_list[index]->dest);
    free(tac_list[index]->op1);
    free(tac_list[index]->op);
    free(tac_list[index]->op2);
    free(tac_list[index]->label);
    free(tac_list[index]);
    for (int i = index; i < tac_count_value - 1; ++i) {
        tac_list[i] = tac_list[i + 1];
    }
    tac_count_value--;
}

// Optimization: Constant Propagation and Common Subexpression Elimination
void tac_optimize(void) {
    // Simple constant propagation and CSE
    // Track known constant values
    typedef struct {
        char *var;
        char *value;
    } ConstValue;
    
    ConstValue *constants = (ConstValue*)malloc(sizeof(ConstValue) * 100);
    int const_count = 0;
    
    // First pass: identify constants
    for (int i = 0; i < tac_count_value; ++i) {
        Tac *t = tac_list[i];
        if (t->type == TAC_ASSIGN && t->op == NULL) {
            // Check if op1 is a constant (all digits)
            int is_const = 1;
            if (t->op1) {
                for (int j = 0; t->op1[j]; j++) {
                    if (!isdigit(t->op1[j]) && t->op1[j] != '.') {
                        is_const = 0;
                        break;
                    }
                }
                if (is_const) {
                    // Store this constant
                    constants[const_count].var = strdup(t->dest);
                    constants[const_count].value = strdup(t->op1);
                    const_count++;
                }
            }
        }
    }
    
    // Second pass: replace uses of constants
    for (int i = 0; i < tac_count_value; ++i) {
        Tac *t = tac_list[i];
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
    
    // Clean up
    for (int i = 0; i < const_count; i++) {
        free(constants[i].var);
        free(constants[i].value);
    }
    free(constants);
}
