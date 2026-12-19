# VOI 26 Bài 4 - Tất niên

Đề bài: [https://oj.vnoi.info/problem/voi26_tet](https://oj.vnoi.info/problem/voi26_tet) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Số dãy khác nhau nhận được sau không quá một phép đảo bằng 1 + số cặp (i < j) có B_i ≠ B_j (giống AtCoder AGC019 B). Vậy độ đa dạng của đoạn dài M là 1 + C(M, 2) − tổng C(cnt_v, 2).

- Sub 1–3 (Q = 1): tính trực tiếp trên hai đoạn.

- Sub 4: làm ngược: đặt lại các đĩa theo thứ tự ngược, gộp đoạn bằng DSU, map đếm giá trị gộp nhỏ vào lớn. Độ đa dạng chỉ tăng khi gộp nên đáp án là max dồn.

## Trạng thái

- Subtask có code: `sub123,sub4`
- Đã kiểm tra: mau+trau(400x2)+lon 0.57s
- Ghi chú: AGC019B + DSU nguoc

## File

- `TET.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2026/Bai4_voi26_tet 300
```
