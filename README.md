# Boolean Satisfiability: A Simple DPLL SAT Solver
Đồ án cuối kỳ môn Cấu trúc dữ liệu và Giải thuật (DASA240179E_01FIE).

## Cấu trúc thư mục
- 'src/': Mã nguồn C ('cnf_parser.c', 'dpll_solver.c', 'sudoku_encoder.c', 'sudoku6_encoder.c', 'verify_sudoku.c')
- 'tests/': Các tệp kiểm thử định dạng DIMACS CNF
  - 'test_sat.cnf', 'test_unsat.cnf' (Tuần 1)
  - 'test_unit_prop.cnf', 'test_pure_literal.cnf', 'test_backtrack.cnf' (Tuần 2)
  - 'sudoku_4x4.cnf', 'sudoku_6x6.cnf' (Tuần 3)
- 'evidence/': Kết quả chạy thực nghiệm theo từng tuần ('week1_run_output.txt', 'week2_run_output.txt', 'week3_run_output.txt', 'sol_4x4.txt', 'sol_6x6.txt', 'week4_verify.txt', 'week4_benchmark.txt')

---

## Hướng dẫn biên dịch & chạy theo từng tuần

### Tuần 1 — Đọc và phân tích định dạng DIMACS CNF
Xây dựng bộ đọc công thức CNF cơ bản và kiểm thử trên 'test_sat.cnf', 'test_unsat.cnf'.
'''bash
gcc -Wall -O2 src/cnf_parser.c -o cnf_parser
./cnf_parser
'''
Kết quả lưu tại: 'evidence/week1_run_output.txt'.

### Tuần 2 — Cài đặt thuật toán DPLL cơ bản
Cài đặt 'unit_propagate', 'pure_literal_eliminate', 'choose_variable' và quay lui đệ quy 'dpll'; bổ sung các test case 'test_unit_prop.cnf', 'test_pure_literal.cnf', 'test_backtrack.cnf'.
'''bash
gcc -Wall -O2 src/dpll_solver.c -o dpll_solver
./dpll_solver
'''
Kết quả lưu tại: 'evidence/week2_run_output.txt'.

### Tuần 3 — Ứng dụng giải Sudoku (4x4, 6x6) & đo hiệu năng
Xây dựng bộ mã hóa Sudoku 4x4 ('p cnf 64 452') và Sudoku 6x6 (216 biến) sang chuẩn DIMACS CNF, tích hợp đo thời gian chạy bằng 'clock()' (ms) cùng 'Decisions' và 'Backtracks'.
'''bash
# 1. Sinh tệp kiểm thử Sudoku 4x4 và 6x6
gcc -Wall -O2 src/sudoku_encoder.c -o sudoku_encoder
./sudoku_encoder

gcc -Wall -O2 src/sudoku6_encoder.c -o sudoku6_encoder
./sudoku6_encoder

# 2. Biên dịch và chạy bộ giải DPLL trên toàn bộ test case
gcc -Wall -O2 src/dpll_solver.c -o dpll_solver
./dpll_solver > evidence/week3_run_output.txt
'''
*(Trên Windows PowerShell, thêm '.exe' sau tên file chạy, ví dụ './dpll_solver.exe > evidence/week3_run_output.txt'.)*

### Tuần 4 — Kiểm tra chéo nghiệm Sudoku & Branching Heuristic
Bổ sung công cụ 'verify_sudoku.c' để giải mã và kiểm tra chéo nghiệm Sudoku 4x4/6x6 (đều đạt 'VALID'), đồng thời tích hợp chiến lược chọn biến rẽ nhánh **Most-Frequent Variable** vào 'dpll_solver.c' để so sánh với **Sequential**.
'''bash
# 1. Chạy benchmark so sánh Sequential vs Most-Frequent Heuristic
# (Tự động xuất nghiệm biến True ra evidence/sol_4x4.txt và evidence/sol_6x6.txt)
gcc -Wall -O2 src/dpll_solver.c -o dpll_solver
./dpll_solver > evidence/week4_benchmark.txt

# 2. Kiểm tra chéo nghiệm Sudoku 4x4 và 6x6
gcc -Wall -O2 src/verify_sudoku.c -o verify_sudoku
./verify_sudoku 4 evidence/sol_4x4.txt > evidence/week4_verify.txt
./verify_sudoku 6 evidence/sol_6x6.txt >> evidence/week4_verify.txt
'''
*(Trên Windows PowerShell, thêm '.exe' sau tên file chạy.)*

Kết quả lưu tại: 'evidence/week4_benchmark.txt' và 'evidence/week4_verify.txt'.

---

## Phan tich do phuc tap thuat toan DPLL
Goi n la so bien Boolean, m la so menh de CNF va L la tong so literal trong cong thuc:
- Thoi gian (truong hop xau nhat): O(2^n * L), vi tai moi buoc re nhanh thuat toan co the thu ca 2 gia tri True va False cho mot bien chua gan; moi muc de quy deu duyet cong thuc de thuc hien Unit Propagation va Pure-Literal Elimination.
- Khong gian: O(n * (m + n)), do moi lan de quy quay lui can luu trang thai phep gan voi do sau toi da la n.
- Nhan xet thuc nghiem:
  - Nho cat tia khong gian tim kiem bang Unit Propagation va Pure-Literal Elimination, so lan Decisions va Backtracks thuc te tren Sudoku 4x4 va 6x6 nho hon rat nhieu so voi gioi han ly thuyet.
  - Tren Sudoku 4x4 (64 bien / 452 menh de), heuristic Most-Frequent giam Decisions tu 3 xuong con 2 (0 backtracks, 0.000 ms).
  - Tren Sudoku 6x6 (216 bien / 2324 menh de), toan bo bien duoc suy dien ngay tu buoc Unit Propagation nen ca 2 che do deu dat 0 Decisions, 0 Backtracks (0.000 ms).