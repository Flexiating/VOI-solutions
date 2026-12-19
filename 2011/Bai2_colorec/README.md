# VOI 11 Bài 2 - Hình chữ nhật bốn màu

Đề bài: [https://oj.vnoi.info/problem/colorec](https://oj.vnoi.info/problem/colorec) (đề không được chép vào repo này).

> Lời giải và hướng dẫn do AI (Claude) viết theo template của tác giả, **chưa nộp thử trên VNOJ** và chưa được người duyệt.

## Hướng dẫn

Tọa độ nằm trong [−200, 200] nên đặt các điểm lên lưới 401×401 (ô lưu màu, 0 nếu trống). Hình chữ nhật xác định bởi hai cột x1 < x2 và hai hàng y1 < y2.

Với mỗi cặp cột, quét các hàng y: nếu cả hai ô (x1, y) và (x2, y) có điểm và khác màu (a, b), thì hàng này ghép được với mọi hàng trước đó có cặp màu là hai màu còn lại (theo cả hai thứ tự). Giữ bảng đếm cnt[c][d] cho các hàng đã quét. O(401³/2) ≈ 3·10^7 phép tính.

## Trạng thái

- Subtask có code: `sub2`
- Đã kiểm tra: mau+trau(400)+n=1e5 0.15s
- Ghi chú: cap cot + dem cap mau

## File

- `COLOREC.cpp`: lời giải, mỗi subtask một `namespace subX`.
- `trau.cpp`: lời giải trâu để đối chiếu.
- `sinh.cpp`: sinh test ngẫu nhiên nhỏ (nhận seed).

```bash
tools/stress.sh 2011/Bai2_colorec 300
```
