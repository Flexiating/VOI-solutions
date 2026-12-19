# VOI 25 Bài 3 - Số nguyên dương

Đề bài: [https://oj.vnoi.info/problem/voi25_pnum](https://oj.vnoi.info/problem/voi25_pnum) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

W(X) bằng số cặp i < j của dãy xor tiền tố p_0 = 0, p_1, …, p_N có p_i = p_j (nếu không có hai chữ số kề nhau tổng chia hết cho 5). Đếm bằng quy hoạch động chữ số. Phần tiền tố bám sát cận là một dãy chữ số cụ thể nên biết chính xác số lần mỗi giá trị xor xuất hiện (c[v]) và W0. Phần sau tự do lấy từ bảng T[r][chữ số trước], lưu các moment: số lượng, Σa_v, ΣW, Σa_v·a_u, Σa_v·W, ΣW² (a_v = số vị trí của phần sau có xor tương đối v). Bảng dựng bằng cách thêm một chữ số vào đầu. Khi ghép, W = W0 + Σ c[v]·a[v⊕x] + W_sau, khai triển bình phương để có Σ W².

- Sub 1: tính thẳng từng số.

- Sub 2–7: quy hoạch động chữ số ở trên; đáp án F(H) − F(L) + W(L)^k.

## Trạng thái

- Subtask có code: `sub1,sub7`
- Đã kiểm tra: mau+trau(200x2)+lon 0.43s
- Ghi chú: digit dp moment

## File

- `PNUM.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2025/Bai3_voi25_pnum 300
```
