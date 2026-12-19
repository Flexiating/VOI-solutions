# VOI 23 Bài 2 - Thu nhập ổn định

Đề bài: [https://oj.vnoi.info/problem/voi23_income](https://oj.vnoi.info/problem/voi23_income) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Xem hộ i có cạnh tới mọi j ∈ [L_i, R_i]. Khi đó A_i^(t) là max A_j trên các j đi tới được trong ≤ t bước. Gọi F_i là max trên mọi đỉnh tới được; A_i đổi lần cuối ở năm d_i = khoảng cách ngắn nhất từ i tới một j có A_j = F_i. Đáp số = max d_i + 1.

- Tính F: duyệt đỉnh theo A giảm dần, BFS ngược trên các đỉnh chưa gán. Tìm các k có L_k ≤ x ≤ R_k chưa thăm bằng cây phân đoạn (sắp theo L, lưu max R), lấy ra rồi xoá: mỗi đỉnh một lần.

- Mọi đỉnh trên đường đi ngắn nhất đó đều có cùng F, nên BFS ngược nhiều nguồn (các j có A_j = F_j) chỉ đi theo cạnh trong cùng nhóm F; sắp đỉnh theo (F, L) để mỗi nhóm là một đoạn liên tiếp. O(N log N).

Sub 1: mô phỏng từng năm.

## Trạng thái

- Subtask có code: `sub1,sub5`
- Đã kiểm tra: mau+trau(500x2)+lon 0.2s
- Ghi chú: BFS nguoc + segtree xoa

## File

- `INCOME.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2023/Bai2_voi23_income 300
```
