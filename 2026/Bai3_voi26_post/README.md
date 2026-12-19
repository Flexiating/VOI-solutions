# VOI 26 Bài 3 - Bài đăng

Đề bài: [https://oj.vnoi.info/problem/voi26_post](https://oj.vnoi.info/problem/voi26_post) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Đoạn [L, R] toàn vẹn khi mọi vị trí i trong đoạn có lần xuất hiện đầu và cuối của A_i đều nằm trong đoạn. Với R cố định, đặt f(L) = số vị trí i trong [L, R] có last > R cộng số vị trí i trong [L, R] có first < L. Đoạn [L, R] toàn vẹn khi f(L) = 0.

- Sub 1–3: với mỗi L mở rộng R, giữ max last và min first; tổng tiền tố hai chiều trả lời truy vấn.

- Sub 4–6: quét R tăng dần, cập nhật f bằng cộng đoạn. Cây phân đoạn giữ min, số phần tử bằng min và tổng "lịch sử" số lần mỗi L có f = 0 (giống bài Good Subsegments). Truy vấn [U, V] xử lý khi R = V: lấy tổng lịch sử trên [U, V].

## Trạng thái

- Subtask có code: `sub3,sub6`
- Đã kiểm tra: mau+trau(400x2)+lon 0.64s
- Ghi chú: good subsegments

## File

- `POST.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2026/Bai3_voi26_post 300
```
