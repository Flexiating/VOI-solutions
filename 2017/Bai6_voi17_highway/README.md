# VOI 17 Bài 6 - Đường cao tốc

Đề bài: [https://oj.vnoi.info/problem/voi17_highway](https://oj.vnoi.info/problem/voi17_highway) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Quét đường thẳng đứng qua các đỉnh theo thứ tự (x, y). Trạng thái là tập các đoạn đang cắt đường quét, sắp từ dưới lên; chúng chia đường quét thành các "khe". Mỗi khe lưu helper = đỉnh gần nhất đã chạm vào khe (giống thuật toán chia đa giác thành các phần đơn điệu).

Khi xử lý đỉnh v ở trong (hoặc trên biên) khe g: phần giữa helper(g) và v là một hình thang lồi không chứa gì, nên đoạn v–helper không cắt đoạn nào. Mỗi đỉnh (trừ đỉnh đầu) nối được với một đỉnh trước nó, nên đồ thị "nhìn thấy nhau" liên thông và chứa cả A lẫn B, vì vậy chắc chắn có một cặp A–B. Dừng ở cặp đầu tiên.

So sánh trên/dưới chỉ dùng tích có hướng số nguyên; xoá đoạn bằng iterator đã lưu. O((N + M) log).

Sub 1: thử mọi cặp và kiểm tra với mọi đoạn.

## Trạng thái

- Subtask có code: `sub1,sub3`
- Đã kiểm tra: trau moi cap(900x2)+checker+luoi 2e5 dinh
- Ghi chú: quet + helper

## File

- `HIGHWAY.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).
- `checker.cpp`: chấm khi bài có nhiều đáp án đúng.

```bash
tools/stress.sh 2017/Bai6_voi17_highway 300
```
