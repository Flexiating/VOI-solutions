# VOI 08 Bài 2 - Lò cò

Đề bài: [https://oj.vnoi.info/problem/nkjump](https://oj.vnoi.info/problem/nkjump) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Có mũi tên i → k khi a_k = a_i + a_j với j là một vòng tròn khác i (ví dụ của đề cho thấy không được dùng cùng một vòng tròn hai lần). Vì a_k > a_i nên đồ thị không có chu trình; sắp theo giá trị tăng dần và tính dp[k] = 1 + max dp[i] trên các i có mũi tên tới k.

Kiểm tra mũi tên i → k: cần có giá trị a_k − a_i xuất hiện ở một vòng tròn khác i — đếm số lần xuất hiện bằng chặt nhị phân trên mảng đã sắp, trừ đi 1 nếu giá trị đó bằng chính a_i. O(n² log n).

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau(500)
- Ghi chú: DP tren DAG, j khac i

## File

- `NKJUMP.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2008/Bai2_nkjump 300
```
