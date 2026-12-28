#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 9

/* Giai ma bien DIMACS v (1..N^3) thanh (r, c, val) voi chi so 0-based */
static void decode_var(int v, int n, int *r, int *c, int *val) {
    int idx = v - 1;
    *val = (idx % n) + 1;
    idx /= n;
    *c = idx % n;
    *r = idx / n;
}

static int verify_grid(int grid[MAXN][MAXN], int n, int box_r, int box_c) {
    int seen[MAXN + 1];

    /* 1. Kiem tra tung o hop le [1..n] */
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] < 1 || grid[r][c] > n) {
                printf("LOI: O (%d,%d) co gia tri khong hop le: %d\n", r + 1, c + 1, grid[r][c]);
                return 0;
            }
        }
    }

    /* 2. Kiem tra hang */
    for (int r = 0; r < n; r++) {
        memset(seen, 0, sizeof(seen));
        for (int c = 0; c < n; c++) {
            int x = grid[r][c];
            if (seen[x]) {
                printf("LOI: Trung so %d o hang %d\n", x, r + 1);
                return 0;
            }
            seen[x] = 1;
        }
    }

    /* 3. Kiem tra cot */
    for (int c = 0; c < n; c++) {
        memset(seen, 0, sizeof(seen));
        for (int r = 0; r < n; r++) {
            int x = grid[r][c];
            if (seen[x]) {
                printf("LOI: Trung so %d o cot %d\n", x, c + 1);
                return 0;
            }
            seen[x] = 1;
        }
    }

    /* 4. Kiem tra khoi (box_r x box_c) */
    for (int br = 0; br < n; br += box_r) {
        for (int bc = 0; bc < n; bc += box_c) {
            memset(seen, 0, sizeof(seen));
            for (int dr = 0; dr < box_r; dr++) {
                for (int dc = 0; dc < box_c; dc++) {
                    int x = grid[br + dr][bc + dc];
                    if (seen[x]) {
                        printf("LOI: Trung so %d o khoi (%d,%d)\n", x, br / box_r + 1, bc / box_c + 1);
                        return 0;
                    }
                    seen[x] = 1;
                }
            }
        }
    }
    return 1;
}

static void print_grid(int grid[MAXN][MAXN], int n, int box_r, int box_c) {
    for (int r = 0; r < n; r++) {
        if (r > 0 && r % box_r == 0) {
            for (int k = 0; k < n * 2 + (n / box_c) - 1; k++) putchar('-');
            putchar('\n');
        }
        for (int c = 0; c < n; c++) {
            if (c > 0 && c % box_c == 0) printf("| ");
            printf("%d ", grid[r][c]);
        }
        putchar('\n');
    }
}

/* Chay kiem tra tren 1 file chua danh sach cac bien True (so nguyen duong) */
static void check_from_file(const char *path, int n, int box_r, int box_c) {
    FILE *f = fopen(path, "r");
    if (!f) {
        printf("Khong mo duoc file: %s\n", path);
        return;
    }

    int grid[MAXN][MAXN] = {0};
    int v;
    int max_var = n * n * n;
    while (fscanf(f, "%d", &v) == 1) {
        if (v >= 1 && v <= max_var) {
            int r, c, val;
            decode_var(v, n, &r, &c, &val);
            grid[r][c] = val;
        }
    }
    fclose(f);

    printf("=== Kiem tra Sudoku %dx%d tu %s ===\n", n, n, path);
    print_grid(grid, n, box_r, box_c);
    if (verify_grid(grid, n, box_r, box_c)) {
        printf("KET QUA: VALID (Hop le 100%%)\n\n");
    } else {
        printf("KET QUA: INVALID\n\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Cach dung:\n");
        printf("  %s 4 <file_nghiem_4x4.txt>\n", argv[0]);
        printf("  %s 6 <file_nghiem_6x6.txt>\n", argv[0]);
        return 1;
    }
    int n = atoi(argv[1]);
    if (n == 4) {
        check_from_file(argv[2], 4, 2, 2);
    } else if (n == 6) {
        check_from_file(argv[2], 6, 2, 3);
    } else if (n == 9) {
        check_from_file(argv[2], 9, 3, 3);
    } else {
        printf("Chi ho tro n = 4, 6 hoac 9.\n");
        return 1;
    }
    return 0;
}