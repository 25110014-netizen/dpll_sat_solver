#include <stdio.h>

#define N 6
#define BOX_R 2
#define BOX_C 3

int var_id(int r, int c, int v) {
    return (r - 1) * N * N + (c - 1) * N + v;
}

int main() {
    int board[N][N] = {
        {0, 0, 3, 0, 1, 0},
        {5, 6, 0, 3, 2, 0},
        {0, 5, 4, 2, 0, 3},
        {2, 0, 6, 4, 5, 0},
        {0, 1, 2, 0, 4, 5},
        {0, 4, 0, 1, 0, 0}
    };

    FILE *out = fopen("tests/sudoku_6x6.cnf", "w");
    if (!out) return 1;

    int clues = 0;
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++)
            if (board[r][c] != 0) clues++;

    int pair = N * (N - 1) / 2; // 15
    int total_clauses = (N * N) + (N * N * pair)
                      + 3 * ((N * N) + (N * N * pair))
                      + clues;

    fprintf(out, "c Sudoku 6x6 encoded to DIMACS CNF\n");
    fprintf(out, "p cnf %d %d\n", N * N * N, total_clauses);

    // 1. O co it nhat 1 gia tri
    for (int r = 1; r <= N; r++)
        for (int c = 1; c <= N; c++) {
            for (int v = 1; v <= N; v++) fprintf(out, "%d ", var_id(r, c, v));
            fprintf(out, "0\n");
        }
    // 2. O co toi da 1 gia tri
    for (int r = 1; r <= N; r++)
        for (int c = 1; c <= N; c++)
            for (int v1 = 1; v1 <= N; v1++)
                for (int v2 = v1 + 1; v2 <= N; v2++)
                    fprintf(out, "-%d -%d 0\n", var_id(r, c, v1), var_id(r, c, v2));
    // 3. Hang
    for (int r = 1; r <= N; r++)
        for (int v = 1; v <= N; v++) {
            for (int c = 1; c <= N; c++) fprintf(out, "%d ", var_id(r, c, v));
            fprintf(out, "0\n");
            for (int c1 = 1; c1 <= N; c1++)
                for (int c2 = c1 + 1; c2 <= N; c2++)
                    fprintf(out, "-%d -%d 0\n", var_id(r, c1, v), var_id(r, c2, v));
        }
    // 4. Cot
    for (int c = 1; c <= N; c++)
        for (int v = 1; v <= N; v++) {
            for (int r = 1; r <= N; r++) fprintf(out, "%d ", var_id(r, c, v));
            fprintf(out, "0\n");
            for (int r1 = 1; r1 <= N; r1++)
                for (int r2 = r1 + 1; r2 <= N; r2++)
                    fprintf(out, "-%d -%d 0\n", var_id(r1, c, v), var_id(r2, c, v));
        }
    // 5. Khoi 2x3
    for (int br = 0; br < N / BOX_R; br++)
        for (int bc = 0; bc < N / BOX_C; bc++)
            for (int v = 1; v <= N; v++) {
                int cells[N], k = 0;
                for (int r = br * BOX_R + 1; r <= (br + 1) * BOX_R; r++)
                    for (int c = bc * BOX_C + 1; c <= (bc + 1) * BOX_C; c++)
                        cells[k++] = var_id(r, c, v);
                for (int i = 0; i < N; i++) fprintf(out, "%d ", cells[i]);
                fprintf(out, "0\n");
                for (int i = 0; i < N; i++)
                    for (int j = i + 1; j < N; j++)
                        fprintf(out, "-%d -%d 0\n", cells[i], cells[j]);
            }
    // 6. Clues
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++)
            if (board[r][c] != 0)
                fprintf(out, "%d 0\n", var_id(r + 1, c + 1, board[r][c]));

    fclose(out);
    printf("Da sinh tests/sudoku_6x6.cnf (%d bien, %d menh de)\n", N * N * N, total_clauses);
    return 0;
}