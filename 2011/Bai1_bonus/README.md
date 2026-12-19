# VOI 11 Bài 1 - Phần thưởng

Đề bài: [https://oj.vnoi.info/problem/bonus](https://oj.vnoi.info/problem/bonus) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Dựng mảng tổng tiền tố 2 chiều P. Tổng hình vuông k×k có góc dưới phải (i, j) là P[i][j] − P[i−k][j] − P[i][j−k] + P[i−k][j−k]. Thử mọi (i, j) với i, j ≥ k và lấy lớn nhất. O(n²); dữ liệu tới 10^6 số nên đọc bằng fread.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau(500)
- Ghi chú: tong tien to 2D

## File

- `BONUS.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2011/Bai1_bonus 300
```
