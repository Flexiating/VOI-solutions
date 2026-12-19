# VOI 13 Bài 2 - Trao đổi thông tin

Đề bài: [https://oj.vnoi.info/problem/message1](https://oj.vnoi.info/problem/message1) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Một hình chữ nhật chung tương ứng với một độ lệch (dx, dy) giữa vị trí trong A và trong B. Với mỗi độ lệch, đánh dấu ô (i, j) là khớp nếu A[i][j] = B[i+dx][j+dy] trên phần giao, rồi tìm hình chữ nhật toàn ô khớp lớn nhất bằng kỹ thuật histogram + ngăn xếp, O(diện tích phần giao).

Tổng cộng O(M²N²). Xét các độ lệch theo diện tích phần giao giảm dần và dừng khi diện tích này không vượt đáp án hiện tại (cắt tỉa).

## Trạng thái

- Subtask có code: `sub3`
- Đã kiểm tra: mau+trau(500); ~0.4s/test 100x100 ngau nhien
- Ghi chú: do lech + histogram; gia su M <= 100

## File

- `MESSAGE1.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2013/Bai2_message1 300
```
