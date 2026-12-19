# VOI 25 Bài 6 - Mã hóa dãy số

Đề bài: [https://oj.vnoi.info/problem/voi25_encode](https://oj.vnoi.info/problem/voi25_encode) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Dãy L cho mảng hậu tố: sa[i] = N − L_i + 1. Dãy S có mảng hậu tố này khi S[sa[1]] ≤ S[sa[2]] ≤ … ≤ S[sa[N]], và bắt buộc '<' tại cặp (i, i+1) khi rank[sa[i] + 1] > rank[sa[i+1] + 1] (hậu tố rỗng có rank nhỏ nhất). Gọi d là số cặp bắt buộc '<', số dãy là C(N + K − 1 − d, N).

- Sub 1–4: tính lại d sau mỗi phép đổi, O(N).

- Sub 5: phép đổi L_i, L_j chỉ làm đổi các cặp kề vị trí i, j và kề vị trí của hậu tố sa[i] − 1, sa[j] − 1 trong mảng hậu tố; trừ đóng góp cũ, đổi, cộng lại. O(1) mỗi phép.

## Trạng thái

- Subtask có code: `sub4,sub5`
- Đã kiểm tra: mau+trau(400x2)+lon 0.53s
- Ghi chú: SA counting

## File

- `ENCODE.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2025/Bai6_voi25_encode 300
```
