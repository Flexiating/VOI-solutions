# VOI 06 Bài 2 - Quân tượng

Đề bài: [https://oj.vnoi.info/problem/qbbishop](https://oj.vnoi.info/problem/qbbishop) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

BFS trên các ô của bàn cờ. Từ mỗi ô, quân tượng trượt theo 4 hướng chéo cho tới khi gặp quân cờ hoặc mép bàn; mọi ô đi qua đều tới được bằng 1 nước. O(n²·4n) ≈ 3·10^7 với n = 200.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau lap(500)
- Ghi chú: BFS truot cheo

## File

- `QBBISHOP.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2006/Bai2_qbbishop 300
```
