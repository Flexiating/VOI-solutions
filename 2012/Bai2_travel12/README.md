# VOI 12 Bài 2 - Hành trình du lịch

Đề bài: [https://oj.vnoi.info/problem/travel12](https://oj.vnoi.info/problem/travel12) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Tìm chu trình độ dài 4. Xếp hạng các đỉnh theo bậc tăng dần. Với mỗi đỉnh u, duyệt các đỉnh v kề u có hạng nhỏ hơn u, rồi các đỉnh w kề v có hạng nhỏ hơn u. Nếu w đã được đánh dấu trong lượt của u qua một đỉnh v' khác thì u − v' − w − v là chu trình cần tìm; nếu chưa thì đánh dấu w kèm v.

Mỗi chu trình 4 đỉnh được phát hiện từ đỉnh có hạng cao nhất của nó. Nhờ xếp theo bậc, tổng số bước là O(m√m).

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau+checker(600)+do thi khong C4 4514 dinh
- Ghi chú: xep hang theo bac O(m sqrt m)

## File

- `TRAVEL12.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).
- `checker.cpp`: chấm khi bài có nhiều đáp án đúng.

```bash
tools/stress.sh 2012/Bai2_travel12 300
```
