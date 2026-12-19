# VOI 22 Bài 3 - Kết nối internet

Đề bài: [https://oj.vnoi.info/problem/voi22_internet](https://oj.vnoi.info/problem/voi22_internet) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Xét đồ thị đầy đủ, trọng số cạnh là khoảng cách Manhattan. Chạy Kruskal: các cạnh ≤ s đã nối sẵn (miễn phí); k lần nối tiếp theo của Kruskal cho chi phí nhỏ nhất để giảm k thành phần (tính chất tham lam của cây khung nhỏ nhất).

Đồ thị đầy đủ quá lớn, nhưng chỉ cần O(n) cạnh ứng viên của cây khung Manhattan: với mỗi điểm, trong mỗi góc phần tám chỉ cần nối tới điểm gần nhất. Quét 4 lần (đổi x ↔ y, lật dấu x), mỗi lần dùng BIT lấy min (x + y) trên các điểm có x lớn hơn và y − x lớn hơn. O(n log n).

Sub 1: Kruskal trên mọi cặp.

## Trạng thái

- Subtask có code: `sub1,sub4`
- Đã kiểm tra: mau+trau Prim(500x2)+lon 0.22s
- Ghi chú: Manhattan MST

## File

- `INTERNET.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2022/Bai3_voi22_internet 300
```
