# VOI 22 Bài 6 - Xây dựng ma trận

Đề bài: [https://oj.vnoi.info/problem/voi22_matrix](https://oj.vnoi.info/problem/voi22_matrix) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Tô tham lam từng ô (giá trị nhỏ nhất không xung đột) cho ma trận nhỏ nhất theo từ điển, vì luôn hoàn thành được. Thử với ma trận nhỏ thấy A[i][j] = (g(i) xor g(j)) + 1, trong đó g(1) = 0 và g(i) = k nếu ước nguyên tố nhỏ nhất của i là số nguyên tố thứ k (đã đối chiếu với cách tô tham lam tới 120 × 120).

Tổng = m·n + Σ_bit 2^bit · (A1·B0 + A0·B1), với A1 là số i ≤ m có bit đó của g(i) bằng 1. Số i ≤ N có ước nguyên tố nhỏ nhất p: nếu p > √N thì đúng 1 (chính p, các lớp này đánh số liên tiếp nên đếm bit bằng công thức); nếu p ≤ √N thì lấy từ quy hoạch động kiểu Lucy (đếm số nguyên tố) ngay trước khi xử lý p: 1 + g(N/p) − π(p − 1). O(N^{3/4}).

Sub 1: tô tham lam trực tiếp.

## Trạng thái

- Subtask có code: `sub1,sub4`
- Đã kiểm tra: mau(2)+trau tham lam(300x2)+doi chieu sang toi 2e6
- Ghi chú: Lucy + xor

## File

- `MATRIX.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2022/Bai6_voi22_matrix 300
```
