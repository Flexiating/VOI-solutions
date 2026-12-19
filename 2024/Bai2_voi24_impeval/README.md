# VOI 24 Bài 2 - Cải thiện đánh giá

Đề bài: [https://oj.vnoi.info/problem/voi24_impeval](https://oj.vnoi.info/problem/voi24_impeval) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Tính d1, d2 bằng Dijkstra từ 1 và 2. Khi giảm cạnh (u, v): d1'(u) = min(d1(u), d1(v) + w'), tương tự d2'(u). Nhận xét quan trọng: mọi Y ≠ u có d1'(Y) ≤ d1'(u) thì đường ngắn nhất mới tới Y không đi qua cạnh vừa sửa (nếu đi qua thì d1'(Y) > d1'(u)), nên d1'(Y) = d1(Y). Vì vậy hạng mới của u = số Y có d1(Y) ≤ d1'(u) và d2(Y) ≤ d2'(u) theo khoảng cách CŨ (cộng 1 nếu chính u không được đếm). Tương tự cho v.

- Sub 1: chạy lại Dijkstra cho từng phương án.

- Sub 2–5: đếm điểm bị trội 2 chiều offline: sắp xếp theo d1, BIT theo d2.

## Trạng thái

- Subtask có code: `sub1,sub5`
- Đã kiểm tra: mau+trau Floyd(500x2)
- Ghi chú: dominance

## File

- `IMPEVAL.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2024/Bai2_voi24_impeval 300
```
