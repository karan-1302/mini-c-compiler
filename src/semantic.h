#ifndef SEMANTIC_H
#define SEMANTIC_H

#include "ast.h"

void init_semantic(void);
void declare_var(const char *name);
void check_var(const char *name);
char *new_label(void);
void print_symbol_table(void);
int has_semantic_errors(void);

#endif // SEMANTIC_H
