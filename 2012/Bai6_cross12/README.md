# VOI 12 Bài 6 - Qua cầu

Đề bài: [https://oj.vnoi.info/problem/cross12](https://oj.vnoi.info/problem/cross12) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Thời gian qua cầu của mỗi người chỉ phụ thuộc r (≤ 100 giá trị khác nhau): đi tham lam, mỗi bước nhảy tới đoạn tốt xa nhất trong tầm r. Chiều về đối xứng nên tốn cùng thời gian.

Phần còn lại là bài qua cầu với đèn pin kinh điển. Sắp thời gian tăng dần t1 ≤ t2 ≤ … ≤ tn. Khi còn hơn 3 người, đưa hai người chậm nhất qua với chi phí min(t1 + 2·t2 + tn, 2·t1 + t(n−1) + tn). Còn 3 người: t1 + t2 + t3; còn 2: t2; còn 1: t1.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau Dijkstra trang thai(500)+lon
- Ghi chú: tham lam qua cau + den pin

## File

- `CROSS12.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2012/Bai6_cross12 300
```
