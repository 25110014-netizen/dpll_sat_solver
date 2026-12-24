#include <stdio.h>
#include <stdlib.h>

#define N 4
#define BOX 2

// Mã hóa ô (r, c) có giá trị v thành biến 1..64
int var_id(int r, int c, int v) {
    return (r - 1) * N * N + (c - 1) * N + v;
}

int main() {
    // Bảng Sudoku 4x4 mẫu (0 là ô trống)
    int board[N][N] = {
        {1, 0, 0, 4},
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {2, 0, 0, 3}
    };

    FILE *out = fopen("tests/sudoku_4x4.cnf", "w");
    if (!out) {
        printf("Loi: Khong the tao file tests/sudoku_4x4.cnf\n");
        return 1;
    }

    int clues = 0;
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++)
            if (board[r][c] != 0) clues++;

    // Tính tổng số mệnh đề CNF cho Sudoku 4x4:
    // Mỗi ô có ít nhất 1 giá trị: 16
    // Mỗi ô có tối đa 1 giá trị: 16 * 6 = 96
    // Mỗi hàng đủ 1..4: 16, tối đa 1 lần: 96
    // Mỗi cột đủ 1..4: 16, tối đa 1 lần: 96
    // Mỗi ô vuông 2x2 đủ 1..4: 16, tối đa 1 lần: 96
    int total_clauses = 16 + 96 + 4 * 4 * 6 + 16 + 96 + 16 + 96 + clues;
    fprintf(out, "c Sudoku 4x4 encoded to DIMACS CNF\n");
    fprintf(out, "p cnf %d %d\n", N * N * N, total_clauses);

    // 1. Mỗi ô có ít nhất 1 số từ 1..4
    for (int r = 1; r <= N; r++) {
        for (int c = 1; c <= N; c++) {
            for (int v = 1; v <= N; v++) fprintf(out, "%d ", var_id(r, c, v));
            fprintf(out, "0\n");
        }
    }

    // 2. Mỗi ô có tối đa 1 số
    for (int r = 1; r <= N; r++) {
        for (int c = 1; c <= N; c++) {
            for (int v1 = 1; v1 <= N; v1++) {
                for (int v2 = v1 + 1; v2 <= N; v2++) {
                    fprintf(out, "-%d -%d 0\n", var_id(r, c, v1), var_id(r, c, v2));
                }
            }
        }
    }

    // 3. Ràng buộc hàng
    for (int r = 1; r <= N; r++) {
        for (int v = 1; v <= N; v++) {
            for (int c = 1; c <= N; c++) fprintf(out, "%d ", var_id(r, c, v));
            fprintf(out, "0\n");
            for (int c1 = 1; c1 <= N; c1++)
                for (int c2 = c1 + 1; c2 <= N; c2++)
                    fprintf(out, "-%d -%d 0\n", var_id(r, c1, v), var_id(r, c2, v));
        }
    }

    // 4. Ràng buộc cột
    for (int c = 1; c <= N; c++) {
        for (int v = 1; v <= N; v++) {
            for (int r = 1; r <= N; r++) fprintf(out, "%d ", var_id(r, c, v));
            fprintf(out, "0\n");
            for (int r1 = 1; r1 <= N; r1++)
                for (int r2 = r1 + 1; r2 <= N; r2++)
                    fprintf(out, "-%d -%d 0\n", var_id(r1, c, v), var_id(r2, c, v));
        }
    }

    // 5. Ràng buộc khối 2x2
    for (int br = 0; br < BOX; br++) {
        for (int bc = 0; bc < BOX; bc++) {
            for (int v = 1; v <= N; v++) {
                int cells[N];
                int k = 0;
                for (int r = br * BOX + 1; r <= (br + 1) * BOX; r++)
                    for (int c = bc * BOX + 1; c <= (bc + 1) * BOX; c++)
                        cells[k++] = var_id(r, c, v);
                for (int i = 0; i < N; i++) fprintf(out, "%d ", cells[i]);
                fprintf(out, "0\n");
                for (int i = 0; i < N; i++)
                    for (int j = i + 1; j < N; j++)
                        fprintf(out, "-%d -%d 0\n", cells[i], cells[j]);
            }
        }
    }

    // 6. Các ô đã cho trước (clues)
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            if (board[r][c] != 0) {
                fprintf(out, "%d 0\n", var_id(r + 1, c + 1, board[r][c]));
            }
        }
    }

    fclose(out);
    printf("Da sinh file tests/sudoku_4x4.cnf thanh cong!\n");
    return 0;
}