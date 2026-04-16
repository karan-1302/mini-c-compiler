#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include "types.h"

// Function declarations
int tac_count(void);
const Tac *tac_get(int index);
void tac_optimize(void);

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

static void emit_load_operand(FILE *out, const char *operand, const char *reg) {
    if (is_number(operand)) {
        fprintf(out, "  li %s, %s\n", reg, operand);
    } else {
        fprintf(out, "  lw %s, %s\n", reg, operand);
    }
}

static void emit_store_result(FILE *out, const char *dest, const char *reg) {
    fprintf(out, "  sw %s, %s\n", reg, dest);
}

static void collect_variables(char ***vars, int *count, int *capacity, const char *s) {
    if (!s || is_number(s)) return;
    for (int i = 0; i < *count; i++) {
        if (strcmp((*vars)[i], s) == 0) return;
    }
    if (*count >= *capacity) {
        *capacity = *capacity > 0 ? *capacity * 2 : 16;
        *vars = realloc(*vars, sizeof(char*) * (*capacity));
    }
    (*vars)[(*count)++] = strdup(s);
}

void codegen_generate(void) {
    int var_count = 0;
    int var_capacity = 0;
    char **variables = NULL;
    int label_counter = 0;

    // Collect all variables
    int count = tac_count();
    for (int i = 0; i < count; ++i) {
        const Tac *t = tac_get(i);
        if (t->type == TAC_ASSIGN) {
            collect_variables(&variables, &var_count, &var_capacity, t->dest);
            collect_variables(&variables, &var_count, &var_capacity, t->op1);
            collect_variables(&variables, &var_count, &var_capacity, t->op2);
        } else if (t->type == TAC_IF_GOTO || t->type == TAC_IF_NOT_GOTO) {
            collect_variables(&variables, &var_count, &var_capacity, t->op1);
            collect_variables(&variables, &var_count, &var_capacity, t->op2);
        }
    }

    // Print data section
    printf(".data\n");
    for (int i = 0; i < var_count; ++i) {
        printf("%s: .word 0\n", variables[i]);
    }
    printf("\n.text\n.globl main\nmain:\n");

    // Generate code for each TAC instruction
    for (int i = 0; i < count; ++i) {
        const Tac *t = tac_get(i);
        switch (t->type) {
            case TAC_ASSIGN: {
                if (t->op == NULL) {
                    // Simple assignment: dest = op1
                    emit_load_operand(stdout, t->op1, "$t0");
                    emit_store_result(stdout, t->dest, "$t0");
                } else {
                    // Binary operation: dest = op1 op op2
                    emit_load_operand(stdout, t->op1, "$t0");
                    emit_load_operand(stdout, t->op2, "$t1");
                    
                    if (strcmp(t->op, "+") == 0) {
                        fprintf(stdout, "  add $t2, $t0, $t1\n");
                    } else if (strcmp(t->op, "-") == 0) {
                        fprintf(stdout, "  sub $t2, $t0, $t1\n");
                    } else if (strcmp(t->op, "*") == 0) {
                        fprintf(stdout, "  mul $t2, $t0, $t1\n");
                    } else if (strcmp(t->op, "/") == 0) {
                        fprintf(stdout, "  div $t0, $t1\n");
                        fprintf(stdout, "  mflo $t2\n");
                    } else if (strcmp(t->op, "<") == 0) {
                        fprintf(stdout, "  slt $t2, $t0, $t1\n");
                    } else if (strcmp(t->op, ">") == 0) {
                        fprintf(stdout, "  slt $t2, $t1, $t0\n");
                    } else if (strcmp(t->op, "==") == 0) {
                        char true_label[32];
                        char end_label[32];
                        snprintf(true_label, sizeof(true_label), "CMP_TRUE_%d", label_counter++);
                        snprintf(end_label, sizeof(end_label), "CMP_END_%d", label_counter++);
                        fprintf(stdout, "  sub $t2, $t0, $t1\n");
                        fprintf(stdout, "  beq $t2, $zero, %s\n", true_label);
                        fprintf(stdout, "  li $t2, 0\n");
                        fprintf(stdout, "  j %s\n", end_label);
                        fprintf(stdout, "%s:\n", true_label);
                        fprintf(stdout, "  li $t2, 1\n");
                        fprintf(stdout, "%s:\n", end_label);
                    } else if (strcmp(t->op, "!=") == 0) {
                        char true_label[32];
                        char end_label[32];
                        snprintf(true_label, sizeof(true_label), "CMP_TRUE_%d", label_counter++);
                        snprintf(end_label, sizeof(end_label), "CMP_END_%d", label_counter++);
                        fprintf(stdout, "  sub $t2, $t0, $t1\n");
                        fprintf(stdout, "  bne $t2, $zero, %s\n", true_label);
                        fprintf(stdout, "  li $t2, 0\n");
                        fprintf(stdout, "  j %s\n", end_label);
                        fprintf(stdout, "%s:\n", true_label);
                        fprintf(stdout, "  li $t2, 1\n");
                        fprintf(stdout, "%s:\n", end_label);
                    }
                    emit_store_result(stdout, t->dest, "$t2");
                }
                break;
            }
            case TAC_LABEL:
                printf("%s:\n", t->label ? t->label : "");
                break;
            case TAC_GOTO:
                printf("  j %s\n", t->label ? t->label : "");
                break;
            case TAC_IF_GOTO:
                emit_load_operand(stdout, t->op1, "$t0");
                emit_load_operand(stdout, t->op2, "$t1");
                if (strcmp(t->op, "<") == 0) {
                    fprintf(stdout, "  slt $t2, $t0, $t1\n");
                    fprintf(stdout, "  bne $t2, $zero, %s\n", t->label);
                } else if (strcmp(t->op, ">") == 0) {
                    fprintf(stdout, "  slt $t2, $t1, $t0\n");
                    fprintf(stdout, "  bne $t2, $zero, %s\n", t->label);
                } else if (strcmp(t->op, "==") == 0) {
                    fprintf(stdout, "  beq $t0, $t1, %s\n", t->label);
                } else if (strcmp(t->op, "!=") == 0) {
                    fprintf(stdout, "  bne $t0, $t1, %s\n", t->label);
                }
                break;
            case TAC_IF_NOT_GOTO:
                emit_load_operand(stdout, t->op1, "$t0");
                fprintf(stdout, "  beq $t0, $zero, %s\n", t->label);
                break;
        }
    }

    printf("  li $v0, 10\n  syscall\n");

    for (int i = 0; i < var_count; ++i) {
        free(variables[i]);
    }
    free(variables);
}
