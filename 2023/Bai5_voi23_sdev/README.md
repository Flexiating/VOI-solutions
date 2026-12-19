# VOI 23 Bài 5 - Thiết bị thông minh

Đề bài: [https://oj.vnoi.info/problem/voi23_sdev](https://oj.vnoi.info/problem/voi23_sdev) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Chặt nhị phân đáp số D: đếm số điểm nguyên thuộc hợp các hình chữ nhật có x + y ≤ D, so với K.

Đếm bằng quét đường theo x. Giữa hai sự kiện liên tiếp, tập y được phủ không đổi; gọi f(t) là số y được phủ ≤ t. Với dải x ∈ [x1, x2] cần Σ f(D − x) = Σ_{y phủ, y ≤ b} (b − max(y, a) + 1) với a = D − x2, b = D − x1. Chỉ cần số điểm phủ và tổng y của điểm phủ ở hai tiền tố (≤ b và < a): dùng cây phân đoạn "đếm phủ" (không đẩy xuống) trên toạ độ y đã nén, mỗi nút lưu số điểm phủ và tổng y. Dừng sớm khi x ≥ D hoặc khi đã đủ K. O(N log N log C).

Sub 1: đánh dấu từng ô khi toạ độ ≤ 1000.

## Trạng thái

- Subtask có code: `sub1,sub6`
- Đã kiểm tra: mau+trau(400x2)+lon 0.5s
- Ghi chú: chat nhi phan + quet duong

## File

- `SDEV.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2023/Bai5_voi23_sdev 300
```
