# VOI 10 Bài 2 - Ổn định

Đề bài: [https://oj.vnoi.info/problem/stable](https://oj.vnoi.info/problem/stable) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

BFS từ s, vừa tính khoảng cách vừa đếm số đường đi ngắn nhất tới mỗi đỉnh (chặn ở 2 cho khỏi tràn). Khi gặp cạnh u → v với d[v] = d[u] + 1 thì cộng cnt[u] vào cnt[v]. Trước đó bỏ các cặp (u, v) trùng nhau, vì chúng là cùng một kết nối và không tạo ra lộ trình khác. Đáp án = số đỉnh có cnt ≥ 2. O(n + m).

## Trạng thái

- Subtask có code: `sub1`
- Đã kiểm tra: mau+trau liet ke duong(500)
- Ghi chú: BFS dem duong, bo canh trung

## File

- `STABLE.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2010/Bai2_stable 300
```
