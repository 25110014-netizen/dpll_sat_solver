#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VARS 1000
#define MAX_CLAUSES 5000
#define MAX_LITERALS_PER_CLAUSE 100

typedef struct {
    int num_vars;
    int num_clauses;
    int clauses[MAX_CLAUSES][MAX_LITERALS_PER_CLAUSE];
    int clause_len[MAX_CLAUSES];
    int assignment[MAX_VARS + 1]; // 0: Unassigned, 1: True, -1: False
} CNFFormula;

void init_formula(CNFFormula *f) {
    f->num_vars = 0;
    f->num_clauses = 0;
    for (int i = 0; i <= MAX_VARS; i++) {
        f->assignment[i] = 0;
    }
}

int load_dimacs(CNFFormula *f, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Loi: Khong the mo file %s\n", filename);
        return 0;
    }

    init_formula(f);
    char line[1024];
    int current_clause = 0;
    int lit_count = 0;

    while (fgets(line, sizeof(line), file)) {
        if (line[0] == 'c' || line[0] == '\n' || line[0] == '\r') {
            continue;
        }
        if (line[0] == 'p') {
            int expected_clauses = 0;
            sscanf(line, "p cnf %d %d", &f->num_vars, &expected_clauses);
            continue;
        }

        char *token = strtok(line, " \t\r\n");
        while (token != NULL) {
            int lit = atoi(token);
            if (lit == 0) {
                if (lit_count > 0) {
                    f->clause_len[current_clause] = lit_count;
                    current_clause++;
                    lit_count = 0;
                }
            } else {
                f->clauses[current_clause][lit_count++] = lit;
            }
            token = strtok(NULL, " \t\r\n");
        }
    }

    f->num_clauses = current_clause;
    fclose(file);
    return 1;
}

// Tra ve: 1 (SAT), -1 (UNSAT), 0 (UNRESOLVED)
int evaluate_status(const CNFFormula *f) {
    int all_satisfied = 1;

    for (int i = 0; i < f->num_clauses; i++) {
        int clause_sat = 0;
        int has_unassigned = 0;

        for (int j = 0; j < f->clause_len[i]; j++) {
            int lit = f->clauses[i][j];
            int var = abs(lit);
            int val = f->assignment[var];

            if (val == 0) {
                has_unassigned = 1;
            } else if ((lit > 0 && val == 1) || (lit < 0 && val == -1)) {
                clause_sat = 1;
                break;
            }
        }

        if (!clause_sat) {
            if (!has_unassigned) {
                return -1;
            }
            all_satisfied = 0;
        }
    }

    return all_satisfied ? 1 : 0;
}

void print_formula_info(const CNFFormula *f, const char *filename) {
    printf("=== File: %s ===\n", filename);
    printf("So bien: %d | So menh de: %d\n", f->num_vars, f->num_clauses);
    for (int i = 0; i < f->num_clauses; i++) {
        printf("  Clause %d: ", i + 1);
        for (int j = 0; j < f->clause_len[i]; j++) {
            printf("%d ", f->clauses[i][j]);
        }
        printf("\n");
    }

    int status = evaluate_status(f);
    if (status == 1) printf("Trang thai ban dau: SAT\n\n");
    else if (status == -1) printf("Trang thai ban dau: UNSAT\n\n");
    else printf("Trang thai ban dau: UNRESOLVED (Chua gan gia tri)\n\n");
}

int main() {
    CNFFormula formula;

    if (load_dimacs(&formula, "tests/test_sat.cnf")) {
        print_formula_info(&formula, "tests/test_sat.cnf");
    }

    if (load_dimacs(&formula, "tests/test_unsat.cnf")) {
        print_formula_info(&formula, "tests/test_unsat.cnf");
    }

    return 0;
}