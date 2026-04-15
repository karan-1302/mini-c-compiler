#include "semantic.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef struct Sym {
    char *name;
    struct Sym *next;
} Sym;

static Sym *sym_table = NULL;
static int label_counter = 0;
static int semantic_error_count = 0;

void init_semantic(void) {
    Sym *current = sym_table;
    while (current) {
        Sym *next = current->next;
        free(current->name);
        free(current);
        current = next;
    }
    sym_table = NULL;
    semantic_error_count = 0;
}

void declare_var(const char *name) {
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

void print_symbol_table(void) {
    fprintf(stderr, "  Symbol Table:\n");
    if (sym_table == NULL) {
        fprintf(stderr, "    (empty)\n");
        return;
    }
    Sym *s = sym_table;
    while (s) {
        fprintf(stderr, "    %s : int\n", s->name);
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

