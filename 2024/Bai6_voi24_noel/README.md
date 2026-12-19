# VOI 24 Bài 6 - Bài tập đêm giáng sinh

Đề bài: [https://oj.vnoi.info/problem/voi24_noel](https://oj.vnoi.info/problem/voi24_noel) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Gọi f(i) là số cách chia hậu tố bắt đầu ở i (trong [L, R]). Thứ tự từ điển ngược nghĩa là đoạn đầu dài hơn đứng trước. Vì C_i ≠ C_{i+1} nên mỗi đoạn dài được ít nhất 2, suy ra f(i) ≥ f(i+1) + f(i+2): f tăng ít nhất như Fibonacci, nên f(i) > 10^17 khi i cách R hơn 100.

Do đó, khi còn xa R, dãy thứ X (X ≤ 10^17) luôn chọn đoạn dài nhất có thể; cả hai dãy X, Y đi chung, đếm số bước bằng nhảy nhị phân trên nxt(i) = reach(i) + 1 (reach tính bằng hai con trỏ). Trong khoảng 100 vị trí cuối, tính f chính xác bằng __int128 và tổng hậu tố; mỗi bước chặt nhị phân để chọn đoạn, dừng khi hai dãy chọn khác nhau.

- Sub 1: liệt kê mọi cách chia.

- Sub 2–5: cách trên, mỗi truy vấn O(100 log 100 + log M).

## Trạng thái

- Subtask có code: `sub1,sub5`
- Đã kiểm tra: mau+trau(400x2)+doi chieu vung xa(1800 truy van)+lon 0.6s
- Ghi chú: Fibonacci + lifting

## File

- `NOEL.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2024/Bai6_voi24_noel 300
```
