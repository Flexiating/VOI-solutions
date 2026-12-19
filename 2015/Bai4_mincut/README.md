# VOI 15 Bài 4 - Cắt hình

Đề bài: [https://oj.vnoi.info/problem/mincut](https://oj.vnoi.info/problem/mincut) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Dùng tổng tiền tố 2 chiều để lấy tổng hình chữ nhật trong O(1). Với cắt ngang sau dòng r, tổng phần trên T(r) tăng theo r (số không âm), nên chặt nhị phân tìm r đầu tiên có 2T(r) ≥ S rồi xét r và r − 1. Cắt dọc làm tương tự. Mỗi truy vấn O(log(m + n)).

Dữ liệu có thể tới khoảng 5 triệu số, nên đọc bằng fread.

Sub 2 (m, n ≤ 100): thử mọi đường cắt.

## Trạng thái

- Subtask có code: `sub2,sub3`
- Đã kiểm tra: mau+trau(400x2)+1e6 truy van 0.1s
- Ghi chú: tien to 2D + chat nhi phan

## File

- `MINCUT.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2015/Bai4_mincut 300
```
