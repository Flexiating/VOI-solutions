# VOI 12 Bài 1 - Khoảng cách Hamming

Đề bài: [https://oj.vnoi.info/problem/ham12](https://oj.vnoi.info/problem/ham12) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Nhân đôi xâu vòng: G + G. Mỗi đoạn m ký tự liên tiếp theo vòng là một xâu con G[s..s+m−1] với 0 ≤ s < n. Với mỗi gen mẫu và mỗi điểm bắt đầu s, đếm số vị trí khác nhau, dừng sớm khi đã không tốt hơn đáp án hiện tại. Tổng O(k·n·m) ≤ 10^8 phép so sánh ký tự liên tiếp trong bộ nhớ, chạy rất nhanh.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau(500)+worst 0.05s
- Ghi chú: nhan doi xau vong

## File

- `HAM12.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2012/Bai1_ham12 300
```
