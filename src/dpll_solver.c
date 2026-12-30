#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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

int decisions = 0;
int backtracks = 0;
int use_heuristic = 0; // 0: Sequential (co ban), 1: Most Frequent Variable (heuristic)

void init_formula(CNFFormula *f) {
    f->num_vars = 0;
    f->num_clauses = 0;
    for (int i = 0; i <= MAX_VARS; i++) f->assignment[i] = 0;
}

int load_dimacs(CNFFormula *f, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Loi: Khong the mo file %s\n", filename);
        return 0;
    }
    init_formula(f);
    char line[1024];
    int clause_idx = 0;
    while (fgets(line, sizeof(line), file)) {
        if (line[0] == 'c' || line[0] == '\n' || line[0] == '\r') continue;
        if (line[0] == 'p') {
            sscanf(line, "p cnf %d %d", &f->num_vars, &f->num_clauses);
            continue;
        }
        int len = 0;
        char *token = strtok(line, " \t\n\r");
        while (token != NULL) {
            int lit = atoi(token);
            if (lit == 0) break;
            f->clauses[clause_idx][len++] = lit;
            token = strtok(NULL, " \t\n\r");
        }
        if (len > 0) {
            f->clause_len[clause_idx] = len;
            clause_idx++;
        }
    }
    f->num_clauses = clause_idx;
    fclose(file);
    return 1;
}

int eval_literal(const CNFFormula *f, int lit) {
    int var = abs(lit);
    int val = f->assignment[var];
    if (val == 0) return 0;
    return (lit > 0) ? val : -val;
}

// 1: SAT, -1: UNSAT, 0: UNRESOLVED
int evaluate_status(const CNFFormula *f) {
    int all_satisfied = 1;
    for (int i = 0; i < f->num_clauses; i++) {
        int clause_sat = 0;
        int has_unassigned = 0;
        for (int j = 0; j < f->clause_len[i]; j++) {
            int res = eval_literal(f, f->clauses[i][j]);
            if (res == 1) {
                clause_sat = 1;
                break;
            }
            if (res == 0) has_unassigned = 1;
        }
        if (!clause_sat) {
            if (!has_unassigned) return -1;
            all_satisfied = 0;
        }
    }
    return all_satisfied ? 1 : 0;
}

// Hạng mục 1: Unit Propagation (Lan truyền đơn vị)
// Trả về 0 nếu phát hiện mâu thuẫn, 1 nếu bình thường
int unit_propagate(CNFFormula *f) {
    int changed = 1;
    while (changed) {
        changed = 0;
        for (int i = 0; i < f->num_clauses; i++) {
            int clause_sat = 0;
            int unassigned_count = 0;
            int last_unassigned_lit = 0;

            for (int j = 0; j < f->clause_len[i]; j++) {
                int lit = f->clauses[i][j];
                int res = eval_literal(f, lit);
                if (res == 1) {
                    clause_sat = 1;
                    break;
                }
                if (res == 0) {
                    unassigned_count++;
                    last_unassigned_lit = lit;
                }
            }

            if (clause_sat) continue;
            if (unassigned_count == 0) return 0; // Mâu thuẫn
            if (unassigned_count == 1) {
                int var = abs(last_unassigned_lit);
                f->assignment[var] = (last_unassigned_lit > 0) ? 1 : -1;
                changed = 1;
            }
        }
    }
    return 1;
}

// Hạng mục 2: Pure-Literal Elimination (Loại bỏ literal thuần túy)
void pure_literal_eliminate(CNFFormula *f) {
    int seen_pos[MAX_VARS + 1] = {0};
    int seen_neg[MAX_VARS + 1] = {0};

    for (int i = 0; i < f->num_clauses; i++) {
        int clause_sat = 0;
        for (int j = 0; j < f->clause_len[i]; j++) {
            if (eval_literal(f, f->clauses[i][j]) == 1) {
                clause_sat = 1;
                break;
            }
        }
        if (clause_sat) continue;

        for (int j = 0; j < f->clause_len[i]; j++) {
            int lit = f->clauses[i][j];
            int var = abs(lit);
            if (f->assignment[var] == 0) {
                if (lit > 0) seen_pos[var] = 1;
                else seen_neg[var] = 1;
            }
        }
    }

    for (int v = 1; v <= f->num_vars; v++) {
        if (f->assignment[v] == 0) {
            if (seen_pos[v] && !seen_neg[v]) f->assignment[v] = 1;
            else if (!seen_pos[v] && seen_neg[v]) f->assignment[v] = -1;
        }
    }
}

