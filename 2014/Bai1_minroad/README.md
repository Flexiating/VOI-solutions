# VOI 14 Bài 1 - Con đường Tùng Trúc

Đề bài: [https://oj.vnoi.info/problem/minroad](https://oj.vnoi.info/problem/minroad) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Sắp các cây theo vị trí. Đoạn đường tối ưu luôn bắt đầu và kết thúc tại một cây. Dùng hai con trỏ: tăng đầu phải r, rồi đẩy đầu trái l sang phải chừng nào bỏ cây l vẫn còn đủ a cây tùng và b cây trúc. Nếu đoạn [l, r] đủ thì cập nhật d_r − d_l. O(n log n).

Sub 2 (n ≤ 3000): thử mọi đầu trái, mở rộng sang phải tới khi đủ.

## Trạng thái

- Subtask có code: `sub2,sub3`
- Đã kiểm tra: mau+trau(500x3)
- Ghi chú: hai con tro

## File

- `MINROAD.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2014/Bai1_minroad 300
```
