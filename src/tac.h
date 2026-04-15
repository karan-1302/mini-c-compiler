#ifndef TAC_H
#define TAC_H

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

void tac_init(void);
int tac_mark(void);
void tac_insert_at(int index, Tac *node);

// Emit functions
Tac *tac_new_assign(const char *dest, const char *op1, const char *op, const char *op2);
void tac_emit_assign(const char *dest, const char *op1, const char *op, const char *op2);

Tac *tac_new_label(const char *label);
void tac_emit_label(const char *label);

Tac *tac_new_goto(const char *label);
void tac_emit_goto(const char *label);

Tac *tac_new_if_goto(const char *op1, const char *op, const char *op2, const char *label);
void tac_emit_if_goto(const char *op1, const char *op, const char *op2, const char *label);

Tac *tac_new_if_not_goto(const char *cond, const char *label);
void tac_emit_if_not_goto(const char *cond, const char *label);

void tac_dump(void);
void tac_optimize(void);
int tac_count(void);
const Tac *tac_get(int index);
void tac_replace_assign(int index, const char *dest, const char *op1, const char *op, const char *op2);
void tac_delete(int index);

#endif // TAC_H