// Chiến lược chọn biến rẽ nhánh
int choose_variable(const CNFFormula *f) {
    if (!use_heuristic) {
        // Cách cũ: chọn biến chưa gán đầu tiên (tuần tự)
        for (int v = 1; v <= f->num_vars; v++) {
            if (f->assignment[v] == 0) return v;
        }
        return 0;
    }

    // Heuristic: Most Frequent Variable trong các mệnh đề chưa thỏa mãn
    int freq[MAX_VARS + 1] = {0};
    for (int i = 0; i < f->num_clauses; i++) {
        int clause_sat = 0;
        for (int j = 0; j < f->clause_len[i]; j++) {
            if (eval_literal(f, f->clauses[i][j]) == 1) {
                clause_sat = 1;
                break;
            }
        }
        if (clause_sat) continue;

        for (int j = 0; j < f->clause_len[i]; j++) {
            int v = abs(f->clauses[i][j]);
            if (f->assignment[v] == 0) freq[v]++;
        }
    }

    int best_var = 0;
    int best_count = -1;
    for (int v = 1; v <= f->num_vars; v++) {
        if (f->assignment[v] == 0 && freq[v] > best_count) {
            best_count = freq[v];
            best_var = v;
        }
    }
    return best_var;
}

// Hạng mục 3: Thuật toán quay lui DPLL
int dpll(CNFFormula *f) {
    if (!unit_propagate(f)) return 0;
    pure_literal_eliminate(f);

    int status = evaluate_status(f);
    if (status == 1) return 1;
    if (status == -1) return 0;

    int var = choose_variable(f);
    if (var == 0) return 0;

    int saved[MAX_VARS + 1];
    memcpy(saved, f->assignment, sizeof(int) * (f->num_vars + 1));

    // Nhánh 1: thử gán True
    decisions++;
    f->assignment[var] = 1;
    if (dpll(f)) return 1;

    // Quay lui và thử nhánh 2: gán False
    backtracks++;
    memcpy(f->assignment, saved, sizeof(int) * (f->num_vars + 1));
    f->assignment[var] = -1;
    if (dpll(f)) return 1;

    memcpy(f->assignment, saved, sizeof(int) * (f->num_vars + 1));
    return 0;
}

void run_test(const char *path) {
    CNFFormula f;
    if (!load_dimacs(&f, path)) return;

    decisions = 0;
    backtracks = 0;

    clock_t start = clock();
    int sat = dpll(&f);
    clock_t end = clock();
    double ms = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;

    printf("=== Test: %s [%s] ===\n", path, use_heuristic ? "HEURISTIC: Most-Frequent" : "SEQUENTIAL");
    printf("So bien: %d | So menh de: %d\n", f.num_vars, f.num_clauses);
    printf("Ket qua: %s\n", sat ? "SAT" : "UNSAT");
    printf("Decisions: %d | Backtracks: %d | Thoi gian: %.3f ms\n", decisions, backtracks, ms);
    if (sat) {
        printf("Phep gan:");
        for (int v = 1; v <= f.num_vars; v++) {
            int val = (f.assignment[v] == -1) ? -v : v;
            printf(" %d", val);
        }
        printf("\n");

        /* Xuat danh sach bien True ra file de verify_sudoku.c doc */
        const char *sol_path = NULL;
        if (strstr(path, "sudoku_4x4.cnf") != NULL) {
            sol_path = "evidence/sol_4x4.txt";
        } else if (strstr(path, "sudoku_6x6.cnf") != NULL) {
            sol_path = "evidence/sol_6x6.txt";
        }
        if (sol_path != NULL) {
            FILE *fp = fopen(sol_path, "w");
            if (fp) {
                for (int v = 1; v <= f.num_vars; v++) {
                    if (f.assignment[v] != -1) {
                        fprintf(fp, "%d ", v);
                    }
                }
                fclose(fp);
            }
        }
    }
    printf("\n");
}

int main() {
    use_heuristic = 0;
    run_test("tests/test_sat.cnf");
    run_test("tests/test_unsat.cnf");
    run_test("tests/test_unit_prop.cnf");
    run_test("tests/test_pure_literal.cnf");
    run_test("tests/test_backtrack.cnf");

    printf("=== BENCHMARK SO SANH: SEQUENTIAL vs MOST-FREQUENT HEURISTIC ===\n\n");

    const char *sudoku_tests[] = {
        "tests/sudoku_4x4.cnf",
        "tests/sudoku_6x6.cnf"
    };
    for (int i = 0; i < 2; i++) {
        use_heuristic = 0;
        run_test(sudoku_tests[i]);

        use_heuristic = 1;
        run_test(sudoku_tests[i]);
        printf("----------------------------------------------------------\n\n");
    }
    return 0;
}